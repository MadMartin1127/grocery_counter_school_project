// main.cpp
//Derek Martin
// Grocery Tracker

#include <iostream>
#include <limits>     
#include <string>

#include "GroceryTracker.h"

using namespace std;

// declare input file and .dat for backup 
const string INPUT_FILE_NAME = "TextFile1.txt";
const string BACKUP_FILE_NAME = "frequency.dat";


void PrintMenu();
int GetMenuChoice();
void LookUpOneItem(const GroceryTracker& tracker);

int main() {
    GroceryTracker tracker;          
	int menuChoice = 0;              // declare menuchoice variable to store user input

    cout << "Corner Grocer Item Tracker" << endl;
    cout << "Reading the daily sales record..." << endl;

    // load
    if (!tracker.LoadItemsFromFile(INPUT_FILE_NAME)) {
        cout << "Error: the file \"" << INPUT_FILE_NAME << "\" could not be opened." << endl;
        cout << "Place the file in the same folder as the program and try again." << endl;
		return 1;                     // exit with error code
    }

    cout << tracker.GetDifferentItemCount() << " different items were found." << endl;

    // Step 2: create the backup file
    if (tracker.WriteBackupFile(BACKUP_FILE_NAME)) {
        cout << "Backup file \"" << BACKUP_FILE_NAME << "\" created." << endl;
    }
    else {
        cout << "Warning: the backup file \"" << BACKUP_FILE_NAME
            << "\" could not be created." << endl;
    }

	// display menu loop and exit condition
    do {
        PrintMenu();
        menuChoice = GetMenuChoice();

        if (menuChoice == 1) {
            LookUpOneItem(tracker);
        }
        else if (menuChoice == 2) {
            cout << endl << "Number of times each item was purchased:" << endl;
            tracker.PrintAllFrequencies();
        }
        else if (menuChoice == 3) {
            cout << endl << "Histogram of items purchased:" << endl;
            tracker.PrintHistogram();
        }
        else {
            cout << endl << "Goodbye." << endl;
        }
    } while (menuChoice != 4);

    return 0;
}

// Print menu function 
void PrintMenu() {
    cout << endl;
    cout << "==================== MENU ====================" << endl;
    cout << "1. Look up how often one item was purchased" << endl;
    cout << "2. Print all items and how often each was purchased" << endl;
    cout << "3. Print a histogram of all items purchased" << endl;
    cout << "4. Exit the program" << endl;
    cout << "==============================================" << endl;
}

//get user input for menu 
int GetMenuChoice() {
    int menuChoice = 0;
    bool isValidChoice = false;

    while (!isValidChoice) {
        cout << "Enter your choice (1-4): ";
        cin >> menuChoice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "That is not a number. Please enter 1, 2, 3, or 4." << endl;
        }
        else if (menuChoice < 1 || menuChoice > 4) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a number from 1 to 4." << endl;
        }
        else {
           
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            isValidChoice = true;
        }
    }

    return menuChoice;
}

// Look up one item function
void LookUpOneItem(const GroceryTracker& tracker) {
	string searchItem = "";          //store user input for item to search
    int itemFrequency = 0;           

    cout << "Enter the name of the item to look up: ";
    cin >> searchItem;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    itemFrequency = tracker.GetItemFrequency(searchItem);

    if (itemFrequency == 0) {
        cout << searchItem << " was not purchased today (0 times)." << endl;
    }
    else {
        cout << searchItem << " was purchased " << itemFrequency << " time(s)." << endl;
    }
}