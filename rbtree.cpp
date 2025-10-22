#include <iostream>
#include "structures.h"
#include "rbtree.h"

using namespace std;

RBTree* createRBTree() {
    RBTree* tree = new RBTree;
    tree->nil = new RBTreeNode;
    tree->nil->color = BLACK;
    tree->nil->left = tree->nil;
    tree->nil->right = tree->nil;
    tree->nil->parent = tree->nil;
    tree->root = tree->nil;
    return tree;
}

void destroyRBTreeHelper(RBTree* tree, RBTreeNode* node) {
    if (node != tree->nil) {
        destroyRBTreeHelper(tree, node->left);
        destroyRBTreeHelper(tree, node->right);
        delete node;
    }
}

void destroyRBTree(RBTree* tree) {
    destroyRBTreeHelper(tree, tree->root);
    delete tree->nil;
    delete tree;
}

void leftRotate(RBTree* tree, RBTreeNode* x) {
    RBTreeNode* y = x->right;
    x->right = y->left;
    if (y->left != tree->nil) {
        y->left->parent = x;
    }
    y->parent = x->parent;
    if (x->parent == tree->nil) {
        tree->root = y;
    } else if (x == x->parent->left) {
        x->parent->left = y;
    } else {
        x->parent->right = y;
    }
    y->left = x;
    x->parent = y;
}

void rightRotate(RBTree* tree, RBTreeNode* y) {
    RBTreeNode* x = y->left;
    y->left = x->right;
    if (x->right != tree->nil) {
        x->right->parent = y;
    }
    x->parent = y->parent;
    if (y->parent == tree->nil) {
        tree->root = x;
    } else if (y == y->parent->left) {
        y->parent->left = x;
    } else {
        y->parent->right = x;
    }
    x->right = y;
    y->parent = x;
}

void insertFixup(RBTree* tree, RBTreeNode* z) {
    while (z->parent->color == RED) {
        if (z->parent == z->parent->parent->left) {
            RBTreeNode* y = z->parent->parent->right;
            if (y->color == RED) {
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            } else {
                if (z == z->parent->right) {
                    z = z->parent;
                    leftRotate(tree, z);
                }
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                rightRotate(tree, z->parent->parent);
            }
        } else {
            RBTreeNode* y = z->parent->parent->left;
            if (y->color == RED) {
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            } else {
                if (z == z->parent->left) {
                    z = z->parent;
                    rightRotate(tree, z);
                }
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                leftRotate(tree, z->parent->parent);
            }
        }
    }
    tree->root->color = BLACK;
}

void insertRBTree(RBTree* tree, int val) {
    RBTreeNode* z = new RBTreeNode;
    z->data = val;
    z->color = RED;
    z->left = tree->nil;
    z->right = tree->nil;
    z->parent = tree->nil;
    
    RBTreeNode* y = tree->nil;
    RBTreeNode* x = tree->root;
    
    while (x != tree->nil) {
        y = x;
        if (z->data < x->data) {
            x = x->left;
        } else {
            x = x->right;
        }
    }
    
    z->parent = y;
    
    if (y == tree->nil) {
        tree->root = z;
    } else if (z->data < y->data) {
        y->left = z;
    } else {
        y->right = z;
    }
    
    insertFixup(tree, z);
}

void deleteFixup(RBTree* tree, RBTreeNode* x) {
    while (x != tree->root && x->color == BLACK) {
        if (x == x->parent->left) {
            RBTreeNode* w = x->parent->right;
            if (w->color == RED) {
                w->color = BLACK;
                x->parent->color = RED;
                leftRotate(tree, x->parent);
                w = x->parent->right;
            }
            if (w->left->color == BLACK && w->right->color == BLACK) {
                w->color = RED;
                x = x->parent;
            } else {
                if (w->right->color == BLACK) {
                    w->left->color = BLACK;
                    w->color = RED;
                    rightRotate(tree, w);
                    w = x->parent->right;
                }
                w->color = x->parent->color;
                x->parent->color = BLACK;
                w->right->color = BLACK;
                leftRotate(tree, x->parent);
                x = tree->root;
            }
        } else {
            RBTreeNode* w = x->parent->left;
            if (w->color == RED) {
                w->color = BLACK;
                x->parent->color = RED;
                rightRotate(tree, x->parent);
                w = x->parent->left;
            }
            if (w->right->color == BLACK && w->left->color == BLACK) {
                w->color = RED;
                x = x->parent;
            } else {
                if (w->left->color == BLACK) {
                    w->right->color = BLACK;
                    w->color = RED;
                    leftRotate(tree, w);
                    w = x->parent->left;
                }
                w->color = x->parent->color;
                x->parent->color = BLACK;
                w->left->color = BLACK;
                rightRotate(tree, x->parent);
                x = tree->root;
            }
        }
    }
    x->color = BLACK;
}

void deleteRBTree(RBTree* tree, int val) {
    RBTreeNode* z = findRBTree(tree, val);
    if (z == tree->nil) {
        throw runtime_error("error");
    }
    
    RBTreeNode* y = z;
    RBTreeNode* x;
    Color y_original_color = y->color;
    
    if (z->left == tree->nil) {
        x = z->right;
        if (z->parent == tree->nil) {
            tree->root = x;
        } else if (z == z->parent->left) {
            z->parent->left = x;
        } else {
            z->parent->right = x;
        }
        x->parent = z->parent;
        delete z;
    } else if (z->right == tree->nil) {
        x = z->left;
        if (z->parent == tree->nil) {
            tree->root = x;
        } else if (z == z->parent->left) {
            z->parent->left = x;
        } else {
            z->parent->right = x;
        }
        x->parent = z->parent;
        delete z;
    } else {
        y = z->left;
        while (y->right != tree->nil) {
            y = y->right;
        }
        y_original_color = y->color;
        x = y->left;
        
        if (y->parent == z) {
            x->parent = y;
        } else {
            if (y->parent == tree->nil) {
                tree->root = x;
            } else if (y == y->parent->left) {
                y->parent->left = x;
            } else {
                y->parent->right = x;
            }
            x->parent = y->parent;
            
            y->left = z->left;
            y->left->parent = y;
        }
        
        if (z->parent == tree->nil) {
            tree->root = y;
        } else if (z == z->parent->left) {
            z->parent->left = y;
        } else {
            z->parent->right = y;
        }
        y->parent = z->parent;
        
        y->right = z->right;
        y->right->parent = y;
        y->color = z->color;
        
        delete z;
    }
    
    if (y_original_color == BLACK) {
        deleteFixup(tree, x);
    }
}

RBTreeNode* findRBTree(RBTree* tree, int val) {
    RBTreeNode* current = tree->root;
    while (current != tree->nil && current->data != val) {
        if (val < current->data) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return current;
}

void printHelp(RBTree* tree, RBTreeNode* node, string prefix = "", bool isLeft = true) {
    if (node != tree->nil) {
        cout << prefix;
        cout << (isLeft ? "├── " : "└── ");
        
        string color_str = (node->color == RED) ? "R" : "B";
        cout << node->data << "(" << color_str << ")" << endl;  
        
        string newPrefix = prefix + (isLeft ? "│   " : "    ");

        if (node->left != tree->nil || node->right != tree->nil) {
            if (node->right != tree->nil) {
                printHelp(tree, node->right, newPrefix, false);  
            }
            if (node->left != tree->nil) {
                printHelp(tree, node->left, newPrefix, true);
            }
        }
    }
}
void printRBTree(RBTree* tree) {
    if (tree->root == tree->nil) {
        cout << "error" << endl;
        return;
    }
    printHelp(tree, tree->root);
}
