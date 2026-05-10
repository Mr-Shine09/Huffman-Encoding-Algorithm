#ifndef FREQ_H
#define FREQ_H

// ==========================================================
// File: Freq.h
// Written by: Benn
// Purpose:
//    Declares the Freq structure.
//    Freq stores one character and its frequency count together.
// ==========================================================

// Struct Purpose:
//    Freq represents the data stored inside each Huffman tree node.
//    Instead of TreeNode storing character and frequency separately,
//    TreeNode stores one Freq object.
struct Freq {
    char character;  // Stores the character from the input text.
    int frequency;  // Stores how many times the character appears.

    // Description:
    //    Default constructor declaration.
    Freq();

    // Description:
    //    Overloaded constructor declaration.
    // Parameters:
    //    c - The character being stored.
    //    f - The frequency count of the character.
    Freq(char c, int f);
};

#endif