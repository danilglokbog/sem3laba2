#ifndef DYNARR_H
#define DYNARR_H

#include <string>

struct DynArr {
    std::string* data;
    int cap;
    int len;
};

DynArr* createArr(int initialcap = 10);
void destroyArr(DynArr* arr);
void addToEnd(DynArr* arr, const std::string& val);
void addAtIndex(DynArr* arr, int index, const std::string& val);
std::string getElement(const DynArr* arr, int index);
void removeAtIndex(DynArr* arr, int index);
void printArr(const DynArr* arr);

#endif
