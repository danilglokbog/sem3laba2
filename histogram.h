#ifndef HISTOGRAM_H
#define HISTOGRAM_H
#include <string>
#include "dynarr.h"
struct CharCount {
    std::string ch; 
    int count;
};
void buildHistogram(const std::string& text);

#endif
