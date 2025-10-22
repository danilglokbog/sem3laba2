#ifndef STACK_H
#define STACK_H

#include <string>
#include "structures.h"

struct Stack {
    StackNode* top;
};

Stack* createStack();
void destroyStack(Stack* stack);
void pushStack(Stack* stack, const std::string& Val);
void popStack(Stack* stack);
void printStack(const Stack* stack);

#endif

