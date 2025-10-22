#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <string>
struct RBTree;

struct StackNode {
    std::string data;
    StackNode* next;
};

enum Color { RED, BLACK };

struct RBTreeNode {
    int data;
    Color color;
    RBTreeNode* left;
    RBTreeNode* right;
    RBTreeNode* parent;
};

#endif
