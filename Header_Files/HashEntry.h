#ifndef HASHENTRY_H
#define HASHENTRY_H

#include <string>

// ==========================================================
// File: HashEntry.h
// Written by: Oak
// Purpose:
//    Declares one entry in the hash table.
// ==========================================================

// Class Purpose:
//    HashEntry represents one slot in the hash table.
//    For today's work, we mainly use character, frequency,
//    and occupied. Huffman code will be used later.
class HashEntry {
private:
    char character;              // Stores the character.
    int frequency;               // Stores how many times the character appears.
    std::string huffmanCode;     // Stores the Huffman code later.
    bool occupied;               // Tracks whether this slot is used.

public:
    // Description:
    //    Default constructor declaration.
    HashEntry();

    // Description:
    //    Overloaded constructor declaration.
    HashEntry(char c);

    // Description:
    //    Gets the stored character.
    char getCharacter() const;

    // Description:
    //    Gets the frequency count.
    int getFrequency() const;

    // Description:
    //    Gets the Huffman code string.
    std::string getCode() const;

    // Description:
    //    Checks whether this entry is occupied.
    bool isOccupied() const;

    // Description:
    //    Increments the frequency count by one.
    void incrementFrequency();

    // Description:
    //    Sets the Huffman code string.
    void setCode(std::string code);
};

#endif