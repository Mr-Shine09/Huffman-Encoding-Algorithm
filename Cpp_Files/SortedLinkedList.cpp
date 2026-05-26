#include "../Header_Files/SortedLinkedList.h"
#include <iostream>

using namespace std;

// Description:
//    Default constructor.
//    Creates an empty sorted linked list.
// Parameters:
//    None.
// Returns:
//    None.
SortedLinkedList::SortedLinkedList() {
    head = nullptr;
    count = 0;
}

// Description:
//    Destructor.
//    Frees all list nodes and tree nodes from memory.
// Parameters:
//    None.
// Returns:
//    None.
SortedLinkedList::~SortedLinkedList() {
    clear();
}

// Description:
//    Deletes a tree from memory.
//    Today, each tree is only one leaf, but this is written
//    recursively so it will also work after tree merging later.
// Parameters:
//    root - Pointer to the root of the tree being deleted.
// Returns:
//    None.
void SortedLinkedList::destroyTree(TreeNode* root) {
    if (root == nullptr) {
        return;
    }

    destroyTree(root->left);
    destroyTree(root->right);

    delete root;
}

// Description:
//    Removes all nodes from the linked list and frees memory.
// Parameters:
//    None.
// Returns:
//    None.
void SortedLinkedList::clear() {
    // Walk through the list and delete each ListNode.
    while (head != nullptr) {
        ListNode* temp = head;
        head = head->next;

        // Delete the binary tree stored by this ListNode.
        destroyTree(temp->treeRoot);

        // Delete the ListNode itself.
        delete temp;
    }

    count = 0;
}

// Description:
//    Checks whether the linked list is empty.
// Parameters:
//    None.
// Returns:
//    true if empty, false otherwise.
bool SortedLinkedList::isEmpty() const {
    return head == nullptr;
}

// Description:
//    Gets the number of nodes in the linked list.
// Parameters:
//    None.
// Returns:
//    The list size.
int SortedLinkedList::size() const {
    return count;
}

// Description:
//    Inserts a TreeNode root into the linked list in ascending
//    order by frequency.
// Parameters:
//    treeRoot - Pointer to the root of a binary tree.
// Returns:
//    None.
void SortedLinkedList::insertSorted(TreeNode* treeRoot) {
    // Step 1: Create a new ListNode to store the tree root.
    ListNode* newNode = new ListNode(treeRoot);

    // Step 2: Insert at the front if the list is empty or if the
    // new node has the smallest frequency.
    if (head == nullptr ||
        treeRoot->data.frequency < head->treeRoot->data.frequency) {
        newNode->next = head;
        head = newNode;
    }
    // Step 3: Otherwise, find the correct sorted position.
    else {
        ListNode* current = head;

        // Move forward while the next frequency is less than or equal
        // to the new node's frequency.
        while (current->next != nullptr &&
               current->next->treeRoot->data.frequency <= treeRoot->data.frequency) {
            current = current->next;
        }

        // Insert the new node after current.
        newNode->next = current->next;
        current->next = newNode;
    }

    // Step 4: Update the node count.
    count++;
}

// Description:
    //    Removes and returns the first TreeNode* from the list.
    //    Front TreeNode is a root.
    //    The caller owns the returned pointer.
    //    Returns nullptr if the list is empty.
TreeNode* SortedLinkedList::removeFront(){
    if (head == nullptr){ 
        return nullptr;
    }
    ListNode* pCur = head;
    TreeNode* root = pCur->treeRoot; 
    head = pCur->next;
    delete pCur;

    //reduce count
    count--;
    return root;
}
// Description:
//    Prints the sorted linked list of binary tree roots.
// Parameters:
//    None.
// Returns:
//    None.
void SortedLinkedList::printList() const {
    cout << "\nSorted Linked List of Single-Node Binary Trees\n";
    cout << "---------------------------------------------\n";
    cout << "head";

    ListNode* current = head;

    // Visit each list node and print its tree root data.
    while (current != nullptr) {
        char c = current->treeRoot->data.character;
        int f = current->treeRoot->data.frequency;

        cout << " ---> (";

        // Print special characters clearly.
        if (c == ' ') {
            cout << "space";
        } else if (c == '\n') {
            cout << "newline";
        } else if (c == '\t') {
            cout << "tab";
        } else {
            cout << c;
        }

        cout << ", " << f << ")";

        current = current->next;
    }

    cout << " ---> nullptr\n";
}