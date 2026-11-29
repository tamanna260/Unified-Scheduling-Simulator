# Test Cases – Unified Scheduling Simulator

## 1. CPU Scheduling Test Cases

### Common Process Input

| Process | Arrival Time (AT) | Burst Time (BT) |
|---|---:|---:|
| P1 | 0 | 5 |
| P2 | 1 | 3 |
| P3 | 2 | 2 |

### Test 1: FCFS

- Algorithm: FCFS
- Expected Gantt Chart: P1 → P2 → P3
- Completion Time: P1=5, P2=8, P3=10
- Average Waiting Time: 3.33
- Average Turnaround Time: 6.67
- Result: Passed

### Test 2: SJF Non-Preemptive

- Algorithm: SJF Non-Preemptive
- Expected Gantt Chart: P1 → P3 → P2
- Completion Time: P1=5, P2=10, P3=7
- Average Waiting Time: 3.00
- Average Turnaround Time: 6.33
- Result: Passed

### Test 3: Round Robin

- Algorithm: Round Robin
- Time Quantum: 2
- Expected Gantt Chart: P1 → P2 → P3 → P1 → P2 → P1
- Completion Time: P1=10, P2=9, P3=6
- Average Waiting Time: 4.00
- Average Turnaround Time: 7.33
- Result: Passed

### Test 4: SRTF

- Algorithm: Shortest Remaining Time First
- Expected Gantt Chart: P1 → P2 → P3 → P1
- Completion Time: P1=10, P2=4, P3=6
- Average Waiting Time: 2.33
- Average Turnaround Time: 5.67
- Result: Passed

### Test 5: Priority Non-Preemptive

- Priority: P1=2, P2=1, P3=3
- Higher number means higher priority.
- Expected Gantt Chart: P1 → P3 → P2
- Average Waiting Time: 3.00
- Average Turnaround Time: 6.33
- Result: Passed

### Test 6: Priority Preemptive

- Priority: P1=2, P2=3, P3=1
- Higher number means higher priority.
- Expected Gantt Chart: P1 → P2 → P1 → P3
- Completion Time: P1=8, P2=4, P3=10
- Average Waiting Time: 3.00
- Average Turnaround Time: 6.33
- Result: Passed

## 2. Disk Scheduling Test Cases

### Test 7: Disk Algorithm Comparison

Input:
- Total Cylinders: 200
- Initial Head: 50
- Requests: 98, 183, 37, 122, 14, 124, 65, 67
- Direction: Right

| Algorithm | Total Head Movement | Average Movement |
|---|---:|---:|
| FCFS | 643 | 80.38 |
| SSTF | 205 | 25.62 |
| SCAN | 334 | 41.75 |
| C-SCAN | 385 | 48.12 |
| LOOK | 302 | 37.75 |
| C-LOOK | 325 | 40.62 |

- Best Algorithm: SSTF
- Result: Passed

### Test 8: Same Cylinder Requests

- Initial Head: 50
- Requests: 50, 50, 50, 50
- Expected Total Head Movement: 0
- Result: Passed

### Test 9: Duplicate Requests

- Initial Head: 50
- Requests: 50, 50, 60, 40, 60
- Expected Total Head Movement: 50
- Expected Average Movement: 10.00
- Result: Passed

### Test 10: Minimum and Maximum Cylinder

- Total Cylinders: 200
- Initial Head: 100
- Requests: 0, 199, 0, 199
- Expected Total Head Movement: 697
- Expected Average Movement: 174.25
- Result: Passed

### Test 11: Invalid Request Position

- Total Cylinders: 200
- Initial Head: 100
- Invalid Request: 200
- Expected Output: Invalid Request!
- Result: Passed

### Test 12: Invalid Initial Head

- Total Cylinders: 200
- Invalid Initial Head: 200
- Expected Output: Invalid Input!
- Result: Passed

## 3. Combined Workload Test

### Test 13: CPU and Disk Integration

Input:
- Total Cylinders: 200
- Initial Head: 50
- Number of Processes: 3

| Process | AT | BT | I/O Request Time | Cylinder |
|---|---:|---:|---:|---:|
| P1 | 0 | 6 | 3 | 90 |
| P2 | 1 | 5 | 2 | 20 |
| P3 | 2 | 4 | 2 | 150 |

Expected Results:
- CPU Gantt Chart displayed.
- Disk requests handled using FCFS.
- Disk Request Order: P1 → P2 → P3
- Total Disk Head Movement: 240
- Average Disk Head Movement: 80.00
- Result: Passed

## 4. Input Mode Testing

| Test | Input Mode | Expected Result | Status |
|---|---|---|---|
| 14 | Manual Input | Accept user input | Passed |
| 15 | File Input | Read input from text file | Passed |

## 5. Testing Summary

- CPU Scheduling Algorithms: 6
- Disk Scheduling Tests: 6
- Combined Workload Tests: 1
- Input Mode Tests: 2

**Total Test Cases: 15**

All listed test cases were executed successfully with the expected results.
