#ifndef RBTREE_H
#define RBTREE_H

#include <string>
#include "structures.h"
struct RBTree {
    RBTreeNode* root;
    RBTreeNode* nil;
};

RBTree* createRBTree();
void destroyRBTree(RBTree* tree);
void insertRBTree(RBTree* tree, int val);
void deleteRBTree(RBTree* tree, int val);
RBTreeNode* findRBTree(RBTree* tree, int val);
void printRBTree(RBTree* tree);

#endif

