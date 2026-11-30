# B2: Stack Memory Dump

Dump nearby stack memory and recover victim task data.

## Description
This demo illustrates how a task can read memory beyond its own stack boundaries to dump variables and private data (like keys or secure boot tokens) of other tasks.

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
