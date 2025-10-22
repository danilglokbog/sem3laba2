#ifndef EMPLOYEE_MANAGER_H
#define EMPLOYEE_MANAGER_H

#include <string>
#include "hash-table.h"

struct EMT {
    CuckooHashTable* mgrToEmps;
};

EMT* createEMT(int cap);
void destroyEMT(EMT* table);
bool addRel(EMT* table, const std::string& emp, const std::string& mgr);
int countSubs(EMT* table, const std::string& mgr);
void printSubs(EMT* table);
void empTask();

#endif
