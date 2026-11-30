# A2: Overwrite Stack

Dump saved task context and tamper with saved registers.

## Description
This demo demonstrates how an attacker task can locate a victim task's stack, dump its contents to discover saved registers, and tamper with those registers (such as PC, LR, or R0) to corrupt the victim's execution.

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
