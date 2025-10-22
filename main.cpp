#include <iostream>
#include "rbtree.h"
#include "dfs.h"
#include "histogram.h"
#include <vector>
#include "set.h"
#include "hash-table.h"
#include "sot.h"
#include <sstream>
#include <map>
#include <fstream>

using namespace std;

string currFilename;
map<string, Set*> sets;

bool loadFromFile() {
    if (currFilename.empty()) return false;
    
    ifstream file(currFilename);
    if (!file.is_open()) {
        cout << "Не удалось открыть файл: " << currFilename << endl;
        return false;
    }
    
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        
        vector<string> params;
        stringstream ss(line);
        string token;
        
        while (ss >> token) {
            params.push_back(token);
        }
        
        if (params.size() < 2) continue;
        
        string type = params[0];
        
        if (type == "SET") {
            string setName = params[1];
            
            if (sets.find(setName) == sets.end()) {
                sets[setName] = createSet();
            }
            
            for (size_t i = 2; i < params.size(); i++) {
                setadd(sets[setName], params[i]);
            }
        }
    }
    
    file.close();
    return true;
}

bool saveToFile() {
    if (currFilename.empty()) return false;
    
    ofstream file(currFilename);
    if (!file.is_open()) {
        cout << "Не удалось создать файл: " << currFilename << endl;
        return false;
    }
    for (const auto& pair : sets) {
        const string& setName = pair.first;
        Set* set = pair.second;
        vector<string> elements;
        getSetElements(set, elements);
        
        
        file << "SET " << setName;
        for (const string& element : elements) {
            file << " " << element;
        }
        file << endl;
    }
    
    file.close();
    return true;
}

void SCREATE(const vector<string>& params) {
    if (params.size() < 2) {
        throw runtime_error("Ошибка: SCREATE требует имя множества");
    }
    string setName = params[1];    
    if (sets.find(setName) != sets.end()) {
        destroySet(sets[setName]);
    }  
    sets[setName] = createSet();
    saveToFile();
}

bool processSetCommand(const vector<string>& params) {
    if (params.empty()) return false;
    
    string command = params[0];
    
    if (command == "SCREATE") {
        SCREATE(params);
        return true;
    }
    else if (command == "SETADD") {
        if (params.size() < 3) {
            cerr << "Ошибка: SETADD требует имя множества и элемент" << endl;
            return false;
        }  
        string setName = params[1];
        string element = params[2];
    
        if (sets.find(setName) == sets.end()) {
            sets[setName] = createSet();
        }
    
        bool result = setadd(sets[setName], element);
        if (result) {
            cout << "Элемент '" << element << "' добавлен в множество '" << setName << "'" << endl;
        } else {
            cout << "Элемент '" << element << "' уже существует в множестве '" << setName << "'" << endl;
        }
        saveToFile();
        return result;
    }
    else if (command == "SETDEL") {
        if (params.size() < 3) {
            cerr << "Ошибка: SETDEL требует имя множества и элемент" << endl;
            return false;
        }
        string setName = params[1];
        string element = params[2];
        
        if (sets.find(setName) == sets.end()) {
            cerr << "Ошибка: множество '" << setName << "' не найдено" << endl;
            return false;
        }
        
        bool result = setdel(sets[setName], element);
        if (result) {
            cout << "Элемент '" << element << "' удален из множества '" << setName << "'" << endl;
        } else {
            cout << "Элемент '" << element << "' не найден в множестве '" << setName << "'" << endl;
        }
        saveToFile();
        return result;
    }
    else if (command == "SET_AT") {
        if (params.size() < 3) {
            cerr << "Ошибка: SET_AT требует имя множества и элемент" << endl;
            return false;
        }
        string setName = params[1];
        string element = params[2];
    
        if (sets.find(setName) == sets.end()) {
            cout << "Множество '" << setName << "' не найдено" << endl;
            return false;
        }
    
        int result = set_at(sets[setName], element);
        if (result != -1) {
            cout << "Элемент '" << element << "' найден в множестве '" << setName 
                 << "' со значением: " << result << endl;
        } else {
            cout << "Элемент '" << element << "' не найден в множестве '" << setName << "'" << endl;
        }
        return result != -1;
    }
    else if (command == "PRINT") {
        if (params.size() < 2) {
            if (sets.empty()) {
                cout << "Нет множеств для отображения" << endl;
            } else {
                cout << "=== Все множества ===" << endl;
                for (const auto& pair : sets) {
                    cout << "Множество '" << pair.first << "': ";
                    printSet(pair.second);
                }
            }
        } else {
            string setName = params[1];
            if (sets.find(setName) == sets.end()) {
                cerr << "Ошибка: множество '" << setName << "' не найдено" << endl;
                return false;
            }
            cout << "Множество '" << setName << "': ";
            printSet(sets[setName]);
        }
        return true;
    }
    else if (command == "HELP") {
        cout << "=== Доступные команды для работы с множествами ===" << endl;
        cout << "SCREATE <имя_множества> - создать множество" << endl;
        cout << "SETADD <имя_множества> <элемент> - добавить элемент в множество" << endl;
        cout << "SETDEL <имя_множества> <элемент> - удалить элемент из множества" << endl;
        cout << "SET_AT <имя_множества> <элемент> - проверить наличие элемента в множестве" << endl;
        cout << "PRINT [имя_множества] - вывести все множества или конкретное множество" << endl;
        cout << "HELP - показать эту справку" << endl;
        return true;
    }
    else {
        cerr << "Неизвестная команда: " << command << endl;
        return false;
    }
}

void interactiveMode() {
    int choice;    
    do {
        cout << "=== Главное меню ===" << endl;
        cout << "1 - Обход дерева в глубину (DFS)" << endl;
        cout << "2 - Черепахи" << endl;
        cout << "3 - Гистограмма" << endl;
        cout << "4 - Количество сотрудников" << endl;
        cout << "0 - Выход" << endl;
        cout << "Выберите задание: ";
        cin >> choice;
        cin.ignore();
        
        switch(choice) {
            case 1: {
                vector<int> numbers;
                string input;
                
                cout << "Введите числа для создания дерева (через пробел): ";
                getline(cin, input);
                
                stringstream ss(input);
                int number;
                while (ss >> number) {
                    numbers.push_back(number);
                }
                
                RBTree* tree = createRBTree();
                for (int num : numbers) {
                    insertRBTree(tree, num);
                }
                
                if (tree->root == tree->nil) {
                    cout << "Дерево пустое!" << endl;
                } else {
                    cout << "Структура красно-черного дерева:" << endl;
                    printRBTree(tree);
                    dfsTravel(tree);
                }
                
                destroyRBTree(tree);
                break;
            }
            case 2: {
                cout << "=== Задание с черепахами ===" << endl;
                int n;
                cout << "Введите количество черепах: ";
                cin >> n;
            
                vector<pair<int, int>> turtles(n);
                cout << "Введите пары чисел a_i b_i для каждой черепахи:" << endl;
                for (int i = 0; i < n; i++) {
                    cin >> turtles[i].first >> turtles[i].second;
                }
                cin.ignore();

                Set* occupiedPositions = createSet();
                int truthCount = 0;

                for (int i = 0; i < n; i++) {
                    int a = turtles[i].first;
                    int b = turtles[i].second;
                    if (a + b == n - 1 && a >= 0 && b >= 0) {
                        string pos = to_string(a);
                        if (set_at(occupiedPositions, pos) == -1) {
                            setadd(occupiedPositions, pos);
                            truthCount++;
                        }
                    }
                }
            
                cout << "Максимальное количество черепах, говорящих правду: " << truthCount << endl;
            
                destroySet(occupiedPositions);
                break;
            }
            case 3: {
                cout << "Гистограмма" << endl;
                string text;
                cout << "Введите текст для построения гистограммы: ";
                getline(cin, text);
                
                buildHistogram(text);
                break;
            }
            case 4: {
                empTask();
                break;              
            }
            case 0: {
                cout << "Выход из программы." << endl;
                break;
            }
            default: {
                cout << "Неверный выбор! Попробуйте снова." << endl;
            }
        }
        cout << endl;
        
    } while (choice != 0);
}

int main(int argc, char* argv[]) {
    vector<string> queries;
    bool fileMode = false;
    
    for (int i = 1; i < argc; i++) {
        string arg = argv[i];
        if (arg == "--file" && i + 1 < argc) {
            currFilename = argv[++i];
            fileMode = true;
        } else if (arg == "--query" && i + 1 < argc) {
            queries.push_back(argv[++i]);
            fileMode = true;
        }
    }
    
    if (!currFilename.empty()) {
        loadFromFile();
    }
    
    if (fileMode) {
        bool allSuccess = true;
        for (const auto& query : queries) {
            vector<string> params;
            stringstream ss(query);
            string token;
            
            while (ss >> token) {
                params.push_back(token);
            }
            
            if (!processSetCommand(params)) {
                allSuccess = false;
            }
        }
        
        if (!currFilename.empty()) {
            saveToFile();
        }
        
        for (auto& set_pair : sets) {
            destroySet(set_pair.second);
        }
        
        return allSuccess ? 0 : 1;
    }
    
    interactiveMode();
 
    if (!currFilename.empty()) {
        saveToFile();
    }

    for (auto& set_pair : sets) {
        destroySet(set_pair.second);
    }
    
    return 0;
}
