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
    TreeNodes* huffmanRoot;     //Root of the finished Huffman tree
    bool treeBuilt;             //Tracks whether the tree has been built.

    // Description:
    //    Builds today's required data structures from input text.
    void buildFromText(const std::string& text);

    //Description:
    //      Freee the treee!
    void destroyTree(TreeNode* node);

public:
    // Description:
    //    Default constructor declaration.
    MenuApp();

    // Description:
    //      Destructor
    ~MenuApp();

    // Description:
    //      Builds the tree
    void buildHuffmanTree();

    // Description:
    //      Prints the tree
    void printHuffmanTree(TreeNode* node, int level) const; 

    // Description:
    //    Displays the menu options.
    void displayMenu() const;

    // Description:
    //    Runs the menu loop.
    void run();
};

#endif