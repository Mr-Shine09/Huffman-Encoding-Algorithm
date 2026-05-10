#include "../Header_Files/HashEntry.h"

// Description:
//    Default constructor.
//    Creates an empty hash table entry.
// Parameters:
//    None.
// Returns:
//    None.
HashEntry::HashEntry() {
    character = '\0';
    frequency = 0;
    huffmanCode = "";
    occupied = false;
}

// Description:
//    Overloaded constructor.
//    Creates a hash entry for a new character.
// Parameters:
//    c - The character being stored.
// Returns:
//    None.
HashEntry::HashEntry(char c) {
    character = c;
    frequency = 1;
    huffmanCode = "";
    occupied = true;
}

// Description:
//    Gets the character stored in this entry.
// Parameters:
//    None.
// Returns:
//    The stored character.
char HashEntry::getCharacter() const {
    return character;
}

// Description:
//    Gets the frequency count.
// Parameters:
//    None.
// Returns:
//    The frequency of the stored character.
int HashEntry::getFrequency() const {
    return frequency;
}

// Description:
//    Gets the Huffman code.
// Parameters:
//    None.
// Returns:
//    The Huffman code string.
std::string HashEntry::getCode() const {
    return huffmanCode;
}

// Description:
//    Checks whether this hash entry is being used.
// Parameters:
//    None.
// Returns:
//    true if occupied, false otherwise.
bool HashEntry::isOccupied() const {
    return occupied;
}

// Description:
//    Increases the frequency count by one.
// Parameters:
//    None.
// Returns:
//    None.
void HashEntry::incrementFrequency() {
    frequency++;
}

// Description:
//    Sets the Huffman code for this character.
//    This will be used in a later stage.
// Parameters:
//    code - The Huffman code string.
// Returns:
//    None.
void HashEntry::setCode(std::string code) {
    huffmanCode = code;
}