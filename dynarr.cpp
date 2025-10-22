#include <iostream>
#include "dynarr.h"

using namespace std;

DynArr* createArr(int initialcap) {
    DynArr* arr = new DynArr;
    arr->data = new string[initialcap];
    arr->cap = initialcap;
    arr->len = 0;
    return arr;
}

void destroyArr(DynArr* arr) {
    delete[] arr->data;
    delete arr;
}

void addToEnd(DynArr* arr, const string& val) {
    if (arr->len >= arr->cap) {
        int newcap = arr->cap * 2;
        string* newData = new string[newcap];
        for (int i = 0; i < arr->len; i++) {
            newData[i] = arr->data[i];
        }
        delete[] arr->data;
        arr->data = newData;
        arr->cap = newcap;
    }
    arr->data[arr->len] = val;
    arr->len++;
}



