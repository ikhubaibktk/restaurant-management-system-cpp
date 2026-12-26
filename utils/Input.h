#ifndef INPUT_H
#define INPUT_H

// Safe keyboard input. Every read takes one whole line and re-asks until it is valid,
// so a typo can never leave cin in a failed state (which caused endless loops).

#include <iostream>
#include <string>
#include <cstdlib>
#include <cerrno>
#include <cmath>
using namespace std;

inline string trim(const string& s) {
    size_t first = s.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = s.find_last_not_of(" \t\r\n");
    return s.substr(first, last - first + 1);
}

// Read a non-empty line of text
inline string readLine(const string& prompt) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) {       // input closed (Ctrl+Z / Ctrl+D)
            cout << endl << "Input closed. Exiting." << endl;
            exit(0);
        }
        line = trim(line);
        if (!line.empty()) return line;
        cout << "Input cannot be empty." << endl;
    }
}

// Read a whole number between minValue and maxValue
inline int readInt(const string& prompt, int minValue, int maxValue) {
    while (true) {
        string line = readLine(prompt);
        char* end = NULL;
        errno = 0;
        long value = strtol(line.c_str(), &end, 10);
        if (*end == '\0' && errno == 0 && value >= minValue && value <= maxValue) {
            return static_cast<int>(value);
        }
        cout << "Please enter a whole number from " << minValue << " to " << maxValue << "." << endl;
    }
}

inline int readChoice() {
    return readInt("Choice: ", 0, 99);
}

// Read a price / amount between minValue and maxValue
inline double readAmount(const string& prompt, double minValue, double maxValue) {
    while (true) {
        string line = readLine(prompt);
        char* end = NULL;
        double value = strtod(line.c_str(), &end);
        if (*end == '\0' && isfinite(value) && value >= minValue && value <= maxValue) {
            return value;
        }
        cout << "Please enter a number from " << minValue << " to " << maxValue << "." << endl;
    }
}

// Lower-case copy, used for case-insensitive name matching
inline string toLower(string s) {
    for (size_t i = 0; i < s.size(); i++) {
        s[i] = static_cast<char>(tolower(static_cast<unsigned char>(s[i])));
    }
    return s;
}

#endif
