# A1: Modify Task Priority and Delete Task

Modify task priority metadata to stall or starve tasks.

## Description
This demo shows how a compromised or malicious task can gain access to another task's Task Control Block (TCB) to demote its priority and delete it, bypassing standard RTOS isolation.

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
