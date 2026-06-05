#include "../Header_Files/HashTable.h"
#include <iostream>

using namespace std;

// Description:
//    Default constructor.
//    The HashEntry array automatically starts with empty entries.
// Parameters:
//    None.
// Returns:
//    None.
HashTable::HashTable() {
    // No extra setup needed because each HashEntry has a default constructor.
}

// Description:
//    Converts a character into an array index from 0 to 255.
// Parameters:
//    c - The character being hashed.
// Returns:
//    Integer index for the hash table.
int HashTable::hashFunction(char c) const {
    return static_cast<unsigned char>(c);
}

// Description:
//    Inserts a character into the hash table or updates its frequency
//    if the character is already stored.
// Parameters:
//    c - The character being counted.
// Returns:
//    None.
void HashTable::insertOrUpdate(char c) {
    // Step 1: Convert the character into a valid table index.
    int index = hashFunction(c);

    // Step 2: If this character is new, create a new HashEntry.
    if (!table[index].isOccupied()) {
        table[index] = HashEntry(c);
    }
    // Step 3: If this character already exists, increase its frequency.
    else {
        table[index].incrementFrequency();
    }
}

// Description:
//    Counts the frequency of every character in the input text.
// Parameters:
//    text - The string entered by the user or read from a file.
// Returns:
//    None.
void HashTable::countFrequencies(const string& text) {
    // Go through each character and add/update it in the hash table.
    for (char c : text) {
        insertOrUpdate(c);
    }
}

// Description:
//    Gets the frequency count of a specific character.
// Parameters:
//    c - The character being searched for.
// Returns:
//    The character frequency, or 0 if the character is not found.
int HashTable::getFrequency(char c) const {
    int index = hashFunction(c);

    if (table[index].isOccupied()) {
        return table[index].getFrequency();
    }

    return 0;
}

// Description:
//    Creates a vector of Freq objects from the occupied hash table slots.
//    This vector is sent to Benn's tree/list code.
// Parameters:
//    None.
// Returns:
//    A vector containing all character/frequency pairs.
vector<Freq> HashTable::getFrequencyList() const {
    vector<Freq> list;

    // Search every hash table slot.
    for (int i = 0; i < 256; i++) {
        // Only add characters that appeared in the input.
        if (table[i].isOccupied()) {
            list.push_back(
                Freq(table[i].getCharacter(), table[i].getFrequency())
            );
        }
    }

    return list;
}

// Description:
//    Stores a Huffman code for a given character.
// Parameters:
//    c    - The character to update.
//    code - The binary code string to store.
// Returns:
//    None.
void HashTable::setCode(char c, std::string code) {
    int index = hashFunction(c);
    if (table[index].isOccupied()) {
        table[index].setCode(code);
    }
}

// Description:
//    Retrieves the Huffman code for a given character.
// Parameters:
//    c - The character to look up.
// Returns:
//    The binary code string, or "" if not found.
std::string HashTable::getCode(char c) const {
    int index = hashFunction(c);
    if (table[index].isOccupied()) {
        return table[index].getCode();
    }
    return "";
}

// Description:
//    Prints the Huffman code table.
// Parameters:
//    None.
// Returns:
//    None.
void HashTable::printCodes() const {
    cout << "\nHuffman Code Table\n";
    cout << "------------------\n";
    cout << "Char\tCode\n";

    for (int i = 0; i < 256; i++) {
        if (table[i].isOccupied()) {
            char c = table[i].getCharacter();

            if (c == ' ') {
                cout << "[space]";
            } else if (c == '\n') {
                cout << "[newline]";
            } else if (c == '\t') {
                cout << "[tab]";
            } else {
                cout << c;
            }

            cout << "\t" << table[i].getCode() << endl;
        }
    }
}

// Description:
//    Prints the character frequency table.
// Parameters:
//    None.
// Returns:
//    None.
void HashTable::printFrequencies() const {
    cout << "\nCharacter Frequency Table\n";
    cout << "-------------------------\n";
    cout << "Char\tFrequency\n";

    // Collect all occupied entries into a list.
    vector<Freq> list = getFrequencyList();
    int n = list.size();

    // Selection sort: find the minimum frequency in the unsorted portion
    // and swap it to the front, one pass at a time.
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (list[j].frequency < list[minIdx].frequency) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            Freq temp    = list[i];
            list[i]      = list[minIdx];
            list[minIdx] = temp;
        }
    }

    for (int i = 0; i < n; i++) {
        char c = list[i].character;

        if (c == ' ') {
            cout << "[space]";
        } else if (c == '\n') {
            cout << "[newline]";
        } else if (c == '\t') {
            cout << "[tab]";
        } else {
            cout << c;
        }

        cout << "\t" << list[i].frequency << endl;
    }
}