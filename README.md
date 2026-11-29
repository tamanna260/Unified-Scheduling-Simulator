# Unified Scheduling Simulator

## Project Overview
Unified Scheduling Simulator is a C++17 console-based project that combines CPU Scheduling and Disk Scheduling in one program.

## Project Objectives
- Simulate different CPU Scheduling algorithms.
- Simulate different Disk Scheduling algorithms.
- Display scheduling results.
- Compare the performance of Disk Scheduling algorithms.

## CPU Scheduling Algorithms
1. FCFS
2. SJF Non-Preemptive
3. Round Robin
4. SRTF
5. Priority Non-Preemptive
6. Priority Preemptive

## Disk Scheduling Algorithms
1. FCFS
2. SSTF
3. SCAN
4. C-SCAN
5. LOOK
6. C-LOOK
7. Compare All

## Technologies Used
- Programming Language: C++
- Standard: C++17
- Platform: Ubuntu Linux
- Interface: Console Based

## Project Files
- `main.cpp` - Main menu and module integration.
- `cpu.cpp` - CPU Scheduling module.
- `disk.cpp` - Disk Scheduling module.

## How to Compile
```bash
g++ -std=c++17 main.cpp cpu.cpp disk.cpp -o simulator
```

## How to Run
```bash
./simulator
```

## Team Project
This project was developed as part of the Operating Systems Lab.
