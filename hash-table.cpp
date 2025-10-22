#include <iostream>
#include <vector>
#include <string>
#include "hash-table.h"

using namespace std;

// ==================== КУКУШКА ================

int hash1(const string& key, int cap) {
    int hash = 0;
    for (char c : key) {
        hash = (hash * 59 + c) % cap;
    }
    return hash;
}

int hash2(const string& key, int cap) {
    int hash = 0;
    for (char c : key) {
        hash = (hash * 41 + c) % cap;
    }
    return hash;
}

CuckooHashTable* createCuckooTable(int capacity) {
    CuckooHashTable* table = new CuckooHashTable;
    table->capacity = capacity;
    table->size = 0;
    table->maxIterations = capacity * 2;
    
    table->table1 = new CKNode[capacity];
    table->table2 = new CKNode[capacity];
    
    for (int i = 0; i < capacity; i++) {
        table->table1[i].isEmpty = true;
        table->table1[i].isDeleted = false;
        table->table2[i].isEmpty = true;
        table->table2[i].isDeleted = false;
    }
    
    return table;
}

void destroyCuckooTable(CuckooHashTable* table) {
    if (table) {
        delete[] table->table1;
        delete[] table->table2;
        delete table;
    }
}

bool cuckooRehash(CuckooHashTable* table, int newCapacity) {
    if (!table) return false;
    vector<pair<string, int>> elements;
    for (int i = 0; i < table->capacity; i++) {
        if (!table->table1[i].isEmpty && !table->table1[i].isDeleted)
            elements.push_back({table->table1[i].key, table->table1[i].data});
        if (!table->table2[i].isEmpty && !table->table2[i].isDeleted)
            elements.push_back({table->table2[i].key, table->table2[i].data});
    }
    
    CKNode* oldTable1 = table->table1;
    CKNode* oldTable2 = table->table2;
    int oldCapacity = table->capacity;
    table->table1 = new CKNode[newCapacity];
    table->table2 = new CKNode[newCapacity];
    table->capacity = newCapacity;
    table->size = 0;
    table->maxIterations = newCapacity * 2;
    
    for (int i = 0; i < newCapacity; i++) {
        table->table1[i].isEmpty = true;
        table->table1[i].isDeleted = false;
        table->table2[i].isEmpty = true;
        table->table2[i].isDeleted = false;
    }

    bool success = true;
    for (const auto& elem : elements) {
        if (!cuckooInsert(table, elem.first, elem.second)) {
            success = false;
            break;
        }
    }
    

    delete[] oldTable1;
    delete[] oldTable2;
    
    return success;
}

bool cuckooInsert(CuckooHashTable* table, const string& key, int data) {
    if (!table || key.empty()) {
        return false;
    }
    
    int pos1 = hash1(key, table->capacity);
    int pos2 = hash2(key, table->capacity);
    
    if (!table->table1[pos1].isEmpty && !table->table1[pos1].isDeleted && table->table1[pos1].key == key) {
        table->table1[pos1].data = data;
        return true;
    }
    if (!table->table2[pos2].isEmpty && !table->table2[pos2].isDeleted && table->table2[pos2].key == key) {
        table->table2[pos2].data = data; 
        return true;
    }

    double loadFactor = (double)table->size / table->capacity;
    if (loadFactor > 0.5) {
        if (!cuckooRehash(table, table->capacity * 2)) {
            return false;
        }
    }

    string currentKey = key;
    int currentData = data;
    int iterations = 0;

    while (iterations < table->maxIterations) {
       
        int pos1 = hash1(currentKey, table->capacity);
        if (table->table1[pos1].isEmpty || table->table1[pos1].isDeleted) {
            table->table1[pos1].key = currentKey;
            table->table1[pos1].data = currentData;
            table->table1[pos1].isEmpty = false;
            table->table1[pos1].isDeleted = false;
            table->size++;
            return true;
        }
        

        swap(currentKey, table->table1[pos1].key);
        swap(currentData, table->table1[pos1].data);
        

        int pos2 = hash2(currentKey, table->capacity);
        if (table->table2[pos2].isEmpty || table->table2[pos2].isDeleted) {
            table->table2[pos2].key = currentKey;
            table->table2[pos2].data = currentData;
            table->table2[pos2].isEmpty = false;
            table->table2[pos2].isDeleted = false;
            table->size++;
            return true;
        }
        

        swap(currentKey, table->table2[pos2].key);
        swap(currentData, table->table2[pos2].data);
        
        iterations++;
    }
    

    if (iterations >= table->maxIterations) {
        if (cuckooRehash(table, table->capacity * 2)) {
            return cuckooInsert(table, key, data);
        }
    }
    
    return false;
}

int cuckooSearch(CuckooHashTable* table, const string& key) {
    if (!table || key.empty()) {
        return -1; 
    }
    int pos1 = hash1(key, table->capacity);
    int pos2 = hash2(key, table->capacity);
    
    if (!table->table1[pos1].isEmpty && !table->table1[pos1].isDeleted && table->table1[pos1].key == key) {
        return table->table1[pos1].data;
    }
    if (!table->table2[pos2].isEmpty && !table->table2[pos2].isDeleted && table->table2[pos2].key == key) {
        return table->table2[pos2].data; 
    }
    return -1; 
}

bool cuckooDelete(CuckooHashTable* table, const string& key) {
    if (!table || key.empty()) {
        return false;
    }
    int pos1 = hash1(key, table->capacity);
    int pos2 = hash2(key, table->capacity);
    
    if (!table->table1[pos1].isEmpty && !table->table1[pos1].isDeleted && table->table1[pos1].key == key) {
        table->table1[pos1].isDeleted = true;
        table->size--;
        return true;
    }
    if (!table->table2[pos2].isEmpty && !table->table2[pos2].isDeleted && table->table2[pos2].key == key) {
        table->table2[pos2].isDeleted = true;
        table->size--;
        return true;
    }
    return false;
}

void printCuckooTable(CuckooHashTable* table) {
    if (!table) {
        return;
    }
    cout << "=== Кукушкина таблица ===" << endl;
    cout << "Размер: " << table->size << "/" << table->capacity << " (нагрузка: " 
         << (double)table->size / table->capacity * 100 << "%)" << endl;
    
    cout << "Таблица 1: ";
    for (int i = 0; i < table->capacity; i++) {
        if (!table->table1[i].isEmpty && !table->table1[i].isDeleted) {
            cout << "[" << i << "]:'" << table->table1[i].key << " -> " << table->table1[i].data << "' ";
        }
    }
    cout << endl;
    cout << "Таблица 2: ";
    for (int i = 0; i < table->capacity; i++) {
        if (!table->table2[i].isEmpty && !table->table2[i].isDeleted) {
            cout << "[" << i << "]:'" << table->table2[i].key << " -> " << table->table2[i].data << "' ";
        }
    }
    cout << endl;
}

// ==================== ДВОЙНОЕ ХЕШИРОВАНИЕ ====================

int doubleHash1(const string& key, int cap) {
    int hash = 0;
    for (char c : key) {
        hash = (hash * 59 + c) % cap;
    }
    return hash;
}

int doubleHash2(const string& key, int cap) {
    int hash = 0;
    for (char c : key) {
        hash = (hash * 41 + c) % cap;
    }
    return (hash * 2 + 1) % cap; 
}

DoubleHashTable* createDoubleHashTable(int capacity) {
    DoubleHashTable* table = new DoubleHashTable;
    table->capacity = capacity;
    table->size = 0;
    
    table->table = new DHNode[capacity];
    
    for (int i = 0; i < capacity; i++) {
        table->table[i].isEmpty = true;
        table->table[i].isDeleted = false;
    }
    
    return table;
}

void destroyDoubleHashTable(DoubleHashTable* table) {
    if (table) {
        delete[] table->table;
        delete table;
    }
}

bool doubleHashRehash(DoubleHashTable* table, int newCapacity) {
    if (!table) return false;
    

    vector<pair<string, int>> elements;
    for (int i = 0; i < table->capacity; i++) {
        if (!table->table[i].isEmpty && !table->table[i].isDeleted)
            elements.push_back({table->table[i].key, table->table[i].data});
    }
    

    DHNode* oldTable = table->table;
    int oldCapacity = table->capacity;
    

    table->table = new DHNode[newCapacity];
    table->capacity = newCapacity;
    table->size = 0;
    

    for (int i = 0; i < newCapacity; i++) {
        table->table[i].isEmpty = true;
        table->table[i].isDeleted = false;
    }
    
  
    bool success = true;
    for (const auto& elem : elements) {
        if (!doubleHashInsert(table, elem.first, elem.second)) {
            success = false;
            break;
        }
    }

    delete[] oldTable;
    
    return success;
}

bool doubleHashInsert(DoubleHashTable* table, const string& key, int data) {
    if (!table || key.empty()) {
        return false;
    }
    
    double loadFactor = (double)table->size / table->capacity;
    if (loadFactor > 0.7) {
        if (!doubleHashRehash(table, table->capacity * 2)) {
            return false;
        }
    }
    
    int h1 = doubleHash1(key, table->capacity);
    int h2 = doubleHash2(key, table->capacity);
    int index = h1;
    
    for (int i = 0; i < table->capacity; i++) {
        if (table->table[index].isEmpty || table->table[index].isDeleted) {
            table->table[index].key = key;
            table->table[index].data = data;
            table->table[index].isEmpty = false;
            table->table[index].isDeleted = false;
            table->size++;
            return true;
        }      
        if (!table->table[index].isEmpty && !table->table[index].isDeleted && table->table[index].key == key) {
            table->table[index].data = data; 
            return true;
        }

        index = (h1 + i * h2) % table->capacity;
    }

    if (doubleHashRehash(table, table->capacity * 2)) {
        return doubleHashInsert(table, key, data);
    }
    
    return false;
}

int doubleHashSearch(DoubleHashTable* table, const string& key) {
    if (!table || key.empty()) {
        return -1; 
    }
    int h1 = doubleHash1(key, table->capacity);
    int h2 = doubleHash2(key, table->capacity);
    int index = h1;
    for (int i = 0; i < table->capacity; i++) {
        if (table->table[index].isEmpty && !table->table[index].isDeleted) {
            break;
        }      
        if (!table->table[index].isEmpty && !table->table[index].isDeleted && table->table[index].key == key) {
            return table->table[index].data; 
        }
        index = (h1 + i * h2) % table->capacity;
    }
    return -1; 
}

bool doubleHashDelete(DoubleHashTable* table, const string& key) {
    if (!table || key.empty()) {
        return false;
    }
    int h1 = doubleHash1(key, table->capacity);
    int h2 = doubleHash2(key, table->capacity);
    int index = h1;

    for (int i = 0; i < table->capacity; i++) {
        if (table->table[index].isEmpty && !table->table[index].isDeleted) {
            break;
        }
        
        if (!table->table[index].isEmpty && !table->table[index].isDeleted && table->table[index].key == key) {
            table->table[index].isDeleted = true;
            table->size--;
            return true;
        }

        index = (h1 + i * h2) % table->capacity;
    }
    return false;
}

void printDoubleHashTable(DoubleHashTable* table) {
    if (!table) {
        return;
    }
    cout << "=== Таблица двойного хеширования ===" << endl;
    cout << "Размер: " << table->size << "/" << table->capacity << " (нагрузка: " 
         << (double)table->size / table->capacity * 100 << "%)" << endl;
    
    for (int i = 0; i < table->capacity; i++) {
        if (!table->table[i].isEmpty && !table->table[i].isDeleted) {
            cout << "[" << i << "]:'" << table->table[i].key << " -> " << table->table[i].data << "' ";
        }
    }
    cout << endl;
}

void getDoubleHashTableElements(DoubleHashTable* table, vector<string>& elements) {
    if (!table) return;
    
    for (int i = 0; i < table->capacity; i++) {
        if (!table->table[i].isEmpty && !table->table[i].isDeleted) {
            elements.push_back(table->table[i].key);
        }
    }
}
