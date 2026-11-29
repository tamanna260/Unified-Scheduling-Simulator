# Unified Scheduling Simulator

## Project Overview

Unified Scheduling Simulator is a C++17 console-based application that combines CPU Scheduling and Disk Scheduling in one program. It also provides a Combined Workload Mode to simulate CPU execution and disk I/O requests together.

## Project Objectives

- Simulate different CPU Scheduling algorithms.
- Simulate different Disk Scheduling algorithms.
- Display Gantt Charts and scheduling results.
- Calculate scheduling performance metrics.
- Compare Disk Scheduling algorithms.
- Simulate combined CPU and Disk workloads.
- Support both Manual Input and File Input.

## CPU Scheduling Algorithms

1. FCFS (First Come First Serve)
2. SJF (Non-Preemptive)
3. Round Robin
4. SRTF (Shortest Remaining Time First)
5. Priority (Non-Preemptive)
6. Priority (Preemptive)

### CPU Performance Metrics

- Completion Time (CT)
- Turnaround Time (TAT)
- Waiting Time (WT)
- Response Time (RT)
- Average TAT
- Average WT
- Average RT

## Disk Scheduling Algorithms

1. FCFS
2. SSTF
3. SCAN
4. C-SCAN
5. LOOK
6. C-LOOK
7. Compare All

### Disk Performance Metrics

- Disk Head Movement
- Total Head Movement
- Average Head Movement
- Disk Head Movement Path

## Combined Workload Mode

The Combined Workload Mode integrates CPU Scheduling and Disk Scheduling.

- Processes execute using CPU scheduling.
- Processes can request disk I/O.
- Disk requests are handled using FCFS.
- CPU and disk execution are simulated together.
- CPU Gantt Chart and Disk Head Movement Path
