#ifndef COMMUNITY_FOOD_BANK_BST_H
#define COMMUNITY_FOOD_BANK_BST_H
#include <iostream>
using namespace std;

struct BSTNode { // Node structure for Binary Search Tree
    int data;
    BSTNode* left;
    BSTNode* right;
};

int countNodes(BSTNode* p) {
    // Counts every node in the branch tree
    if (p==nullptr) return 0;
    return 1 + countNodes(p->left) + countNodes(p->right); // returns 1 + total nodes on left + total nodes on right
}

BSTNode* insert(BSTNode* p, int value, bool& ok) { 
    if (p == nullptr) {                        // Found the empty spot
        BSTNode* n = new BSTNode;                 // Create the new node
        n->data = value;                    // Store the value
        n->left = nullptr;                     // No left child yet
        n->right = nullptr;                    // No right child yet
        ok = true;                          // Report success
        return n;                           // Give it to the parent
    }
    else if (value < p->data) p->left = insert(p->left, value, ok);        // Smaller: go left
    else if (value > p->data) p->right = insert(p->right, value, ok); // Bigger: go right
    else ok = false;                        // Equal: duplicate
    return p;                               // Return this node unchanged
}

void findMin(BSTNode* p, BSTNode*& out) {          // Find the smallest node in a subtree
    while (p->left != nullptr) p = p->left;     // Keep going left until no more left child
    out = p;                                 // The last node reached is the smallest
}

void deleteNode(BSTNode*& p, int value, bool& ok) {   // p is a reference, so the parent link is fixed automatically
    if (p == nullptr) {                         // Reached an empty spot: value does not exist
        ok = false;                          // Report "not found"
        return;
    }
    if (value < p->data) deleteNode(p->left, value, ok);        // Smaller: search the left side
    else if (value > p->data) deleteNode(p->right, value, ok);  // Bigger: search the right side
    else {                                   // Found the node to delete
        ok = true;                           // Report success
        BSTNode* temp = p;                      // Remember the node so we can free it
        if (p->left == nullptr) {               // Case 1 and 2: no left child (leaf or only right child)
            p = p->right;                    // Parent now points to the right child (or nullptr)
            delete temp;                     // Free the old node
        }
        else if (p->right == nullptr) {         // Case 2: only a left child
            p = p->left;                     // Parent now points to the left child
            delete temp;                     // Free the old node
        }
        else {                               // Case 3: two children
            BSTNode* s = nullptr;                  // Will hold the inorder successor
            findMin(p->right, s);            // Smallest value in the right subtree
            p->data = s->data;               // Copy that value into this node
            bool dummy = false;              // Result of the second delete is not needed
            deleteNode(p->right, s->data, dummy);   // Remove the successor from the right subtree
        }
    }
}

//Created by Moamen Mohamed//
bool searchBST(BSTNode* p, int value) {      // true if value exists in the tree
    while (p != nullptr) {
        if (value < p->data) p = p->left;
        else if (value > p->data) p = p->right;
        else return true;
    }
    return false;
}

//Created by Ahmed Atef//
void preorder(BSTNode* p){ //Root, Left, Right
    if(p!=nullptr){
        cout<<p->data<<" "; // Visit the root node
        preorder(p->left); // Traverse the left subtree
        preorder(p->right); // Traverse the right subtree
    }};

//Created by Ahmed Atef//
void inorder(BSTNode* p){ //Left, Root, Right
    if(p!=nullptr){
        inorder(p->left); // Traverse the left subtree
        cout<<p->data<<" "; // Visit the root node
        inorder(p->right); // Traverse the right subtree
    }};
#endif //COMMUNITY_FOOD_BANK_BST_H