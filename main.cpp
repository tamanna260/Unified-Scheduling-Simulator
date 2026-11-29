
#include <iostream>
#include <cstdlib>
#include <thread>
#include <chrono>
using namespace std;

int cpuScheduling();
int diskScheduling();
int combinedWorkload();

void loading()
{
    cout << "\nLoading: [";

    for(int i = 0; i < 25; i++)
    {
        cout << "\033[32m#\033[0m" << flush;

        this_thread::sleep_for(
            chrono::milliseconds(50)
        );
    }

    cout << "] 100%\n\n";
}

void welcome()
{
    cout << "\033[36m";
    cout << "========================================\n";
    cout << "       UNIFIED SCHEDULING SIMULATOR\n";
    cout << "========================================\n";
    cout << "\033[0m";

    loading();

    cout << "\033[33m";
    cout << "       Welcome to Our Project!\n";
    cout << "\033[0m";
}

int main()
{
    int choice;

    welcome();

    do
    {
        cout << "\033[36m";
        cout << "\n========================================\n";
        cout << "              MAIN MENU\n";
        cout << "========================================\n";
        cout << "\033[0m";

        cout << "\033[32m";
        cout << "  [1] CPU Scheduling\n";
        cout << "  [2] Disk Scheduling\n";
        cout << "\033[0m";

        cout << "\033[35m";
        cout << "  [3] Combined Workload Mode\n";
        cout << "\033[0m";

        cout << "\033[31m";
        cout << "  [0] Exit\n";
        cout << "\033[0m";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                cpuScheduling();
                break;

            case 2:
                diskScheduling();
                break;

            case 3:
                combinedWorkload();
                break;

            case 0:
                cout << "\nThank you for using our simulator!\n";
                cout << "Program Ended.\n";
                break;

            default:
                cout << "\033[31mInvalid Choice!\033[0m\n";
        }

    } while(choice != 0);

    return 0;
}
