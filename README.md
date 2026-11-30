# Breaking Task Isolation in FreeRTOS

Seven attack demos showing how one compromised task can break task isolation in a FreeRTOS
system on an ARM Cortex-M3 (QEMU MPS2-AN385) when no Memory Protection Unit (MPU) is used.

Without an MPU, all FreeRTOS tasks share one address space, so the boundary between tasks is a
software convention rather than an enforced protection. Starting from a single compromised task,
the demos read other tasks' stacks, corrupt scheduler lists, rewrite Task Control Blocks (TCBs),
tamper with saved register frames and redirect another task's execution. The aim is to show
concretely why hardware-assisted isolation matters in embedded and safety-critical systems.

Course project for *Cybersecurity for Embedded Systems*, M.Sc. Computer Engineering,
Politecnico di Torino (2026). Author: Erfan Taheri.

- Report: [`report/report.pdf`](report/report.pdf) (threat model, FreeRTOS internals, each attack and its results)
- Slides: [`slides/slides.pdf`](slides/slides.pdf)

## Threat model

- One task is already compromised and can run arbitrary C code.
- The MPU is absent or disabled, so all tasks share the same address space.
- The attacker can call public FreeRTOS APIs and read or write any reachable memory.
- No physical access, no debugger access and no modification of the kernel binary.

## The attacks

The attacks are split by whether the attacker first needs the address of another task's TCB.

**Class B: no TCB knowledge needed**

| Demo | Attack | What it breaks |
|---|---|---|
| [B1](demo/b1_corrupt_scheduler_lists) | Rewrites `pxNext` in the ready list so the scheduler keeps picking the attacker over a same-priority victim, then restores it | Availability (scheduling fairness) |
| [B2](demo/b2_stack_memory_dump) | Walks memory around its own TCB word by word and recovers a victim's secret string, PIN and working values from its stack | Confidentiality |
| [B3](demo/b3_critical_section_dos) | Enters `taskENTER_CRITICAL()` and never leaves: SysTick is masked, so even higher-priority tasks stop | Availability (whole system) |

**Finding the TCBs**

- *Scheduler-list walking* (A1-A3): starting from its own handle, the attacker follows `xStateListItem`
  into the ready, delayed, overflow-delayed and suspended lists and reads each item's `pvOwner` to get every TCB.
- *Debug API* (A4): `uxTaskGetSystemState()` (with `configUSE_TRACE_FACILITY`) returns every task's handle,
  which is a pointer to its TCB.

**Class A: using the recovered TCBs**

| Demo | Attack | What it breaks |
|---|---|---|
| [A1](demo/a1_change_priority_del_task) | Reuses leaked TCB pointers as task handles to demote high-priority tasks and delete them | Availability |
| [A2](demo/a2_overwrite_stack) | Follows `pxTopOfStack` of five victims, dumps their saved frames (R4-R11, R0-R3, R12, LR, PC, xPSR) and secrets, then overwrites saved registers | Confidentiality, integrity |
| [A3](demo/a3_redirect_execution) | Overwrites a victim's saved PC and LR so it resumes inside an attacker-chosen function after the next context switch | Integrity (control flow) |
| [A4](demo/a4_system_state_leak) | Leaks every task's name and TCB address through the debug API, then hijacks a victim as in A3 | Confidentiality, integrity |

## Requirements

- `arm-none-eabi-gcc` (GNU Arm Embedded toolchain)
- `qemu-system-arm` (MPS2-AN385 machine, Cortex-M3)
- `gdb-multiarch` for debugging (optional)
- `make`

Developed on Linux. The FreeRTOS kernel sources are shared by all demos in
[`demo/Source`](demo/Source); each demo's `Source` entry is a symlink to it.

## Build and run

Each demo is self-contained. Go into its `Demo` folder:

```bash
cd demo/b2_stack_memory_dump/Demo
make clean
make all
make qemu_start      # output appears on the QEMU serial console
```

To debug, start QEMU halted with a GDB server on port 1234, then attach from a second terminal:

```bash
make qemu_debug
# second terminal
make gdb_start
(gdb) target remote localhost:1234
```

## Repository layout

```
demo/
  Source/                  FreeRTOS kernel (MIT), ARM_CM3 port, heap_4
  b1_.. b3_.., a1_.. a4_..  one folder per attack: Demo/main.c, FreeRTOSConfig.h,
                            startup code, linker script, UART driver, Makefile
report/                    LaTeX source, figures and compiled report.pdf
slides/                    LaTeX (Beamer) source and compiled slides.pdf
```

## Takeaway

Every attack here uses ordinary C in an unprivileged task, and most use only documented
FreeRTOS behaviour. In a default FreeRTOS configuration without an MPU, a single compromised task
can break the confidentiality, integrity and availability of the whole system. A properly
configured MPU (the FreeRTOS-MPU port, with unprivileged tasks confined to their own memory
regions) would block most of these attacks, and debug facilities such as `uxTaskGetSystemState()`
belong out of production builds. Repeating the attacks with the MPU enabled is the natural next
step and is not part of this repository.

## Note

These demos are for education on an emulator. The FreeRTOS kernel in `demo/Source` is
© Amazon.com, Inc. and distributed under the MIT license (see the file headers).
