#ifndef TREENODE_H
#define TREENODE_H

#include "Freq.h"

// ==========================================================
// File: TreeNode.h
// Written by: Benn
// Purpose:
//    Declares the TreeNode class used for Huffman binary trees.
// ==========================================================

// Class Purpose:
//    TreeNode represents one node in a binary tree.
//    Today, each TreeNode is only a single leaf node.
//    Later, internal nodes will be used when we merge trees.
class TreeNode {
public:
    Freq data;        // Stores the character/frequency pair.
    TreeNode* left;   // Points to the left child node.
    TreeNode* right;  // Points to the right child node.

    // Description:
    //    Constructor declaration for creating a leaf from a character
    //    and frequency.
    TreeNode(char c, int freq);

    // Description:
    //    Constructor declaration for creating a leaf from a Freq object.
    TreeNode(Freq f);

    // Description:
    //    Constructor declaration for creating an internal node later.
    //    Not used yet today.
    TreeNode(int freq, TreeNode* leftChild, TreeNode* rightChild);

    // Description:
    //    Checks whether this node is a leaf.
    bool isLeaf() const;
};

#endif