
#ifndef INPUT_H
#define INPUT_H

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

inline ifstream inputFile;

inline istream* getInput()
{
    int choice;

    cout << "\n===== INPUT MODE =====\n";
    cout << "1. Manual Input\n";
    cout << "2. File Input\n";
    cout << "Enter choice: ";

    if(!(cin >> choice))
        return nullptr;

    if(choice == 1)
    {
        cout << "\nManual Input Selected.\n";
        return &cin;
    }

    if(choice == 2)
    {
        string filename;

        cout << "Enter file name: ";
        cin >> filename;

        inputFile.close();
        inputFile.clear();
        inputFile.open(filename);

        if(!inputFile.is_open())
        {
            cout << "File could not be opened!\n";
            return nullptr;
        }

        cout << "\nFile Input Selected.\n";
        return &inputFile;
    }

    cout << "Invalid Input Mode!\n";
    return nullptr;
}

inline void closeInput()
{
    if(inputFile.is_open())
        inputFile.close();

    inputFile.clear();
}

#endif
