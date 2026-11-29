
#include <iostream>
using namespace std;

int cpuScheduling();
int diskScheduling();

int main()
{
    int choice;

    do
    {
        cout << "\n===== UNIFIED SCHEDULING SIMULATOR =====\n";
        cout << "1. CPU Scheduling\n";
        cout << "2. Disk Scheduling\n";
        cout << "0. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                cpuScheduling();
                break;

            case 2:
                diskScheduling();
                break;

            case 0:
                cout << "Program Ended.\n";
                break;

            default:
                cout << "Invalid Choice!\n";
        }

    } while(choice != 0);

    return 0;
}
