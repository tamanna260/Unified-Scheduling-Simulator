
#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <thread>
#include <chrono>
#include <iomanip>
#include <string>
#include "input.h"

using namespace std;

int n, totalCylinders, head, direction;
int request[100];

// Show Head Path and Movement
int result(int a[], int count)
{
    int currentHead = head;
    int total = 0;

    cout << "\n\n\033[36m";
    cout << "======= ANIMATED DISK HEAD MOVEMENT =======";
    cout << "\033[0m\n";

    cout << "\033[33mHead Position: ";
    cout << currentHead << "\033[0m" << flush;

    this_thread::sleep_for(chrono::milliseconds(500));

    for(int i = 0; i < count; i++)
    {
        total += abs(currentHead - a[i]);
        currentHead = a[i];

        cout << "\033[32m";
        cout << " -> " << currentHead;
        cout << "\033[0m" << flush;

        this_thread::sleep_for(chrono::milliseconds(500));
    }

    cout << "\n\n\033[36m";
    cout << "Total Head Movement = " << total;

    cout << "\nAverage Head Movement = "
         << fixed << setprecision(2)
         << (float)total / n;

    cout << "\033[0m\n";

    return total;
}

// FCFS
int FCFS()
{
    cout << "\n--- FCFS ---\n";
    return result(request, n);
}

// SSTF
int SSTF()
{
    cout << "\n--- SSTF ---\n";

    int a[100], visited[100] = {0};

    for(int i = 0; i < n; i++)
        a[i] = request[i];

    int currentHead = head;
    int total = 0;

    cout << "\033[32m -> " << currentHead
         << "\033[0m" << flush;

    this_thread::sleep_for(chrono::milliseconds(500));

    for(int i = 0; i < n; i++)
    {
        int minimum = 99999;
        int position = -1;

        for(int j = 0; j < n; j++)
        {
            if(visited[j] == 0)
            {
                int distance = abs(currentHead - a[j]);

                if(distance < minimum)
                {
                    minimum = distance;
                    position = j;
                }
            }
        }

        visited[position] = 1;
        total += minimum;
        currentHead = a[position];

        cout << " -> " << currentHead << flush;

        this_thread::sleep_for(chrono::milliseconds(500));
    }

    cout << "\nTotal Head Movement = " << total;

    cout << "\nAverage Head Movement = "
         << fixed << setprecision(2)
         << (float)total / n << endl;

    return total;
}

// SCAN
int SCAN()
{
    cout << "\n--- SCAN ---\n";

    int left[100], right[100];
    int l = 0, r = 0;

    for(int i = 0; i < n; i++)
    {
        if(request[i] < head)
            left[l++] = request[i];
        else
            right[r++] = request[i];
    }

    sort(left, left + l);
    sort(right, right + r);

    int path[105], count = 0;

    if(direction == 1)
    {
        for(int i = l - 1; i >= 0; i--)
            path[count++] = left[i];

        path[count++] = 0;

        for(int i = 0; i < r; i++)
            path[count++] = right[i];
    }
    else
    {
        for(int i = 0; i < r; i++)
            path[count++] = right[i];

        path[count++] = totalCylinders - 1;

        for(int i = l - 1; i >= 0; i--)
            path[count++] = left[i];
    }

    return result(path, count);
}

// C-SCAN
int CSCAN()
{
    cout << "\n--- C-SCAN ---\n";

    int left[100], right[100];
    int l = 0, r = 0;

    for(int i = 0; i < n; i++)
    {
        if(request[i] < head)
            left[l++] = request[i];
        else
            right[r++] = request[i];
    }

    sort(left, left + l);
    sort(right, right + r);

    int path[105], count = 0;

    if(direction == 1)
    {
        for(int i = l - 1; i >= 0; i--)
            path[count++] = left[i];

        path[count++] = 0;
        path[count++] = totalCylinders - 1;

        for(int i = r - 1; i >= 0; i--)
            path[count++] = right[i];
    }
    else
    {
        for(int i = 0; i < r; i++)
            path[count++] = right[i];

        path[count++] = totalCylinders - 1;
        path[count++] = 0;

        for(int i = 0; i < l; i++)
            path[count++] = left[i];
    }

    return result(path, count);
}

// LOOK
int LOOK()
{
    cout << "\n--- LOOK ---\n";

    int left[100], right[100];
    int l = 0, r = 0;

    for(int i = 0; i < n; i++)
    {
        if(request[i] < head)
            left[l++] = request[i];
        else
            right[r++] = request[i];
    }

    sort(left, left + l);
    sort(right, right + r);

    int path[100], count = 0;

    if(direction == 1)
    {
        for(int i = l - 1; i >= 0; i--)
            path[count++] = left[i];

        for(int i = 0; i < r; i++)
            path[count++] = right[i];
    }
    else
    {
        for(int i = 0; i < r; i++)
            path[count++] = right[i];

        for(int i = l - 1; i >= 0; i--)
            path[count++] = left[i];
    }

    return result(path, count);
}

// C-LOOK
int CLOOK()
{
    cout << "\n--- C-LOOK ---\n";

    int left[100], right[100];
    int l = 0, r = 0;

    for(int i = 0; i < n; i++)
    {
        if(request[i] < head)
            left[l++] = request[i];
        else
            right[r++] = request[i];
    }

    sort(left, left + l);
    sort(right, right + r);

    int path[100], count = 0;

    if(direction == 1)
    {
        for(int i = l - 1; i >= 0; i--)
            path[count++] = left[i];

        for(int i = r - 1; i >= 0; i--)
            path[count++] = right[i];
    }
    else
    {
        for(int i = 0; i < r; i++)
            path[count++] = right[i];

        for(int i = 0; i < l; i++)
            path[count++] = left[i];
    }

    return result(path, count);
}

// Compare All
void compareAll()
{
    int fc, ss, sc, cs, lk, cl;

    fc = FCFS();
    ss = SSTF();
    sc = SCAN();
    cs = CSCAN();
    lk = LOOK();
    cl = CLOOK();

    int best = min({fc, ss, sc, cs, lk, cl});

    cout << "\n\n\033[36m";
    cout << "========== COMPARISON TABLE ==========\n";
    cout << "\033[0m";

    cout << "\033[1m";
    cout << left << setw(15) << "Algorithm"
         << setw(18) << "Movement"
         << "Status\n";
    cout << "\033[0m";

    int values[] = {fc, ss, sc, cs, lk, cl};

    string names[] = {
        "FCFS", "SSTF", "SCAN",
        "C-SCAN", "LOOK", "C-LOOK"
    };

    for(int i = 0; i < 6; i++)
    {
        cout << left << setw(15) << names[i]
             << setw(18) << values[i];

        if(values[i] == best)
            cout << "\033[32mBEST\033[0m";

        cout << endl;
    }

    cout << "\n\033[32mBest Movement = "
         << best << "\033[0m\n";
}

// Disk Scheduling Function
int diskScheduling()
{
    cout << "===== DISK SCHEDULING SIMULATOR =====\n";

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

    cout << "Enter initial head position: ";
    if(!(*in >> head))
    {
        cout << "Invalid Input!\n";
        closeInput();
        return 0;
    }

    cout << "Enter number of requests: ";
    if(!(*in >> n))
    {
        cout << "Invalid Input!\n";
        closeInput();
        return 0;
    }

    if(totalCylinders <= 0 || head < 0 ||
       head >= totalCylinders || n <= 0 || n > 100)
    {
        cout << "Invalid Input!\n";
        closeInput();
        return 0;
    }

    cout << "Enter request queue:\n";

    for(int i = 0; i < n; i++)
    {
        if(!(*in >> request[i]))
        {
            cout << "Invalid Request Input!\n";
            closeInput();
            return 0;
        }

        if(request[i] < 0 || request[i] >= totalCylinders)
        {
            cout << "Invalid Request!\n";
            closeInput();
            return 0;
        }
    }

    cout << "Enter direction (1 = Left, 2 = Right): ";

    if(!(*in >> direction))
    {
        cout << "Invalid Direction!\n";
        closeInput();
        return 0;
    }

    if(direction != 1 && direction != 2)
    {
        cout << "Invalid Direction!\n";
        closeInput();
        return 0;
    }

    int choice;

    do
    {
        cout << "\n\n===== MENU =====\n";
        cout << "1. FCFS\n";
        cout << "2. SSTF\n";
        cout << "3. SCAN\n";
        cout << "4. C-SCAN\n";
        cout << "5. LOOK\n";
        cout << "6. C-LOOK\n";
        cout << "7. Compare All\n";
        cout << "0. Exit\n";

        cout << "Enter your choice: ";

        if(!(*in >> choice))
        {
            cout << "Invalid Choice Input!\n";
            closeInput();
            return 0;
        }

        switch(choice)
        {
            case 1:
                FCFS();
                break;

            case 2:
                SSTF();
                break;

            case 3:
                SCAN();
                break;

            case 4:
                CSCAN();
                break;

            case 5:
                LOOK();
                break;

            case 6:
                CLOOK();
                break;

            case 7:
                compareAll();
                break;

            case 0:
                cout << "Program Ended.\n";
                break;

            default:
                cout << "Invalid Choice!\n";
        }

    } while(choice != 0);

    closeInput();

    return 0;
}

