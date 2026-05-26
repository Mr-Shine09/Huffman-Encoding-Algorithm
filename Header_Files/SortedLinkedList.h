#ifndef SORTEDLINKEDLIST_H
#define SORTEDLINKEDLIST_H

#include "ListNode.h"

// ==========================================================
// File: SortedLinkedList.h
// Written by: Benn
// Purpose:
//    Declares the SortedLinkedList class.
// ==========================================================

// Class Purpose:
//    SortedLinkedList keeps track of binary tree roots.
//    The list is sorted from smallest frequency to largest frequency.
class SortedLinkedList {
private:
    ListNode* head;  // Points to the first node in the linked list.
    int count;       // Stores how many nodes are currently in the list.

    // Description:
    //    Deletes a tree from memory.
    void destroyTree(TreeNode* root);

public:
    // Description:
    //    Default constructor declaration.
    SortedLinkedList();

    // Description:
    //    Destructor declaration.
    ~SortedLinkedList();

    // Description:
    //    Removes all nodes from the linked list.
    void clear();

    // Description:
    //    Checks whether the linked list is empty.
    bool isEmpty() const;

    // Description:
    //    Returns the number of nodes in the list.
    int size() const;

    // Description:
    //    Inserts a tree root in sorted order by frequency.
    void insertSorted(TreeNode* treeRoot);

    // Description:
    //    Removes and returns the first TreeNode* from the list.
    //    The caller owns the returned pointer.
    //    Returns nullptr if the list is empty.
    TreeNode* removeFront();

    // Description:
    //    Prints the sorted linked list.
    void printList() const;
};

#endif