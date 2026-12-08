
#include <iostream>
#include <iomanip>
#include <queue>
#include <vector>
#include <thread>
#include <chrono>
#include <algorithm>
#include "input.h"

using namespace std;

struct Block
{
    int pid, start, finish;
};

// FCFS Average WT

float calculateFCFS(int n, int at[], int bt[])
{
    int ct[20], wt[20], tat[20];
    bool done[20] = {false};
    int time = 0;
    float avgWT = 0;

    for(int c = 0; c < n; c++)
    {
        int pos = -1;

        for(int i = 0; i < n; i++)
        {
            if(!done[i] &&
               (pos == -1 || at[i] < at[pos]))
                pos = i;
        }

        if(time < at[pos])
            time = at[pos];

        time += bt[pos];
        ct[pos] = time;
        done[pos] = true;
    }

    for(int i = 0; i < n; i++)
    {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];
        avgWT += wt[i];
    }

    return avgWT / n;
}

// SJF Average WT

float calculateSJF(int n, int at[], int bt[])
{
    int ct[20], wt[20], tat[20];
    bool done[20] = {false};
    int time = 0;
    float avgWT = 0;

    for(int c = 0; c < n; c++)
    {
        int pos = -1;

        for(int i = 0; i < n; i++)
        {
            if(!done[i] && at[i] <= time)
            {
                if(pos == -1 || bt[i] < bt[pos])
                    pos = i;
            }
        }

        if(pos == -1)
        {
            int next = -1;

            for(int i = 0; i < n; i++)
            {
                if(!done[i] &&
                   (next == -1 || at[i] < at[next]))
                    next = i;
            }

            time = at[next];
            continue;
        }

        time += bt[pos];
        ct[pos] = time;
        done[pos] = true;
    }

    for(int i = 0; i < n; i++)
    {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];
        avgWT += wt[i];
    }

    return avgWT / n;
}

// Round Robin Average WT

float calculateRR(int n, int at[], int bt[], int quantum)
{
    int ct[20], rem[20];
    int added[20] = {0};

    queue<int> q;

    int time = 0;
    int completed = 0;
    float avgWT = 0;

    for(int i = 0; i < n; i++)
        rem[i] = bt[i];

    while(completed < n)
    {
        for(int i = 0; i < n; i++)
        {
            if(!added[i] && at[i] <= time)
            {
                q.push(i);
                added[i] = 1;
            }
        }

        if(q.empty())
        {
            int next = -1;

            for(int i = 0; i < n; i++)
            {
                if(!added[i] &&
                   (next == -1 || at[i] < at[next]))
                    next = i;
            }

            time = at[next];
            continue;
        }

        int p = q.front();
        q.pop();

        int run = min(rem[p], quantum);

        time += run;
        rem[p] -= run;

        for(int i = 0; i < n; i++)
        {
            if(!added[i] && at[i] <= time)
            {
                q.push(i);
                added[i] = 1;
            }
        }

        if(rem[p] > 0)
            q.push(p);
        else
        {
            ct[p] = time;
            completed++;
        }
    }

    for(int i = 0; i < n; i++)
    {
        int tat = ct[i] - at[i];
        int wt = tat - bt[i];

        avgWT += wt;
    }

    return avgWT / n;
}

// CPU Scheduling

int cpuScheduling()
{
    istream* in = getInput();

    if(in == nullptr)
        return 0;

    int n, choice;
    int at[20], bt[20], priority[20] = {0};

    if(!(*in >> n) || n < 1 || n > 20)
    {
        cout << "Invalid number of processes!\n";
        closeInput();
        return 0;
    }

    for(int i = 0; i < n; i++)
    {
        cout << "Enter AT and BT for P" << i + 1 << ": ";

        if(!(*in >> at[i] >> bt[i]) ||
           at[i] < 0 || bt[i] <= 0)
        {
            cout << "Invalid input!\n";
            closeInput();
            return 0;
        }
    }

    cout << "\n1. FCFS";
    cout << "\n2. SJF (Non-Preemptive)";
    cout << "\n3. Round Robin";
    cout << "\n4. SRTF";
    cout << "\n5. Priority (Non-Preemptive)";
    cout << "\n6. Priority (Preemptive)";
    cout << "\nEnter choice: ";

    if(!(*in >> choice) || choice < 1 || choice > 6)
    {
        cout << "Invalid choice!\n";
        closeInput();
        return 0;
    }

    if(choice == 5 || choice == 6)
    {
        for(int i = 0; i < n; i++)
        {
            cout << "Enter Priority for P" << i + 1 << ": ";

            if(!(*in >> priority[i]))
            {
                cout << "Invalid Priority!\n";
                closeInput();
                return 0;
            }
        }
    }

    int quantum = 0;

    if(choice == 3)
    {
        cout << "Enter Time Quantum: ";

        if(!(*in >> quantum) || quantum <= 0)
        {
            cout << "Invalid Time Quantum!\n";
            closeInput();
            return 0;
        }
    }

    closeInput();

    int ct[20] = {0};
    int tat[20], wt[20], rt[20];

    int rem[20], first[20];
    int done[20] = {0};

    for(int i = 0; i < n; i++)
    {
        rem[i] = bt[i];
        first[i] = -1;
    }

    vector<Block> chart;

    int time = 0;
    int completed = 0;

    auto addBlock = [&](int p, int s, int e)
    {
        if(!chart.empty() &&
           chart.back().pid == p &&
           chart.back().finish == s)
        {
            chart.back().finish = e;
        }
        else
        {
            chart.push_back({p, s, e});
        }
    };

    // FCFS, SJF and Non-Preemptive Priority

    if(choice == 1 || choice == 2 || choice == 5)
    {
        while(completed < n)
        {
            int pos = -1;

            for(int i = 0; i < n; i++)
            {
                if(done[i] == 0 && at[i] <= time)
                {
                    if(pos == -1)
                        pos = i;

                    else if(choice == 1 && at[i] < at[pos])
                        pos = i;

                    else if(choice == 2 && bt[i] < bt[pos])
                        pos = i;

                    else if(choice == 5 &&
                            priority[i] > priority[pos])
                        pos = i;
                }
            }

            if(pos == -1)
            {
                int next = -1;

                for(int i = 0; i < n; i++)
                {
                    if(done[i] == 0 &&
                       (next == -1 || at[i] < at[next]))
                        next = i;
                }

                addBlock(-1, time, at[next]);
                time = at[next];
                continue;
            }

            if(first[pos] == -1)
                first[pos] = time;

            int start = time;
            time += bt[pos];

            addBlock(pos, start, time);

            ct[pos] = time;
            done[pos] = 1;
            completed++;
        }
    }

    // Round Robin

    else if(choice == 3)
    {
        queue<int> q;
        int added[20] = {0};

        while(completed < n)
        {
            for(int i = 0; i < n; i++)
            {
                if(added[i] == 0 && at[i] <= time)
                {
                    q.push(i);
                    added[i] = 1;
                }
            }

            if(q.empty())
            {
                int p = -1;

                for(int i = 0; i < n; i++)
                {
                    if(added[i] == 0 &&
                       (p == -1 || at[i] < at[p]))
                        p = i;
                }

                addBlock(-1, time, at[p]);
                time = at[p];
                continue;
            }

            int p = q.front();
            q.pop();

            if(first[p] == -1)
                first[p] = time;

            int run = rem[p];

            if(run > quantum)
                run = quantum;

            int start = time;
            time += run;
            rem[p] -= run;

            addBlock(p, start, time);

            for(int i = 0; i < n; i++)
            {
                if(added[i] == 0 && at[i] <= time)
                {
                    q.push(i);
                    added[i] = 1;
                }
            }

            if(rem[p] > 0)
                q.push(p);
            else
            {
                ct[p] = time;
                completed++;
            }
        }
    }

    // SRTF and Preemptive Priority

    else if(choice == 4 || choice == 6)
    {
        while(completed < n)
        {
            int pos = -1;

            for(int i = 0; i < n; i++)
            {
                if(rem[i] > 0 && at[i] <= time)
                {
                    if(pos == -1)
                        pos = i;

                    else if(choice == 4 && rem[i] < rem[pos])
                        pos = i;

                    else if(choice == 6 &&
                            priority[i] > priority[pos])
                        pos = i;
                }
            }

            if(pos == -1)
            {
                int next = -1;

                for(int i = 0; i < n; i++)
                {
                    if(rem[i] > 0 &&
                       (next == -1 || at[i] < at[next]))
                        next = i;
                }

                addBlock(-1, time, at[next]);
                time = at[next];
                continue;
            }

            if(first[pos] == -1)
                first[pos] = time;

            int start = time;
            time++;
            rem[pos]--;

            addBlock(pos, start, time);

            if(rem[pos] == 0)
            {
                ct[pos] = time;
                completed++;
            }
        }
    }

    // Calculate Results

    float avgWT = 0;
    float avgTAT = 0;
    float avgRT = 0;

    for(int i = 0; i < n; i++)
    {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];
        rt[i] = first[i] - at[i];

        avgWT += wt[i];
        avgTAT += tat[i];
        avgRT += rt[i];
    }

    // Animated Gantt Chart

    cout << "\n\n========== ANIMATED GANTT CHART ==========\n";

    for(int i = 0; i < chart.size(); i++)
    {
        if(chart[i].pid == -1)
            cout << "| IDLE ";
        else
            cout << "| P" << chart[i].pid + 1 << " ";

        cout << flush;

        this_thread::sleep_for(
            chrono::milliseconds(300)
        );
    }

    cout << "|\n";

    if(!chart.empty())
    {
        cout << chart[0].start;

        for(int i = 0; i < chart.size(); i++)
            cout << "     " << chart[i].finish;
    }

    cout << "\n";

    // Result Table

    cout << "\nPID\tAT\tBT";

    if(choice == 5 || choice == 6)
        cout << "\tPriority";

    cout << "\tCT\tTAT\tWT\tRT\n";

    for(int i = 0; i < n; i++)
    {
        cout << "P" << i + 1 << "\t"
             << at[i] << "\t"
             << bt[i] << "\t";

        if(choice == 5 || choice == 6)
            cout << priority[i] << "\t";

        cout << ct[i] << "\t"
             << tat[i] << "\t"
             << wt[i] << "\t"
             << rt[i] << "\n";
    }

    cout << fixed << setprecision(2);

    cout << "\nAverage WT = " << avgWT / n;
    cout << "\nAverage TAT = " << avgTAT / n;
    cout << "\nAverage RT = " << avgRT / n << "\n";

    // CPU Utilization and Throughput

    int totalBusyTime = 0;

    for(int i = 0; i < n; i++)
        totalBusyTime += bt[i];

    int totalExecutionTime =
        chart.back().finish - chart.front().start;

    double cpuUtilization =
        (double)totalBusyTime / totalExecutionTime * 100;

    double throughput =
        (double)n / totalExecutionTime;

    cout << "\n========== CPU PERFORMANCE ==========\n";

    cout << "Total Busy Time = " << totalBusyTime;
    cout << "\nTotal Execution Time = " << totalExecutionTime;
    cout << "\nCPU Utilization = " << cpuUtilization << "%";
    cout << "\nThroughput = " << throughput
         << " processes/unit time\n";

    // CPU Comparison Table

    float fcfsWT = calculateFCFS(n, at, bt);
    float sjfWT = calculateSJF(n, at, bt);
    float rrWT = calculateRR(n, at, bt, 2);

    float best = min({fcfsWT, sjfWT, rrWT});

    cout << "\n========== CPU COMPARISON TABLE ==========\n";

    cout << "Algorithm\tAverage WT\tStatus\n";

    cout << "FCFS\t\t" << fcfsWT << "\t\t";

    if(fcfsWT == best)
        cout << "BEST";

    cout << "\n";

    cout << "SJF\t\t" << sjfWT << "\t\t";

    if(sjfWT == best)
        cout << "BEST";

    cout << "\n";

    cout << "Round Robin\t" << rrWT << "\t\t";

    if(rrWT == best)
        cout << "BEST";

    cout << "\n";

    cout << "==========================================\n";

    return 0;
}
