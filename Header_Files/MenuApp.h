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
    TreeNode* huffmanRoot;       // Root of the finished Huffman tree.
    bool treeBuilt;              // Tracks whether the tree has been built.
    bool codesGenerated;         // Tracks whether Huffman codes have been assigned.
    std::string encodedText;     // Stores the binary-encoded version of originalText.

    // Description:
    //    Builds today's required data structures from input text.
    void buildFromText(const std::string& text);

    // Description:
    //    Frees the tree from memory.
    void destroyTree(TreeNode* node);

    // Description:
    //    Recursively walks the Huffman tree and stores each
    //    leaf's binary code in the hash table.
    void generateCodes(TreeNode* node, std::string code);

    // Description:
    //    Encodes originalText into a binary string using the
    //    Huffman codes stored in the hash table.
    void encodeText();

    // Description:
    //    Decodes the stored binary string back to the original text
    //    by walking the Huffman tree.
    void decodeText() const;

    // Description:
    //    Converts a character to its 8-bit ASCII binary string.
    std::string toASCIIBinary(char c) const;

    // Description:
    //    Decodes any 0/1 bit string using the current Huffman tree.
    std::string decodeString(const std::string& bits) const;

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