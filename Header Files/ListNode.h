#ifndef LISTNODE_H
#define LISTNODE_H

#include "TreeNode.h"

// ==========================================================
// File: ListNode.h
// Written by: Benn
// Purpose:
//    Declares one node in the sorted linked list.
// ==========================================================

// Class Purpose:
//    ListNode stores a pointer to one binary tree root.
//    Today, that tree root is a single TreeNode leaf.
class ListNode {
public:
    TreeNode* treeRoot;  // Points to the root of a binary tree.
    ListNode* next;      // Points to the next node in the linked list.

    // Description:
    //    Constructor declaration for creating a ListNode.
    ListNode(TreeNode* root);
};

#endif