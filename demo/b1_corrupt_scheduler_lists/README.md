# B1: Corrupt Scheduler Lists

Corrupt scheduler ready list pointers to disturb task scheduling.

## Description
This demo demonstrates how an attacker task can manipulate the scheduler's internal ready lists. By inserting or modifying list elements, the attacker can force the scheduler to run it continuously and bypass standard round-robin or priority scheduling.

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
