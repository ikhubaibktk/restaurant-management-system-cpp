#ifndef HELPERS_H
#define HELPERS_H

#include <iostream>
#include <string>
#include <ctime>
using namespace std;

// Simple helper functions

inline void printLine() {
    cout << "----------------------------------------" << endl;
}

inline void printHeader(string title) {
    printLine();
    cout << "  " << title << endl;
    printLine();
}

// Current local date and time, e.g. "2026-05-15 12:00"
inline string getTimestamp() {
    time_t now = time(NULL);
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M", localtime(&now));
    return buffer;
}

#endif