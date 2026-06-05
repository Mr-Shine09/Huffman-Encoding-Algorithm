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
}

// Description:
//    Converts a character to its 8-bit ASCII binary string.
// Parameters:
//    c - The character to convert.
// Returns:
//    An 8-character string of '0's and '1's.
string MenuApp::toASCIIBinary(char c) const {
    unsigned char uc = static_cast<unsigned char>(c);
    string result = "";
    for (int i = 7; i >= 0; i--) {
        result += ((uc >> i) & 1) ? '1' : '0';
    }
    return result;
}

// Description:
//    Decodes any 0/1 bit string using the current Huffman tree.
// Parameters:
//    bits - A string of '0' and '1' characters to decode.
// Returns:
//    The decoded text, or "" on failure.
string MenuApp::decodeString(const string& bits) const {
    if (huffmanRoot == nullptr || bits.empty()) return "";

    string decoded = "";
    TreeNode* current = huffmanRoot;

    // Edge case: only one unique character in the tree.
    if (huffmanRoot->isLeaf()) {
        for (size_t i = 0; i < bits.size(); i++) {
            decoded += huffmanRoot->data.character;
        }
        return decoded;
    }

    for (char bit : bits) {
        if (bit == '0') current = current->left;
        else            current = current->right;

        if (current == nullptr) return "";  // invalid encoding

        if (current->isLeaf()) {
            decoded += current->data.character;
            current = huffmanRoot;
        }
    }
    return decoded;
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
    originalText = text;
    hashTable = HashTable();

    destroyTree(huffmanRoot);
    huffmanRoot = nullptr;
    treeBuilt = false;
    codesGenerated = false;
    encodedText = "";
    treeList.clear();

    hashTable.countFrequencies(originalText);
    dataLoaded = true;

    // Auto-build the Huffman tree and generate codes so all menu
    // options are immediately available after loading data.
    buildHuffmanTree();
    if (treeBuilt) {
        generateCodes(huffmanRoot, "");
        codesGenerated = true;
    }

    cout << "\nData loaded. Huffman tree built. Codes generated. Ready.\n";
}

// Description:
//    Displays the menu options to the user.
// Parameters:
//    None.
// Returns:
//    None.
void MenuApp::displayMenu() const {
    cout << "\n========== Huffman Encoding Program ==========\n";
    cout << "  -- Setup --\n";
    cout << "  1. Enter text manually\n";
    cout << "  2. Read text from file\n";
    cout << "  -- Menu Options --\n";
    cout << "  3. Print character weights (frequencies)\n";
    cout << "  4. Print Tree (Right-Root-Left, indented)\n";
    cout << "  5. Print Huffman codes for all characters\n";
    cout << "  6. Enter one character  - print its Huffman code\n";
    cout << "  7. Enter a word         - print ASCII binary and Huffman code\n";
    cout << "  8. Enter encoded string - decode and display\n";
    cout << "  9. Encode a text file and save to another file\n";
    cout << "  10. Decode an encoded file and save to another file\n";
    cout << "  0. Quit\n";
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
        displayMenu();
        cin >> choice;
        cin.ignore();

        // Option 1: Enter text manually.
        if (choice == 1) {
            string text;
            cout << "Enter text: ";
            getline(cin, text);
            buildFromText(text);
        }

        // Option 2: Read text from a file.
        else if (choice == 2) {
            string filename;
            cout << "Enter input filename: ";
            getline(cin, filename);
            string text = FileManager::readFile(filename);
            if (!text.empty()) {
                buildFromText(text);
            }
        }

        // Option 3 [PDF #1]: Print character weights (frequencies).
        else if (choice == 3) {
            if (!dataLoaded) {
                cout << "Please load data first (option 1 or 2).\n";
            } else {
                hashTable.printFrequencies();
            }
        }

        // Option 4 [PDF #2]: Print Tree (Right-Root-Left, indented).
        else if (choice == 4) {
            if (!treeBuilt) {
                cout << "Please load data first (option 1 or 2).\n";
            } else {
                cout << "\nHuffman Tree (rotated sideways: root is leftmost, right child is above, left child is below)\n";
                cout << "  (*) = internal node (two children merged)  |  letter = leaf node\n";
                cout << "  Indentation = depth  |  go RIGHT child -> bit 1,  go LEFT child -> bit 0\n";
                cout << string(60, '-') << "\n";
                printHuffmanTree(huffmanRoot, 0);
            }
        }

        // Option 5 [PDF #3]: Print Huffman codes for all characters.
        else if (choice == 5) {
            if (!codesGenerated) {
                cout << "Please load data first (option 1 or 2).\n";
            } else {
                hashTable.printCodes();
            }
        }

        // Option 6 [PDF #4]: Enter one character, print its Huffman code.
        else if (choice == 6) {
            if (!codesGenerated) {
                cout << "Please load data first (option 1 or 2).\n";
            } else {
                char c;
                cout << "Enter a character: ";
                cin.get(c);
                cin.ignore();
                string code = hashTable.getCode(c);
                if (code.empty()) {
                    cout << "Character not found in the Huffman tree.\n";
                } else {
                    cout << "Huffman code for '" << c << "': " << code << "\n";
                }
            }
        }

        // Option 7 [PDF #5]: Enter a word, print ASCII binary + Huffman code.
        else if (choice == 7) {
            if (!codesGenerated) {
                cout << "Please load data first (option 1 or 2).\n";
            } else {
                string word;
                cout << "Enter a word: ";
                getline(cin, word);

                cout << "\nChar\tASCII Binary\tHuffman Code\n";
                cout << "----\t------------\t------------\n";
                string asciiAll = "";
                string huffAll  = "";
                bool allFound   = true;

                for (char c : word) {
                    string ascii = toASCIIBinary(c);
                    string code  = hashTable.getCode(c);
                    asciiAll += ascii;

                    if (c == ' ')  cout << "[sp]";
                    else           cout << c;
                    cout << "\t" << ascii << "\t";

                    if (code.empty()) {
                        cout << "[not in tree]\n";
                        allFound = false;
                    } else {
                        cout << code << "\n";
                        huffAll += code;
                    }
                }

                cout << "\nFull ASCII binary : " << asciiAll << "\n";
                if (allFound) {
                    cout << "Full Huffman code : " << huffAll << "\n";
                }
            }
        }

        // Option 8 [PDF #6]: Enter an encoded string, decode and display.
        else if (choice == 8) {
            if (!codesGenerated) {
                cout << "Please load data first (option 1 or 2).\n";
            } else {
                string bits;
                cout << "Enter encoded binary string (0s and 1s): ";
                getline(cin, bits);
                string decoded = decodeString(bits);
                if (decoded.empty()) {
                    cout << "Could not decode: invalid bit string.\n";
                } else {
                    cout << "Decoded text: " << decoded << "\n";
                }
            }
        }

        // Option 9 [PDF #7]: Encode a text file and save to another file.
        else if (choice == 9) {
            if (!codesGenerated) {
                cout << "Please load data first (option 1 or 2).\n";
            } else {
                string inputFile;
                cout << "Enter input text filename: ";
                getline(cin, inputFile);
                string text = FileManager::readFile(inputFile);
                if (text.empty()) {
                    // readFile already printed the error.
                } else {
                    string encoded = "";
                    bool allFound  = true;
                    for (char c : text) {
                        string code = hashTable.getCode(c);
                        if (code.empty()) {
                            cout << "Error: character not in current Huffman tree.\n";
                            allFound = false;
                            break;
                        }
                        encoded += code;
                    }
                    if (allFound) {
                        string outputFile;
                        cout << "Enter output filename: ";
                        getline(cin, outputFile);
                        FileManager::writeFile(outputFile, encoded);
                        cout << "Original size : " << text.size() * 8 << " bits\n";
                        cout << "Encoded size  : " << encoded.size()  << " bits\n";
                    }
                }
            }
        }

        // Option 10 [PDF #8]: Decode an encoded file and save to another file.
        else if (choice == 10) {
            if (!codesGenerated) {
                cout << "Please load data first (option 1 or 2).\n";
            } else {
                string inputFile;
                cout << "Enter encoded filename: ";
                getline(cin, inputFile);
                string bits = FileManager::readFile(inputFile);
                if (bits.empty()) {
                    // readFile already printed the error.
                } else {
                    string decoded = decodeString(bits);
                    if (decoded.empty()) {
                        cout << "Could not decode file.\n";
                    } else {
                        string outputFile;
                        cout << "Enter output filename: ";
                        getline(cin, outputFile);
                        FileManager::writeFile(outputFile, decoded);
                    }
                }
            }
        }

        // Option 0: Quit.
        else if (choice == 0) {
            cout << "Goodbye.\n";
        }

        else {
            cout << "Invalid option. Please choose 0-10.\n";
        }

    } while (choice != 0);
}