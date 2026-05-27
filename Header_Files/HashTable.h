#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <string>
#include <vector>
#include "HashEntry.h"
#include "Freq.h"

// ==========================================================
// File: HashTable.h
// Written by: Oak
// Purpose:
//    Declares the HashTable class.
//    The hash table counts how often each character appears.
// ==========================================================

// Class Purpose:
//    HashTable stores character frequency data.
//    The table has 256 slots, one for each possible unsigned char value.
class HashTable {
private:
    HashEntry table[256];  // Stores one HashEntry per possible character value.

    // Description:
    //    Converts a character into an array index from 0 to 255.
    int hashFunction(char c) const;

public:
    // Description:
    //    Default constructor declaration.
    HashTable();

    // Description:
    //    Inserts a character or updates its frequency.
    void insertOrUpdate(char c);

    // Description:
    //    Counts the frequency of every character in a string.
    void countFrequencies(const std::string& text);

    // Description:
    //    Gets the frequency count of a specific character.
    int getFrequency(char c) const;

    // Description:
    //    Converts occupied hash table entries into Freq objects.
    std::vector<Freq> getFrequencyList() const;

    // Description:
    //    Prints the character frequency table.
    void printFrequencies() const;

    // Description:
    //    Stores a Huffman code for a given character.
    void setCode(char c, std::string code);

    // Description:
    //    Retrieves the Huffman code for a given character.
    std::string getCode(char c) const;

    // Description:
    //    Prints the Huffman code assigned to each character.
    void printCodes() const;
};

#endif