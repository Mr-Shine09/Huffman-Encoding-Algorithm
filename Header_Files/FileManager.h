#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <string>

// ==========================================================
// File: FileManager.h
// Written by: Oak
// Purpose:
//    Declares file input and output functions.
// ==========================================================

// Class Purpose:
//    FileManager separates file reading and writing from the menu code.
class FileManager {
public:
    // Description:
    //    Reads text from a file.
    static std::string readFile(const std::string& filename);

    // Description:
    //    Writes text to a file.
    static void writeFile(const std::string& filename, const std::string& data);
};

#endif