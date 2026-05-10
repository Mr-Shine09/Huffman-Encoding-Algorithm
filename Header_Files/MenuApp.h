#ifndef MENUAPP_H
#define MENUAPP_H

#include <string>
#include "HashTable.h"
#include "SortedLinkedList.h"

// ==========================================================
// File: MenuApp.h
// Written by: Oak
// Uses code written by: Benn
// Purpose:
//    Declares the MenuApp class.
// ==========================================================

// Class Purpose:
//    MenuApp controls the program flow.
//    It owns the HashTable and SortedLinkedList objects.
class MenuApp {
private:
    HashTable hashTable;        // Stores character frequency counts.
    SortedLinkedList treeList;  // Stores TreeNode roots sorted by frequency.
    std::string originalText;   // Stores the original user/file input.
    bool dataLoaded;            // Tracks whether input has been processed.

    // Description:
    //    Builds today's required data structures from input text.
    void buildFromText(const std::string& text);

public:
    // Description:
    //    Default constructor declaration.
    MenuApp();

    // Description:
    //    Displays the menu options.
    void displayMenu() const;

    // Description:
    //    Runs the menu loop.
    void run();
};

#endif