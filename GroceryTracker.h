#pragma once
//class to keep track of grocery items and their purchase frequency

#ifndef GROCERYTRACKER_H
#define GROCERYTRACKER_H

#include <string>
#include <vector>

class GroceryTracker {
	// public for outside use private for interal use.
public:
	GroceryTracker();                                    // default constructor

	bool LoadItemsFromFile(std::string fileName);        // reads the sales 
	bool WriteBackupFile(std::string fileName) const;    
	int GetItemFrequency(std::string itemName) const;    // menu option 1
	void PrintAllFrequencies() const;                    // menu option 2
	void PrintHistogram() const;                         // menu option 3
	int GetDifferentItemCount() const;                   // unique items

	
private:
	std::vector<std::string> itemNames;                  // one entry per unique item
	std::vector<int> itemCounts;                         // purchase count for item

	void AddItem(std::string itemName);                  // records purchase
	int FindItemIndex(std::string itemName) const;       
	std::string ToLowerCase(std::string text) const;     // match
};

#endif