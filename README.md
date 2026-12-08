## Requirements and Dependencies

To build and run this project, you need:

- Ubuntu Linux or another Linux-based operating system.
- GCC/G++ compiler.
- GNU Make.
- C++17 support.
- C++ Standard Library and Thread Library.

## Installation Instructions

1. Open the Ubuntu Terminal.
2. Clone the repository:

```bash
git clone https://github.com/tamanna260/Unified-Scheduling-Simulator.git
```

3. Navigate to the project directory:

```bash
cd Unified-Scheduling-Simulator
```

## Build Instructions

Compile the project using GNU Make:

```bash
make
```

To remove the compiled executable:

```bash
make clean
```

## Execution Instructions

After successful compilation, run the application using:

```bash
make run
```

Alternatively, execute the compiled program directly:

```bash
./simulator
```

## User Guide

When the application starts, the main menu provides three major options:

1. CPU Scheduling
2. Disk Scheduling
3. Combined Workload Mode
0. Exit

### CPU Scheduling

- Select CPU Scheduling from the main menu.
- Choose Manual Input or File Input.
- Select a CPU Scheduling algorithm.
- Enter the required process information.
- View the Gantt Chart, result table, and performance metrics.

Available algorithms:

- FCFS
- SJF (Non-Preemptive)
- Round Robin
- SRTF
- Priority (Non-Preemptive)
- Priority (Preemptive)

### Disk Scheduling

- Select Disk Scheduling from the main menu.
- Choose Manual Input or File Input.
- Select a Disk Scheduling algorithm.
- Enter the disk cylinder information, initial head position, and requests.
- View the disk head movement path and total head movement.

Available algorithms:

- FCFS
- SSTF
- SCAN
- C-SCAN
- LOOK
- C-LOOK
- Compare All

### Combined Workload Mode

- Select Combined Workload Mode from the main menu.
- Provide the required process and disk I/O information.
- The CPU processes are simulated using FCFS scheduling.
- Disk I/O requests are handled using FCFS.
- View the CPU Gantt Chart and Disk Head Movement Path.

## Input Methods

The application supports two input methods:

**1. Manual Input**

Users can enter process information and disk requests directly through the terminal.

**2. File Input**

Users can provide input through the following sample files:

- `cpu_input.txt`
- `disk_input.txt`
- `combined_input.txt`

Follow the application's prompts to select the input method and provide the required information.

## Testing Instructions

The project includes documented test cases in:

`TEST_CASES.md`

The test cases cover CPU Scheduling, Disk Scheduling, input validation, and relevant boundary or invalid input conditions.

To review the test cases, open the file:

```bash
cat TEST_CASES.md
```

## Project Structure

```text
Unified-Scheduling-Simulator/
│
├── main.cpp
├── cpu.cpp
├── disk.cpp
├── combined.cpp
├── input.h
├── Makefile
│
├── cpu_input.txt
├── disk_input.txt
├── combined_input.txt
│
├── README.md
└── TEST_CASES.md
```

## Limitations and Future Improvements

Some possible future improvements include:

- CSV result export.
- Random workload generation.
- More advanced workload simulation.
- Additional performance analysis features.

## Conclusion

Unified Scheduling Simulator provides a console-based platform for learning and comparing CPU and Disk Scheduling algorithms. It combines algorithm simulation, performance calculations, input validation, and visual output in one application.
