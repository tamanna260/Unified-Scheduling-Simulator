
#include <iostream>
#include <iomanip>
#include <queue>
#include <vector>
#include <cstdlib>
#include "input.h"

using namespace std;

struct Process
{
    int at, bt;
    int ioAt, cylinder;
    int executed, ct;

    bool arrived;
    bool ioRequested;
    bool finished;
};

struct Block
{
    int pid, start, finish;
};

int combinedWorkload()
{
    int n, totalCylinders, head;

    cout << "\n===== COMBINED WORKLOAD MODE =====\n";

    // Select Input Mode
    istream* in = getInput();

    if(in == nullptr)
        return 0;

    cout << "Enter total cylinders: ";

    if(!(*in >> totalCylinders))
    {
        cout << "Invalid Input!\n";
        closeInput();
        return 0;
    }

    cout << "Enter initial disk head: ";

    if(!(*in >> head))
    {
        cout << "Invalid Input!\n";
        closeInput();
        return 0;
    }

    cout << "Enter number of processes: ";

    if(!(*in >> n))
    {
        cout << "Invalid Input!\n";
        closeInput();
        return 0;
    }

    if(totalCylinders <= 0 || head < 0 ||
       head >= totalCylinders || n < 1 || n > 20)
    {
        cout << "Invalid Input!\n";
        closeInput();
        return 0;
    }

    Process p[20];

    cout << "\nEnter AT, BT, IO Request Time and Disk Cylinder\n";

    for(int i = 0; i < n; i++)
    {
        cout << "P" << i + 1 << ": ";

        if(!(*in >> p[i].at
                 >> p[i].bt
                 >> p[i].ioAt
                 >> p[i].cylinder))
        {
            cout << "Invalid Process Input!\n";
            closeInput();
            return 0;
        }

        if(p[i].at < 0 ||
           p[i].bt <= 1 ||
           p[i].ioAt <= 0 ||
           p[i].ioAt >= p[i].bt ||
           p[i].cylinder < 0 ||
           p[i].cylinder >= totalCylinders)
        {
            cout << "Invalid Process Input!\n";
            closeInput();
            return 0;
        }

        p[i].executed = 0;
        p[i].ct = 0;

        p[i].arrived = false;
        p[i].ioRequested = false;
        p[i].finished = false;
    }

    // All input has been read
    closeInput();

    queue<int> readyQueue;
    queue<int> diskQueue;

    vector<Block> chart;

    int time = 0;
    int completed = 0;

    int cpu = -1;

    int disk = -1;
    int diskFinish = 0;
    int diskCylinder = 0;
    int diskMovement = 0;

    int currentHead = head;
    int totalMovement = 0;

    int diskOrder[20];
    int diskCount = 0;

    // Add CPU Gantt Chart Block
    auto addBlock = [&](int pid, int start, int finish)
    {
        if(!chart.empty() &&
           chart.back().pid == pid &&
           chart.back().finish == start)
        {
            chart.back().finish = finish;
        }
        else
        {
            chart.push_back({pid, start, finish});
        }
    };

    // Simulation
    while(completed < n)
    {
        // New Process Arrival
        for(int i = 0; i < n; i++)
        {
            if(!p[i].arrived && p[i].at <= time)
            {
                readyQueue.push(i);
                p[i].arrived = true;
            }
        }

        // Disk I/O Completion
        if(disk != -1 && diskFinish <= time)
        {
            currentHead = diskCylinder;

            totalMovement += diskMovement;

            cout << "\nP" << disk + 1
                 << " I/O Completed at time "
                 << time << endl;

            readyQueue.push(disk);

            disk = -1;
        }

        // Start Next Disk Request
        if(disk == -1 && !diskQueue.empty())
        {
            disk = diskQueue.front();
            diskQueue.pop();

            diskCylinder = p[disk].cylinder;

            diskMovement = abs(currentHead - diskCylinder);

            int serviceTime = diskMovement;

            if(serviceTime == 0)
                serviceTime = 1;

            diskFinish = time + serviceTime;

            diskOrder[diskCount++] = disk;

            cout << "\nDisk Started P" << disk + 1
                 << " Request: " << diskCylinder
                 << " at time " << time << endl;
        }

        // CPU Process Selection
        if(cpu == -1 && !readyQueue.empty())
        {
            cpu = readyQueue.front();
            readyQueue.pop();
        }

        // CPU Execution
        if(cpu != -1)
        {
            addBlock(cpu, time, time + 1);

            p[cpu].executed++;

            // I/O Request
            if(!p[cpu].ioRequested &&
               p[cpu].executed == p[cpu].ioAt)
            {
                cout << "\nP" << cpu + 1
                     << " Requested I/O at time "
                     << time + 1 << endl;

                p[cpu].ioRequested = true;

                diskQueue.push(cpu);

                cpu = -1;
            }

            // Process Completed
            else if(p[cpu].executed == p[cpu].bt)
            {
                p[cpu].ct = time + 1;

                p[cpu].finished = true;

                completed++;

                cout << "\nP" << cpu + 1
                     << " Completed at time "
                     << time + 1 << endl;

                cpu = -1;
            }
        }
        else
        {
            addBlock(-1, time, time + 1);
        }

        time++;
    }

    // CPU Gantt Chart
    cout << "\n\n========== CPU GANTT CHART ==========\n";

    for(int i = 0; i < (int)chart.size(); i++)
    {
        if(chart[i].pid == -1)
            cout << "| IDLE ";
        else
            cout << "| P" << chart[i].pid + 1 << " ";
    }

    cout << "|\n";

    if(!chart.empty())
    {
        cout << chart[0].start;

        for(int i = 0; i < (int)chart.size(); i++)
        {
            cout << "\t" << chart[i].finish;
        }
    }

    cout << "\n";

    // Process Result Table
    cout << "\n========== PROCESS RESULT ==========\n";

    cout << "PID\tAT\tBT\tIO Time\tCylinder\tCT\n";

    for(int i = 0; i < n; i++)
    {
        cout << "P" << i + 1 << "\t"
             << p[i].at << "\t"
             << p[i].bt << "\t"
             << p[i].ioAt << "\t"
             << p[i].cylinder << "\t\t"
             << p[i].ct << endl;
    }

    // Disk FCFS Order
    cout << "\n========== DISK FCFS ORDER ==========\n";

    cout << "Head " << head;

    for(int i = 0; i < diskCount; i++)
    {
        cout << " -> P" << diskOrder[i] + 1
             << "(" << p[diskOrder[i]].cylinder << ")";
    }

    cout << "\n";

    cout << "\nTotal Disk Head Movement = "
         << totalMovement << endl;

    cout << "Average Head Movement = "
         << fixed << setprecision(2)
         << (float)totalMovement / n << endl;

    cout << "\nCombined Workload Completed!\n";

    return 0;
}
