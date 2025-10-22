#include <iostream>
#include <vector>
#include "set.h"
#include "hash-table.h"

using namespace std;

struct Set {
    DoubleHashTable* hashTable;
};

Set* createSet(int initialcap) {
    Set* set = new Set;
    set->hashTable = createDoubleHashTable(initialcap);
    return set;
}

void destroySet(Set* set) {
    if (set) {
        destroyDoubleHashTable(set->hashTable);
        delete set;
    }
}

bool setadd(Set* set, const string& elem) {
    if (!set || elem.empty()) return false;
    bool result = doubleHashInsert(set->hashTable, elem, 1);
    return result;
}

bool setdel(Set* set, const string& elem) {
    if (!set || elem.empty()) return false;
    return doubleHashDelete(set->hashTable, elem);
}

int set_at(Set* set, const string& elem) {
    if (!set || elem.empty()) return -1;
    return doubleHashSearch(set->hashTable, elem); 
}

void printSet(const Set* set) {
    if (!set) {
        cout << "Ошибка" << endl;
        return;
    }
    
    cout << "{";
    bool firstElement = true;
    
    DoubleHashTable* hash = set->hashTable;
    
    for (int i = 0; i < hash->capacity; i++) {
        if (!hash->table[i].isEmpty && !hash->table[i].isDeleted) {
            if (!firstElement) {
                cout << ", ";
            }
            cout << hash->table[i].key;
            firstElement = false;
        }
    }
    
    cout << "}" << endl;
}

void getSetElements(Set* set, vector<string>& elements) {
    if (!set) return;
    getDoubleHashTableElements(set->hashTable, elements);
}
