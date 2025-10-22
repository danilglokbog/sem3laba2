#include <iostream>
#include <map>
#include <sstream>
#include "histogram.h"
#include "dynarr.h"

using namespace std;

void buildHistogram(const string& text) {
    if (text.empty()) {
        cout << "error" << endl;
        return;
    }    
    map<string, int> freq;   
    for (size_t i = 0; i < text.length(); i++) {
        unsigned char c = text[i];
        if (c == ' ' || c == '\n' || c == '\r' || c == '\t') {
            continue;
        }       
        string character;
        if (c < 128) {
            character = string(1, c);
        } else {
            character = text.substr(i, 2);
            i++;
        }
        freq[character]++;
    }   
    if (freq.empty()) {
        cout << "error" << endl;
        return;
    }
    DynArr* charCounts = createArr();
    for (const auto& pair : freq) {
        for (int i = 0; i < pair.second; i++) {
            addToEnd(charCounts, pair.first);
        }
    }
    int maxH = 0;
    for (const auto& pair : freq) {
        if (pair.second > maxH) {
            maxH = pair.second;
        }
    } 
    for (int row = maxH; row > 0; row--) {
        for (const auto& pair : freq) {
            if (pair.second >= row) {
                cout << "#";
            } else {
                cout << " ";
            }
        }
        cout << endl;
    }
    for (const auto& pair : freq) {
        cout << pair.first;
    }
    cout << endl; 
    destroyArr(charCounts);
}
