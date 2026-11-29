
#include <iostream>
#include <iomanip>
#include <queue>
#include <vector>
#include <thread>
#include <chrono>
#include "input.h"

using namespace std;

struct Block
{
    int pid, start, finish;
};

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
                    {
                        next = i;
                    }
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
                    {
                        p = i;
                    }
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
                    {
                        next = i;
                    }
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

    cout << "\n\n\033[36m";
    cout << "========== ANIMATED GANTT CHART ==========\n";
    cout << "\033[0m";

    for(int i = 0; i < chart.size(); i++)
    {
        if(chart[i].pid == -1)
            cout << "\033[90m| IDLE ";

        else
            cout << "\033[32m| P" << chart[i].pid + 1 << " ";

        cout << "\033[0m" << flush;

        this_thread::sleep_for(
            chrono::milliseconds(400)
        );
    }

    cout << "|\n";

    if(!chart.empty())
    {
        cout << chart[0].start;

        for(int i = 0; i < chart.size(); i++)
        {
            cout << "     " << chart[i].finish;
            cout.flush();

            this_thread::sleep_for(
                chrono::milliseconds(200)
            );
        }
    }

    cout << "\n";

    // Result Table

    cout << "\n\nPID\tAT\tBT";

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

    return 0;
}

