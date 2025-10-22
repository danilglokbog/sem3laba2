#include <iostream>
#include <cstdint>
#include "dfs.h"
#include "stack.h"
#include "rbtree.h"
#include "structures.h"

using namespace std;

void dfsTravel(RBTree* tree) {
    if (tree->root == tree->nil) {
        cout << "Дерево пустое" << endl;
        return;
    }
    Stack* stack = createStack();
    pushStack(stack, to_string(tree->root->data) + (tree->root->color == RED ? "(R)" : "(B)"));
    Stack* nodeStack = createStack();
    pushStack(nodeStack, to_string(reinterpret_cast<uintptr_t>(tree->root)));

    cout << "Обход дерева в глубину (DFS): ";

    while (stack->top != nullptr) {
        string nodeInfo = stack->top->data;
        popStack(stack);
        
        string nodePtrStr = nodeStack->top->data;
        popStack(nodeStack);
        
        RBTreeNode* currentNode = reinterpret_cast<RBTreeNode*>(stoull(nodePtrStr));
        cout << currentNode->data << (currentNode->color == RED ? "(R) " : "(B) ");

        if (currentNode->right != tree->nil) {
            pushStack(stack, to_string(currentNode->right->data) + (currentNode->right->color == RED ? "(R)" : "(B)"));
            pushStack(nodeStack, to_string(reinterpret_cast<uintptr_t>(currentNode->right)));
        }
        if (currentNode->left != tree->nil) {
            pushStack(stack, to_string(currentNode->left->data) + (currentNode->left->color == RED ? "(R)" : "(B)"));
            pushStack(nodeStack, to_string(reinterpret_cast<uintptr_t>(currentNode->left)));
        }
    }
    cout << endl;

    destroyStack(stack);
    destroyStack(nodeStack);
}

