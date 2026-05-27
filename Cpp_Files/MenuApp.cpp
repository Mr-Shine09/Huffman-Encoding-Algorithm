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
    huffmanRoot = nullptr;
    treeBuilt = false;
    codesGenerated = false;
    encodedText = "";
}

//Description:
//      Destructor
// Paramater: None; Returns: None;
MenuApp::~MenuApp() {
    destroyTree(huffmanRoot);
}

// Description:
//      Destroy or Free the tree (private function)
// Parameters: TreeNodes* node; Returns: None
void MenuApp::destroyTree(TreeNode* node){
    //Check for edge case
    if (!node) return;
    //Traverse to delete using Recursive
    destroyTree(node->left);
    destroyTree(node->right);
    delete node;
}

//Description:
//      Build Huffman Tree
// Parameters: None; Return: None;
void MenuApp::buildHuffmanTree(){
    //Check if input has been process
    if (!dataLoaded) {
        cout << "Please enter or read data first. " << endl;
        return;
    }
    // Free any current memory and reset Phase 2/3 state.
    destroyTree(huffmanRoot);
    huffmanRoot = nullptr;
    treeBuilt = false;
    codesGenerated = false;
    encodedText = "";

    // Rebuild the sorted leaf list from the hash table.
    treeList.clear();
    vector<Freq> freqList = hashTable.getFrequencyList();
    for (Freq item : freqList){
        treeList.insertSorted(new TreeNode(item));
    }

    //Merge loop: take out the two smallest and combine then reinsert.
    while (treeList.size() > 1) {
        TreeNode* left = treeList.removeFront();
        TreeNode* right = treeList.removeFront();
        int combined = left->data.frequency + right->data.frequency;
        TreeNode* merged = new TreeNode(combined, left, right);
        treeList.insertSorted(merged);
    }
    huffmanRoot = treeList.removeFront();
    treeBuilt = true;
    std::cout << "Huffman tree built sucessfully" << endl;
}

//Description: 
//      Print the Huffman Tree
//Parameters: None; reuturn: None
void MenuApp::printHuffmanTree(TreeNode* node, int level) const {
    if (node == nullptr) return;

    //Print right subtree first  (recursion)
    printHuffmanTree(node->right, level + 1);
    
    //Print current node, indented by level
    for (int i = 0; i < level; i++){
        cout << "   ";
    }
    if (node->isLeaf()){
        char c = node->data.character;
        if ( c == ' '){
            cout << "[space] (" << node->data.frequency << ")" << endl;
        }
        else if (c == '\n'){
            cout << "[newline] (" << node->data.frequency << ")" << endl;
        }
        else {
            cout << node->data.character << " (" << node->data.frequency << ")" << endl;
        }
    }
    else {
        cout << "(*) (" << node->data.frequency << " )" << endl;
    }
    printHuffmanTree(node->left, level + 1);
}

// Description:
//    Recursively walks the Huffman tree and stores each leaf's
//    binary code in the hash table.
//    Left branch adds '0', right branch adds '1'.
// Parameters:
//    node - Current tree node being visited.
//    code - Binary code string built up so far.
// Returns:
//    None.
void MenuApp::generateCodes(TreeNode* node, string code) {
    if (node == nullptr) return;

    // When we reach a leaf, store its code in the hash table.
    if (node->isLeaf()) {
        // Edge case: if the tree has only one node, give it "0".
        if (code.empty()) code = "0";
        hashTable.setCode(node->data.character, code);
        return;
    }

    // Going left adds a '0', going right adds a '1'.
    generateCodes(node->left,  code + "0");
    generateCodes(node->right, code + "1");
}

// Description:
//    Encodes originalText into a binary string using the Huffman
//    codes stored in the hash table. Stores the result in encodedText.
// Parameters:
//    None.
// Returns:
//    None.
void MenuApp::encodeText() {
    encodedText = "";
    for (char c : originalText) {
        encodedText += hashTable.getCode(c);
    }
    cout << "\nEncoded binary string:\n" << encodedText << endl;
    cout << "\nOriginal size : " << originalText.size() * 8 << " bits\n";
    cout << "Encoded size  : " << encodedText.size()    << " bits\n";
}

// Description:
//    Decodes the stored binary string back to the original text
//    by walking the Huffman tree bit by bit.
// Parameters:
//    None.
// Returns:
//    None.
void MenuApp::decodeText() const {
    if (encodedText.empty()) {
        cout << "No encoded text to decode. Run option 9 first.\n";
        return;
    }

    string decoded = "";
    TreeNode* current = huffmanRoot;

    for (char bit : encodedText) {
        // '0' goes left, '1' goes right.
        if (bit == '0') {
            current = current->left;
        } else {
            current = current->right;
        }

        // When we reach a leaf, we found the next character.
        if (current->isLeaf()) {
            decoded += current->data.character;
            current = huffmanRoot;  // Reset to root for next character.
        }
    }

    cout << "\nDecoded text:\n" << decoded << endl;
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

    // Step 3: Free any previously built Huffman tree and reset all state.
    destroyTree(huffmanRoot);
    huffmanRoot = nullptr;
    treeBuilt = false;
    codesGenerated = false;
    encodedText = "";

    // Step 4: Clear old tree/list data before building new data.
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
    cout << "6. Build Huffman Tree\n";
    cout << "7. Print Huffman Tree\n";
    cout << "8. Generate Huffman Codes\n";
    cout << "9. Encode Text\n";
    cout << "10. Decode Text\n";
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
        // Option 6: Build Huffman Tree
        else if (choice == 6) {
            if (!dataLoaded) {
                cout << "Please enter or read data first.\n";
            } else {
                buildHuffmanTree();
            }
        }
        // Option 7: Print Huffman Tree
        else if (choice == 7) {
            if (!treeBuilt) {
                cout << "Please build the Huffman tree first (option 6).\n";
            } else {
                printHuffmanTree(huffmanRoot, 0);
            }
        }

        // Option 8: Generate Huffman codes and print the code table.
        else if (choice == 8) {
            if (!treeBuilt) {
                cout << "Please build the Huffman tree first (option 6).\n";
            } else {
                generateCodes(huffmanRoot, "");
                codesGenerated = true;
                hashTable.printCodes();
            }
        }

        // Option 9: Encode the original text into a binary string.
        else if (choice == 9) {
            if (!codesGenerated) {
                cout << "Please generate Huffman codes first (option 8).\n";
            } else {
                encodeText();
            }
        }

        // Option 10: Decode the binary string back to original text.
        else if (choice == 10) {
            if (!codesGenerated) {
                cout << "Please generate Huffman codes first (option 8).\n";
            } else {
                decodeText();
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