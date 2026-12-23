#ifndef BST_H
#define BST_H
#include "citizen.h"

struct BSTNode {
    Citizen data;
    BSTNode* left;
    BSTNode* right;
    BSTNode(Citizen c) {
        data = c;
        left = nullptr;
        right = nullptr;
    }
};

class BST {
    BSTNode* root;

    BSTNode* insertRec(BSTNode* node, Citizen c) {
        if (node == nullptr) return new BSTNode(c);
        if (c.cnic < node->data.cnic)
            node->left = insertRec(node->left, c);
        else
            node->right = insertRec(node->right, c);
        return node;
    }

    bool searchRec(BSTNode* node, string cnic) {
        if (node == nullptr) return false;
        if (node->data.cnic == cnic) return true;
        if (cnic < node->data.cnic)
            return searchRec(node->left, cnic);
        else
            return searchRec(node->right, cnic);
    }

public:
    BST() { root = nullptr; }
    void insert(Citizen c) { root = insertRec(root, c); }
    bool search(string cnic) { return searchRec(root, cnic); }
};
#endif
