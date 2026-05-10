#include "../Header_Files/FileManager.h"
#include <fstream>
#include <sstream>
#include <iostream>

using namespace std;

// Description:
//    Reads all text from a file and returns it as a string.
// Parameters:
//    filename - The name of the file being read.
// Returns:
//    The file contents as a string. Returns an empty string if
//    the file cannot be opened.
string FileManager::readFile(const string& filename) {
    // Try to open the file.
    ifstream file(filename);

    // If the file cannot be opened, show an error.
    if (!file) {
        cout << "Error: Could not open file.\n";
        return "";
    }

    // Read the entire file into a stringstream.
    stringstream buffer;
    buffer << file.rdbuf();

    // Return the file contents as a string.
    return buffer.str();
}

// Description:
//    Writes text data to an output file.
// Parameters:
//    filename - The name of the output file.
//    data - The text being written to the file.
// Returns:
//    None.
void FileManager::writeFile(const string& filename, const string& data) {
    // Try to open the output file.
    ofstream file(filename);

    // If the file cannot be opened, show an error.
    if (!file) {
        cout << "Error: Could not write to file.\n";
        return;
    }

    // Write the data to the file.
    file << data;

    cout << "Data saved to " << filename << endl;
}