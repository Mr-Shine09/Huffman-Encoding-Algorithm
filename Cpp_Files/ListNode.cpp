#include "../Header_Files/ListNode.h"

// Description:
//    Constructor that creates a ListNode holding a tree root pointer.
// Parameters:
//    root - Pointer to the root of a binary tree.
// Returns:
//    None.
ListNode::ListNode(TreeNode* root) {
    treeRoot = root;
    next = nullptr;
}