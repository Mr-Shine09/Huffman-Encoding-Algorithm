#include "../Header_Files/TreeNode.h"

// Description:
//    Constructor that creates a leaf node using a character
//    and frequency count.
// Parameters:
//    c - The character stored in the node.
//    freq - The character's frequency count.
// Returns:
//    None.
TreeNode::TreeNode(char c, int freq) {
    data = Freq(c, freq);
    left = nullptr;
    right = nullptr;
}

// Description:
//    Constructor that creates a leaf node using a Freq object.
// Parameters:
//    f - The Freq object containing character and frequency.
// Returns:
//    None.
TreeNode::TreeNode(Freq f) {
    data = f;
    left = nullptr;
    right = nullptr;
}

// Description:
//    Constructor that creates an internal tree node.
//    This will be used later when merging two smaller trees.
// Parameters:
//    freq - The combined frequency of the two child trees.
//    leftChild - Pointer to the left child tree.
//    rightChild - Pointer to the right child tree.
// Returns:
//    None.
TreeNode::TreeNode(int freq, TreeNode* leftChild, TreeNode* rightChild) {
    data = Freq('\0', freq);
    left = leftChild;
    right = rightChild;
}

// Description: isLeaf
//    Checks if this TreeNode is a leaf.
//    A leaf has no left or right child.
// Parameters:
//    None.
// Returns:
//    true if the node is a leaf, false otherwise.
bool TreeNode::isLeaf() const {
    return left == nullptr && right == nullptr;
}

