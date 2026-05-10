#include "../Header_Files/MenuApp.h"
#include "../Header_Files/FileManager.h"
#include "../Header_Files/TreeNode.h"
#include "../Header_Files/Freq.h"

#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Description:
//    Default constructor.
//    Creates a MenuApp object with no loaded data.
// Parameters:
//    None.
// Returns:
//    None.
MenuApp::MenuApp() {
    originalText = "";
    dataLoaded = false;
}

// Description:
//    Builds today's required data structures from input text.
//    It counts frequencies, creates one TreeNode leaf per character,
//    and inserts each leaf into the sorted linked list.
// Parameters:
//    text - Text entered by the user or read from a file.
// Returns:
//    None.
void MenuApp::buildFromText(const string& text) {
    // Step 1: Store the original input text.
    originalText = text;

    // Step 2: Reset the hash table for new data.
    hashTable = HashTable();

    // Step 3: Clear old tree/list data before building new data.
    treeList.clear();

    // Step 4: Count character frequencies using Oak's HashTable.
    hashTable.countFrequencies(originalText);

    // Step 5: Convert hash table entries into Freq objects.
    vector<Freq> freqList = hashTable.getFrequencyList();

    // Step 6: For each Freq object, use Benn's TreeNode code
    // to create a single-node binary tree leaf.
    for (Freq item : freqList) {
        TreeNode* leaf = new TreeNode(item);

        // Step 7: Insert the tree root into Benn's sorted linked list.
        treeList.insertSorted(leaf);
    }

    // Step 8: Mark that the program now has usable data.
    dataLoaded = true;

    cout << "\nData processed successfully.\n";
    cout << "Hash table created.\n";
    cout << "Single-node binary tree leaves created.\n";
    cout << "Sorted linked list created.\n";
}

// Description:
//    Displays the menu options to the user.
// Parameters:
//    None.
// Returns:
//    None.
void MenuApp::displayMenu() const {
    cout << "\n========== Huffman Project Menu ==========\n";
    cout << "1. Enter text manually\n";
    cout << "2. Read text from file\n";
    cout << "3. Print character frequency table\n";
    cout << "4. Print sorted linked list of tree leaves\n";
    cout << "5. Save original text to file\n";
    cout << "0. Quit\n";
    cout << "Choose an option: ";
}

// Description:
//    Runs the full menu loop.
//    This function keeps asking the user for choices until they quit.
// Parameters:
//    None.
// Returns:
//    None.
void MenuApp::run() {
    int choice;

    do {
        // Step 1: Show the menu.
        displayMenu();

        // Step 2: Get the user's menu choice.
        cin >> choice;
        cin.ignore();

        // Option 1: User types text manually.
        if (choice == 1) {
            string text;

            cout << "Enter text: ";
            getline(cin, text);

            buildFromText(text);
        }

        // Option 2: User reads input text from a file.
        else if (choice == 2) {
            string filename;

            cout << "Enter input filename: ";
            getline(cin, filename);

            string text = FileManager::readFile(filename);

            if (!text.empty()) {
                buildFromText(text);
            }
        }

        // Option 3: Print the frequency table.
        else if (choice == 3) {
            if (!dataLoaded) {
                cout << "Please enter or read data first.\n";
            } else {
                hashTable.printFrequencies();
            }
        }

        // Option 4: Print Benn's sorted linked list.
        else if (choice == 4) {
            if (!dataLoaded) {
                cout << "Please enter or read data first.\n";
            } else {
                treeList.printList();
            }
        }

        // Option 5: Save the original text to a file.
        else if (choice == 5) {
            if (!dataLoaded) {
                cout << "Please enter or read data first.\n";
            } else {
                string filename;

                cout << "Enter output filename: ";
                getline(cin, filename);

                FileManager::writeFile(filename, originalText);
            }
        }

        // Option 0: Quit the program.
        else if (choice == 0) {
            cout << "Goodbye.\n";
        }

        // Invalid menu choice.
        else {
            cout << "Invalid option.\n";
        }

    } while (choice != 0);
}