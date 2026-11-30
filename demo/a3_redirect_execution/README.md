# A3: Redirect Execution

Redirect a victim task by overwriting its saved PC/LR.

## Description
This demo shows how a malicious task can find the stack pointer of a target victim task, locate its context frame, and overwrite the saved Link Register (LR) or Program Counter (PC) to force the victim task to execute a malicious function instead of returning to its normal flow.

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
