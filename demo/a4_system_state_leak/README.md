# A4: System State Leak

Leak task handles using `uxTaskGetSystemState()` and hijack a task.

## Description
This demo shows how `uxTaskGetSystemState()` can be abused to leak pointers to TCBs (Task Control Blocks) of other tasks in the system, which can then be targeted for exploits.

## How to run
1. Navigate to the `Demo` directory:
   ```bash
   cd Demo
   ```
2. Clean previous build files:
   ```bash
   make clean
   ```
3. Build the demo:
   ```bash
   make all
   ```
4. Run in QEMU:
   ```bash
   make qemu_start
   ```
