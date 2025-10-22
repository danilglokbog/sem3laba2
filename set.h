#ifndef SET_H
#define SET_H

#include <string>
#include <vector>

struct Set;

Set* createSet(int initialcap = 10);
void destroySet(Set* set);
bool setadd(Set* set, const std::string& elem);
bool setdel(Set* set, const std::string& elem);
int set_at(Set* set, const std::string& elem); 
void printSet(const Set* set);
void getSetElements(Set* set, std::vector<std::string>& elements);

#endif
