// ==========================================================
// File: test_huffman.cpp
// Written by: Benn & Oak
// Purpose:
//    Unit tests for the Huffman Encoding project.
//    Tests all components required by the CIS22C Honors PDF.
//
// Compile from project root:
//   g++ -std=c++11 test_huffman.cpp \
//       Cpp_Files/HashEntry.cpp Cpp_Files/HashTable.cpp \
//       Cpp_Files/Freq.cpp Cpp_Files/TreeNode.cpp \
//       Cpp_Files/SortedLinkedList.cpp Cpp_Files/ListNode.cpp \
//       -I. -o huffman_test
// Run: ./huffman_test
// ==========================================================

#include <iostream>
#include <string>
#include <vector>
#include "Header_Files/HashTable.h"
#include "Header_Files/SortedLinkedList.h"
#include "Header_Files/TreeNode.h"
#include "Header_Files/Freq.h"

using namespace std;

// ── Test counters ──────────────────────────────────────────
static int passed = 0;
static int failed = 0;

void CHECK(bool condition, const string& name) {
    if (condition) {
        cout << "[PASS] " << name << "\n";
        passed++;
    } else {
        cout << "[FAIL] " << name << "\n";
        failed++;
    }
}

// ── Test helpers (mirror MenuApp's private pipeline) ───────

// Build the Huffman tree from a hash table (same algorithm as MenuApp).
TreeNode* buildTree(HashTable& ht) {
    SortedLinkedList list;
    vector<Freq> freqs = ht.getFrequencyList();
    for (Freq f : freqs) {
        list.insertSorted(new TreeNode(f));
    }
    while (list.size() > 1) {
        TreeNode* left  = list.removeFront();
        TreeNode* right = list.removeFront();
        int sum = left->data.frequency + right->data.frequency;
        list.insertSorted(new TreeNode(sum, left, right));
    }
    return list.removeFront();
}

// Walk the tree and store codes in the hash table.
void generateCodes(TreeNode* node, const string& code, HashTable& ht) {
    if (!node) return;
    if (node->isLeaf()) {
        ht.setCode(node->data.character, code.empty() ? "0" : code);
        return;
    }
    generateCodes(node->left,  code + "0", ht);
    generateCodes(node->right, code + "1", ht);
}

// Decode a 0/1 bit string using a Huffman tree.
string decodeString(const string& bits, TreeNode* root) {
    if (!root || bits.empty()) return "";
    string result = "";
    TreeNode* cur = root;
    if (root->isLeaf()) {
        for (size_t i = 0; i < bits.size(); i++)
            result += root->data.character;
        return result;
    }
    for (char bit : bits) {
        cur = (bit == '0') ? cur->left : cur->right;
        if (!cur) return "";
        if (cur->isLeaf()) { result += cur->data.character; cur = root; }
    }
    return result;
}

// Convert a char to its 8-bit ASCII binary string.
string toASCIIBinary(char c) {
    unsigned char uc = static_cast<unsigned char>(c);
    string result = "";
    for (int i = 7; i >= 0; i--)
        result += ((uc >> i) & 1) ? '1' : '0';
    return result;
}

// Free tree memory.
void destroyTree(TreeNode* node) {
    if (!node) return;
    destroyTree(node->left);
    destroyTree(node->right);
    delete node;
}

// ============================================================
// TEST GROUP 1: HashTable
// ============================================================
void testHashTable() {
    cout << "\n=== HashTable Tests ===\n";

    // T1: Empty table returns 0 for any character.
    {
        HashTable ht;
        CHECK(ht.getFrequency('a') == 0, "T01: Empty table getFrequency('a') = 0");
        CHECK(ht.getFrequency('Z') == 0, "T01: Empty table getFrequency('Z') = 0");
        CHECK(ht.getFrequency(' ') == 0, "T01: Empty table getFrequency(space) = 0");
    }

    // T2: Single insertOrUpdate gives frequency 1.
    {
        HashTable ht;
        ht.insertOrUpdate('a');
        CHECK(ht.getFrequency('a') == 1, "T02: Single insertOrUpdate gives freq 1");
        CHECK(ht.getFrequency('b') == 0, "T02: Other char still 0 after insert");
    }

    // T3: Repeated insertOrUpdate increments frequency.
    {
        HashTable ht;
        ht.insertOrUpdate('x');
        ht.insertOrUpdate('x');
        ht.insertOrUpdate('x');
        CHECK(ht.getFrequency('x') == 3, "T03: Three inserts give freq 3");
    }

    // T4: countFrequencies with "Mississippi" (PDF example).
    {
        HashTable ht;
        ht.countFrequencies("Mississippi");
        CHECK(ht.getFrequency('M') == 1, "T04: M appears 1 time in 'Mississippi'");
        CHECK(ht.getFrequency('i') == 4, "T04: i appears 4 times in 'Mississippi'");
        CHECK(ht.getFrequency('s') == 4, "T04: s appears 4 times in 'Mississippi'");
        CHECK(ht.getFrequency('p') == 2, "T04: p appears 2 times in 'Mississippi'");
        CHECK(ht.getFrequency('z') == 0, "T04: z appears 0 times in 'Mississippi'");
    }

    // T5: getFrequencyList returns correct number of unique characters.
    {
        HashTable ht;
        ht.countFrequencies("Mississippi");
        vector<Freq> list = ht.getFrequencyList();
        CHECK((int)list.size() == 4, "T05: 'Mississippi' has 4 unique characters");
    }

    // T6: setCode and getCode roundtrip.
    {
        HashTable ht;
        ht.insertOrUpdate('a');
        ht.setCode('a', "101");
        CHECK(ht.getCode('a') == "101", "T06: setCode/getCode roundtrip for 'a'");
    }

    // T7: getCode returns empty string for unseen character.
    {
        HashTable ht;
        CHECK(ht.getCode('z') == "", "T07: getCode returns empty for unseen char");
    }

    // T8: setCode does nothing for a character not in the table.
    {
        HashTable ht;
        ht.setCode('q', "111");
        CHECK(ht.getCode('q') == "", "T08: setCode on absent char has no effect");
    }

    // T9: Special characters (space, newline, tab) are tracked.
    {
        HashTable ht;
        ht.countFrequencies("a b\nc\td");
        CHECK(ht.getFrequency(' ')  == 1, "T09: Space counted correctly");
        CHECK(ht.getFrequency('\n') == 1, "T09: Newline counted correctly");
        CHECK(ht.getFrequency('\t') == 1, "T09: Tab counted correctly");
    }

    // T10: All 256 ASCII values can be stored.
    {
        HashTable ht;
        for (int i = 0; i < 256; i++)
            ht.insertOrUpdate(static_cast<char>(i));
        bool allOk = true;
        for (int i = 0; i < 256; i++)
            if (ht.getFrequency(static_cast<char>(i)) != 1) { allOk = false; break; }
        CHECK(allOk, "T10: All 256 ASCII values stored with freq 1");
    }
}

// ============================================================
// TEST GROUP 2: SortedLinkedList
// ============================================================
void testSortedLinkedList() {
    cout << "\n=== SortedLinkedList Tests ===\n";

    // T11: New list is empty.
    {
        SortedLinkedList list;
        CHECK(list.isEmpty(),    "T11: New list isEmpty() = true");
        CHECK(list.size() == 0, "T11: New list size() = 0");
    }

    // T12: insertSorted maintains ascending frequency order.
    {
        SortedLinkedList list;
        list.insertSorted(new TreeNode('c', 3));
        list.insertSorted(new TreeNode('a', 1));
        list.insertSorted(new TreeNode('b', 2));
        CHECK(list.size() == 3, "T12: Size = 3 after 3 inserts");

        TreeNode* n1 = list.removeFront();
        CHECK(n1->data.frequency == 1, "T12: 1st removed has lowest freq (1)");
        destroyTree(n1);

        TreeNode* n2 = list.removeFront();
        CHECK(n2->data.frequency == 2, "T12: 2nd removed has middle freq (2)");
        destroyTree(n2);

        TreeNode* n3 = list.removeFront();
        CHECK(n3->data.frequency == 3, "T12: 3rd removed has highest freq (3)");
        destroyTree(n3);
    }

    // T13: removeFront on empty list returns nullptr.
    {
        SortedLinkedList list;
        CHECK(list.removeFront() == nullptr,
              "T13: removeFront on empty list returns nullptr");
    }

    // T14: Single element insert and remove.
    {
        SortedLinkedList list;
        list.insertSorted(new TreeNode('z', 5));
        CHECK(list.size() == 1, "T14: Size = 1 after one insert");

        TreeNode* node = list.removeFront();
        CHECK(node != nullptr,            "T14: removeFront returns non-null");
        CHECK(node->data.character == 'z',"T14: Correct character retrieved");
        CHECK(node->data.frequency == 5,  "T14: Correct frequency retrieved");
        destroyTree(node);

        CHECK(list.isEmpty(), "T14: List empty after removing only element");
    }

    // T15: Equal-frequency nodes maintain insertion order (stable sort).
    {
        SortedLinkedList list;
        list.insertSorted(new TreeNode('i', 4));
        list.insertSorted(new TreeNode('s', 4));

        TreeNode* first = list.removeFront();
        CHECK(first->data.frequency == 4, "T15: First of equal-freq pair has freq 4");
        CHECK(first->data.character == 'i',
              "T15: Equal freq: first inserted comes out first");
        destroyTree(first);

        TreeNode* second = list.removeFront();
        CHECK(second->data.character == 's',
              "T15: Equal freq: second inserted comes out second");
        destroyTree(second);
    }

    // T16: clear() resets the list.
    {
        SortedLinkedList list;
        list.insertSorted(new TreeNode('a', 1));
        list.insertSorted(new TreeNode('b', 2));
        list.clear();
        CHECK(list.isEmpty(),    "T16: List isEmpty() after clear()");
        CHECK(list.size() == 0, "T16: List size() = 0 after clear()");
    }

    // T17: insert front (new smallest frequency).
    {
        SortedLinkedList list;
        list.insertSorted(new TreeNode('b', 5));
        list.insertSorted(new TreeNode('a', 1));
        TreeNode* front = list.removeFront();
        CHECK(front->data.frequency == 1, "T17: Newly inserted smallest comes to front");
        destroyTree(front);
        destroyTree(list.removeFront());
    }
}

// ============================================================
// TEST GROUP 3: TreeNode
// ============================================================
void testTreeNode() {
    cout << "\n=== TreeNode Tests ===\n";

    // T18: Leaf node constructed with char/freq.
    {
        TreeNode* leaf = new TreeNode('a', 5);
        CHECK(leaf->isLeaf(),              "T18: New leaf isLeaf() = true");
        CHECK(leaf->data.character == 'a', "T18: Leaf stores correct character");
        CHECK(leaf->data.frequency == 5,   "T18: Leaf stores correct frequency");
        CHECK(leaf->left  == nullptr,      "T18: Leaf left child is null");
        CHECK(leaf->right == nullptr,      "T18: Leaf right child is null");
        destroyTree(leaf);
    }

    // T19: Leaf node constructed with a Freq object.
    {
        Freq f('b', 3);
        TreeNode* leaf = new TreeNode(f);
        CHECK(leaf->isLeaf(),              "T19: Freq-constructed leaf isLeaf() = true");
        CHECK(leaf->data.character == 'b', "T19: Correct character from Freq");
        CHECK(leaf->data.frequency == 3,   "T19: Correct frequency from Freq");
        destroyTree(leaf);
    }

    // T20: Internal node constructor.
    {
        TreeNode* left     = new TreeNode('x', 2);
        TreeNode* right    = new TreeNode('y', 3);
        TreeNode* internal = new TreeNode(5, left, right);
        CHECK(!internal->isLeaf(),           "T20: Internal node isLeaf() = false");
        CHECK(internal->data.frequency == 5, "T20: Internal node has combined freq");
        CHECK(internal->left  == left,       "T20: Internal node left child correct");
        CHECK(internal->right == right,      "T20: Internal node right child correct");
        destroyTree(internal);
    }
}

// ============================================================
// TEST GROUP 4: Full Huffman Pipeline — "Mississippi" (PDF)
// ============================================================
void testMississippi() {
    cout << "\n=== Full Pipeline: 'Mississippi' (PDF Example) ===\n";

    HashTable ht;
    ht.countFrequencies("Mississippi");

    // T21: Frequencies match PDF table.
    CHECK(ht.getFrequency('M') == 1, "T21: M freq = 1  (PDF table)");
    CHECK(ht.getFrequency('i') == 4, "T21: i freq = 4  (PDF table)");
    CHECK(ht.getFrequency('s') == 4, "T21: s freq = 4  (PDF table)");
    CHECK(ht.getFrequency('p') == 2, "T21: p freq = 2  (PDF table)");

    // T22: Tree root has correct total weight.
    TreeNode* root = buildTree(ht);
    CHECK(root != nullptr,            "T22: Huffman root is non-null");
    CHECK(root->data.frequency == 11, "T22: Root frequency = 11 (1+4+4+2)");
    CHECK(!root->isLeaf(),            "T22: Root is an internal node");

    // T23: Huffman codes match PDF table.
    generateCodes(root, "", ht);
    CHECK(ht.getCode('s') == "0",   "T23: s Huffman = '0'   (PDF)");
    CHECK(ht.getCode('i') == "11",  "T23: i Huffman = '11'  (PDF)");
    CHECK(ht.getCode('M') == "100", "T23: M Huffman = '100' (PDF)");
    CHECK(ht.getCode('p') == "101", "T23: p Huffman = '101' (PDF)");

    // T24: Encoded "Mississippi" matches PDF bit string.
    string encoded = "";
    for (char c : string("Mississippi"))
        encoded += ht.getCode(c);
    // From PDF page 3: 100110011001110110111
    CHECK(encoded == "100110011001110110111",
          "T24: Encoded 'Mississippi' = '100110011001110110111' (PDF)");

    // T25: Decoded bit string recovers "Mississippi".
    string decoded = decodeString(encoded, root);
    CHECK(decoded == "Mississippi",
          "T25: Decode(encode('Mississippi')) = 'Mississippi'");

    destroyTree(root);
}

// ============================================================
// TEST GROUP 5: ASCII Binary (PDF option 5/7)
// ============================================================
void testASCIIBinary() {
    cout << "\n=== ASCII Binary Tests (PDF Option 7) ===\n";

    // T26: Individual characters match PDF table.
    CHECK(toASCIIBinary('M') == "01001101", "T26: M ASCII = 01001101 (PDF)");
    CHECK(toASCIIBinary('i') == "01101001", "T26: i ASCII = 01101001 (PDF)");
    CHECK(toASCIIBinary('s') == "01110011", "T26: s ASCII = 01110011 (PDF)");
    CHECK(toASCIIBinary('p') == "01110000", "T26: p ASCII = 01110000 (PDF)");

    // T27: Full "Mississippi" ASCII binary matches PDF.
    string full = "";
    for (char c : string("Mississippi"))
        full += toASCIIBinary(c);
    // From PDF page 2
    string pdfASCII =
        "0100110101101001011100110111001101101001"
        "011100110111001101101001011100000111000001101001";
    CHECK(full == pdfASCII, "T27: Full 'Mississippi' ASCII binary matches PDF");

    // T28: 8-bit output length.
    for (int i = 0; i < 256; i++) {
        if (toASCIIBinary(static_cast<char>(i)).size() != 8) {
            CHECK(false, "T28: Every char produces exactly 8 bits");
            return;
        }
    }
    CHECK(true, "T28: All 256 chars produce exactly 8-bit strings");
}

// ============================================================
// TEST GROUP 6: Edge Cases
// ============================================================
void testEdgeCases() {
    cout << "\n=== Edge Case Tests ===\n";

    // T29: Single unique character — tree is just a leaf.
    {
        HashTable ht;
        ht.countFrequencies("aaaa");
        TreeNode* root = buildTree(ht);
        CHECK(root != nullptr,            "T29: Single-char tree is non-null");
        CHECK(root->isLeaf(),             "T29: Single-char tree root is a leaf");
        CHECK(root->data.frequency == 4,  "T29: Single-char root has correct freq");
        generateCodes(root, "", ht);
        CHECK(ht.getCode('a') == "0",     "T29: Single-char code assigned '0'");
        string decoded = decodeString("000", root);
        CHECK(decoded == "aaa",           "T29: Single-char decode: '000' -> 'aaa'");
        destroyTree(root);
    }

    // T30: Two unique characters — each gets a 1-bit code.
    {
        HashTable ht;
        ht.countFrequencies("aabb");
        TreeNode* root = buildTree(ht);
        generateCodes(root, "", ht);
        string ca = ht.getCode('a');
        string cb = ht.getCode('b');
        CHECK(ca.size() == 1, "T30: Two-char code for 'a' is 1 bit");
        CHECK(cb.size() == 1, "T30: Two-char code for 'b' is 1 bit");
        CHECK(ca != cb,       "T30: Two chars have different codes");
        string encoded = "";
        for (char c : string("aabb")) encoded += ht.getCode(c);
        CHECK(decodeString(encoded, root) == "aabb",
              "T30: Two-char encode/decode roundtrip");
        destroyTree(root);
    }

    // T31: Encode/decode roundtrip with "hello world".
    {
        HashTable ht;
        string text = "hello world";
        ht.countFrequencies(text);
        TreeNode* root = buildTree(ht);
        generateCodes(root, "", ht);
        string encoded = "";
        for (char c : text) encoded += ht.getCode(c);
        CHECK(decodeString(encoded, root) == text,
              "T31: 'hello world' encode/decode roundtrip");
        destroyTree(root);
    }

    // T32: Huffman encoding is shorter than ASCII for skewed frequencies.
    {
        HashTable ht;
        string text = "aaaaabbbcc";  // a=5, b=3, c=2
        ht.countFrequencies(text);
        TreeNode* root = buildTree(ht);
        generateCodes(root, "", ht);
        string encoded = "";
        for (char c : text) encoded += ht.getCode(c);
        CHECK((int)encoded.size() < (int)(text.size() * 8),
              "T32: Huffman < ASCII bits for skewed frequencies");
        destroyTree(root);
    }

    // T33: decodeString returns empty for empty bit string.
    {
        HashTable ht;
        ht.countFrequencies("ab");
        TreeNode* root = buildTree(ht);
        generateCodes(root, "", ht);
        CHECK(decodeString("", root) == "",
              "T33: Decode empty string returns empty");
        destroyTree(root);
    }

    // T34: Rebuild after clear (simulate loading new data).
    {
        HashTable ht1;
        ht1.countFrequencies("abc");
        TreeNode* root1 = buildTree(ht1);
        generateCodes(root1, "", ht1);
        string code_a_first = ht1.getCode('a');
        destroyTree(root1);

        HashTable ht2;
        ht2.countFrequencies("Mississippi");
        TreeNode* root2 = buildTree(ht2);
        generateCodes(root2, "", ht2);
        CHECK(ht2.getFrequency('a') == 0,
              "T34: New hash table has no 'a' from 'Mississippi'");
        destroyTree(root2);
    }

    // T35: Sorted list size after building full "Mississippi" tree.
    {
        SortedLinkedList list;
        // After full tree build the list should be empty (one node removed as root).
        HashTable ht;
        ht.countFrequencies("Mississippi");
        vector<Freq> freqs = ht.getFrequencyList();
        for (Freq f : freqs) list.insertSorted(new TreeNode(f));
        // 4 unique chars → 4 nodes initially.
        CHECK(list.size() == 4, "T35: List has 4 nodes before any merge");
        while (list.size() > 1) {
            TreeNode* left  = list.removeFront();
            TreeNode* right = list.removeFront();
            int sum = left->data.frequency + right->data.frequency;
            list.insertSorted(new TreeNode(sum, left, right));
        }
        CHECK(list.size() == 1, "T35: List has 1 node after full merge");
        destroyTree(list.removeFront());
    }
}

// ============================================================
// Main
// ============================================================
int main() {
    cout << "====================================================\n";
    cout << "  Huffman Encoding Project — Unit Test Suite\n";
    cout << "  CIS22C Honors Project | Team: Benn & Oak\n";
    cout << "====================================================\n";

    testHashTable();
    testSortedLinkedList();
    testTreeNode();
    testMississippi();
    testASCIIBinary();
    testEdgeCases();

    cout << "\n====================================================\n";
    cout << "  Results: " << passed << " passed, " << failed << " failed\n";
    cout << "====================================================\n";

    return (failed > 0) ? 1 : 0;
}
