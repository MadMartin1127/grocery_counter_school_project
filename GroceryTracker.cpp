
#include "GroceryTracker.h"

#include <cctype>     
#include <fstream>    
#include <iostream>   

using namespace std;

// constructor initializes the two vectors
GroceryTracker::GroceryTracker() {
    itemNames.clear();
    itemCounts.clear();
}

// Opens the file and reads each item 
bool GroceryTracker::LoadItemsFromFile(string fileName) {
    ifstream inputFile;              
    string currentItem = "";         

    
    itemNames.clear();
    itemCounts.clear();

    inputFile.open(fileName);
    if (!inputFile.is_open()) {
        return false;                 
    }

    
    while (inputFile >> currentItem) {
        AddItem(currentItem);
    }

    inputFile.close();
    return true;
}

// Writes every item name and its purchase count to the file 
bool GroceryTracker::WriteBackupFile(string fileName) const {
    ofstream outputFile;             

    outputFile.open(fileName);
    if (!outputFile.is_open()) {
        return false;
    }

    // One item per line
    for (unsigned int i = 0; i < itemNames.size(); ++i) {
        outputFile << itemNames.at(i) << " " << itemCounts.at(i) << endl;
    }

    outputFile.close();
    return true;
}

// Returns how many times itemName was purchased. 
int GroceryTracker::GetItemFrequency(string itemName) const {
    int itemIndex = FindItemIndex(itemName);

    if (itemIndex == -1) {
        return 0;
    }
    return itemCounts.at(itemIndex);
}

// prints every item followed by the number of times it was purchased. 
void GroceryTracker::PrintAllFrequencies() const {
    for (unsigned int i = 0; i < itemNames.size(); ++i) {
        cout << itemNames.at(i) << " " << itemCounts.at(i) << endl;
    }
}

// histogram / stars next to item name
void GroceryTracker::PrintHistogram() const {
    for (unsigned int i = 0; i < itemNames.size(); ++i) {
        cout << itemNames.at(i) << " ";

        for (int starNumber = 0; starNumber < itemCounts.at(i); ++starNumber) {
            cout << "*";
        }

        cout << endl;
    }
}

// return unique items count
int GroceryTracker::GetDifferentItemCount() const {
    return static_cast<int>(itemNames.size());
}

// Records purchase of item, adds to list or adds to count
void GroceryTracker::AddItem(string itemName) {
    int itemIndex = FindItemIndex(itemName);

    if (itemIndex == -1) {
        itemNames.push_back(itemName);
        itemCounts.push_back(1);
    }
    else {
        itemCounts.at(itemIndex) = itemCounts.at(itemIndex) + 1;
    }
}

// Searches itemNames for itemName and returns its position
int GroceryTracker::FindItemIndex(string itemName) const {
    string searchName = ToLowerCase(itemName);

    for (unsigned int i = 0; i < itemNames.size(); ++i) {
        if (ToLowerCase(itemNames.at(i)) == searchName) {
            return static_cast<int>(i);
        }
    }

    return -1;                       //not found
}

//covert to lowercase 
string GroceryTracker::ToLowerCase(string text) const {
    string lowerText = text;

    for (unsigned int i = 0; i < lowerText.size(); ++i) {
        lowerText.at(i) = static_cast<char>(tolower(lowerText.at(i)));
    }

    return lowerText;
}