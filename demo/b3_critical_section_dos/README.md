# B3: Critical Section Denial of Service

Freeze the system using a critical section denial of service.

## Description
This demo shows how any task (even the lowest-priority one) can brick the entire system by entering a critical section and never leaving, effectively blocking the scheduler and context switches.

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
