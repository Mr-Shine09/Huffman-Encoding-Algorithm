#include "../Header_Files/Freq.h"

// Description:
//    Default constructor.
//    Creates an empty Freq object.
// Parameters:
//    None.
// Returns:
//    None.
Freq::Freq() {
    character = '\0';
    frequency = 0;
}

// Description:
//    Overloaded constructor.
//    Creates a Freq object using a character and its frequency.
// Parameters:
//    c - The character being stored.
//    f - The frequency count of the character.
// Returns:
//    None.
Freq::Freq(char c, int f) {
    character = c;
    frequency = f;
}