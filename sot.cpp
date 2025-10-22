#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include "hash-table.h"

using namespace std;

struct EMT {
    CuckooHashTable* mgrToEmps;
};

EMT* createEMT(int capacity) {
    EMT* table = new EMT;
    table->mgrToEmps = createCuckooTable(capacity * 2);
    return table;
}

void destroyEMT(EMT* table) {
    if (table) {
        destroyCuckooTable(table->mgrToEmps);
        delete table;
    }
}

bool addRel(EMT* table, const string& emp, const string& mgr) {
    if (!table || emp.empty() || mgr.empty()) {
        return false;
    }
    if (!cuckooInsert(table->mgrToEmps, mgr + ":" + emp, 1)) {
        return false;
    }
    return true;
}

int countAllSubs(EMT* table, const string& mgr, vector<string>& visited) {
    int cnt = 0;
    for (const auto& v : visited) {
        if (v == mgr) return 0;
    }
    visited.push_back(mgr);
    
    //поиск в table1
    for (int i = 0; i < table->mgrToEmps->capacity; i++) {
        if (!table->mgrToEmps->table1[i].isEmpty && !table->mgrToEmps->table1[i].isDeleted) {
            string key = table->mgrToEmps->table1[i].key;
            size_t pos = key.find(':');
            if (pos != string::npos) {
                string m = key.substr(0, pos);
                string e = key.substr(pos + 1);
                
                if (m == mgr && e != mgr) {
                    cnt++;
                    cnt += countAllSubs(table, e, visited);
                }
            }
        }
    }
    
    //поиск в table2
    for (int i = 0; i < table->mgrToEmps->capacity; i++) {
        if (!table->mgrToEmps->table2[i].isEmpty && !table->mgrToEmps->table2[i].isDeleted) {
            string key = table->mgrToEmps->table2[i].key;
            size_t pos = key.find(':');
            if (pos != string::npos) {
                string m = key.substr(0, pos);
                string e = key.substr(pos + 1);
                
                if (m == mgr && e != mgr) {
                    cnt++;
                    cnt += countAllSubs(table, e, visited);
                }
            }
        }
    }
    
    return cnt;
}

int countSubs(EMT* table, const string& mgr) {
    if (!table || mgr.empty()) {
        return 0;
    }
    
    vector<string> visited;
    return countAllSubs(table, mgr, visited);
}

void printSubs(EMT* table) {
    if (!table) {
        return;
    }
    
    vector<string> mgrs;
    
    //сбор менеджеров из table1
    for (int i = 0; i < table->mgrToEmps->capacity; i++) {
        if (!table->mgrToEmps->table1[i].isEmpty && !table->mgrToEmps->table1[i].isDeleted) {
            string key = table->mgrToEmps->table1[i].key;
            size_t pos = key.find(':');
            if (pos != string::npos) {
                string mgr = key.substr(0, pos);
                bool found = false;
                for (const auto& m : mgrs) {
                    if (m == mgr) {
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    mgrs.push_back(mgr);
                }
            }
        }
    }
    
    //сбор менеджеров из table2
    for (int i = 0; i < table->mgrToEmps->capacity; i++) {
        if (!table->mgrToEmps->table2[i].isEmpty && !table->mgrToEmps->table2[i].isDeleted) {
            string key = table->mgrToEmps->table2[i].key;
            size_t pos = key.find(':');
            if (pos != string::npos) {
                string mgr = key.substr(0, pos);
                bool found = false;
                for (const auto& m : mgrs) {
                    if (m == mgr) {
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    mgrs.push_back(mgr);
                }
            }
        }
    }

    for (size_t i = 0; i < mgrs.size(); i++) {
        int cnt = countSubs(table, mgrs[i]);
        cout << mgrs[i] << "-" << cnt;
        if (i != mgrs.size() - 1) {
            cout << ", ";
        }
    }
    cout << endl;
}

void empTask() {
    EMT* table = createEMT(100);
    
    cout << "=== Задача с сотрудниками ===" << endl;
    cout << "Команды:" << endl;
    cout << "ADD <сотрудник> <менеджер>" << endl;
    cout << "COUNT <менеджер>" << endl;
    cout << "PRINT" << endl;
    cout << "EXIT" << endl;
    
    string cmd;
    while (true) {
        cout << "> ";
        getline(cin, cmd);
        
        if (cmd == "EXIT") break;
        
        vector<string> params;
        stringstream ss(cmd);
        string token;
        
        while (ss >> token) {
            params.push_back(token);
        }
        
        if (params.empty()) continue;
        
        if (params[0] == "ADD") {
            if (params.size() < 3) {
                cout << "Ошибка: ADD требует сотрудника и менеджера" << endl;
                continue;
            }
            string emp = params[1];
            string mgr = params[2];
            if (addRel(table, emp, mgr)) {
                cout << "Добавлено: " << emp << " -> " << mgr << endl;
            } else {
                cout << "Ошибка добавления" << endl;
            }
        }
        else if (params[0] == "COUNT") {
            if (params.size() < 2) {
                cout << "Ошибка: COUNT требует имя менеджера" << endl;
                continue;
            }
            string mgr = params[1];
            int cnt = countSubs(table, mgr);
            cout << "Подчиненных у " << mgr << ": " << cnt << endl;
        }
        else if (params[0] == "PRINT") {
            printSubs(table);
        }
        else {
            cout << "Неизвестная команда" << endl;
        }
    }
    
    destroyEMT(table);
}
