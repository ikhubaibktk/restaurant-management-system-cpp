#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include <iostream>
#include <fstream>
using namespace std;

// Simple file logging utility
struct FileHandler {
    string logFile;

    FileHandler() {
        logFile = "restaurant_log.txt";
    }

    FileHandler(string filename) {
        this->logFile = filename;
    }

    void writeLog(string message) {
        ofstream file;
        file.open(logFile.c_str(), ios::app);
        if (file.is_open()) {
            file << message << endl;
            file.close();
        }
    }

    void clearLog() {
        ofstream file;
        file.open(logFile.c_str(), ios::trunc);
        file.close();
        cout << "Log cleared." << endl;
    }

    void readLog() {
        ifstream file;
        file.open(logFile.c_str());
        if (!file.is_open()) {
            cout << "No log file found." << endl;
            return;
        }
        cout << "=== Log File ===" << endl;
        string line;
        while (getline(file, line)) {
            cout << line << endl;
        }
        file.close();
    }
};

#endif