#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <string>
#include <vector>

struct DHNode {
    std::string key;
    int data;
    bool isDeleted;
    bool isEmpty;
};

struct DoubleHashTable {
    DHNode* table;
    int capacity;
    int size;
};

struct CKNode {
    std::string key;
    int data;
    bool isDeleted;
    bool isEmpty;
};

struct CuckooHashTable {
    CKNode* table1;
    CKNode* table2;
    int capacity;
    int size;
    int maxIterations;
};

CuckooHashTable* createCuckooTable(int capacity);
void destroyCuckooTable(CuckooHashTable* table);
bool cuckooInsert(CuckooHashTable* table, const std::string& key, int data);
int cuckooSearch(CuckooHashTable* table, const std::string& key);
bool cuckooDelete(CuckooHashTable* table, const std::string& key);
void printCuckooTable(CuckooHashTable* table);
bool cuckooRehash(CuckooHashTable* table, int newCapacity);

DoubleHashTable* createDoubleHashTable(int capacity);
void destroyDoubleHashTable(DoubleHashTable* table);
bool doubleHashInsert(DoubleHashTable* table, const std::string& key, int data);
int doubleHashSearch(DoubleHashTable* table, const std::string& key); 
bool doubleHashDelete(DoubleHashTable* table, const std::string& key);
void printDoubleHashTable(DoubleHashTable* table);
void getDoubleHashTableElements(DoubleHashTable* table, std::vector<std::string>& elements);
bool doubleHashRehash(DoubleHashTable* table, int newCapacity);

#endif
