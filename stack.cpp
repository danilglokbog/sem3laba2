#include <iostream>
#include "structures.h"
#include "stack.h"

using namespace std;

Stack* createStack() {
    Stack* stack = new Stack;
    stack->top = nullptr;
    return stack;
}

void destroyStack(Stack* stack) {
    while (stack->top != nullptr) {
        StackNode* temp = stack->top;
        stack->top = stack->top->next;
        delete temp;
    }
    delete stack;
}

void pushStack(Stack* stack, const string& Val) {
    StackNode* newNode = new StackNode;
    newNode->data = Val;
    newNode->next = stack->top;
    stack->top = newNode;
}

void popStack(Stack* stack) {
    if (stack->top == nullptr) {
        throw runtime_error("error");
    }
    StackNode* futDel = stack->top;
    string value = futDel->data;
    stack->top = stack->top->next;
    delete futDel;
}

void printStack(const Stack* stack) {
    if (stack->top == nullptr) {
        cout << "error" << endl;
        return;
    }
    StackNode* curr = stack->top;
    cout << "стек: ";
    while (curr != nullptr) {
        cout << curr->data;
        if (curr->next != nullptr) {
            cout << " -> ";
        }
        curr = curr->next;
    }
    cout << endl;
}
