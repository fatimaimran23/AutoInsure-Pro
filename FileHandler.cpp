#define _CRT_SECURE_NO_WARNINGS
#include "FileHandler.h"
#include <fstream>
#include <sstream>
#include <iostream>
using namespace std;

vector<string> FileHandler::readLines(const string& filename) {
    vector<string> lines;
    ifstream file(filename);
    if (!file.is_open()) {
        return lines;
    }
    string line;
    while (getline(file, line)) {

        if (!line.empty() && line[0] != '#') {
            lines.push_back(line);
        }
    }
    file.close();
    return lines;
}

bool FileHandler::writeLines(const string& filename,
                             const vector<string>& lines) {
    ofstream file(filename, ios::trunc);
    if (!file.is_open()) {
        cerr << "[FileHandler] Could not open for writing: " << filename << "\n";
        return false;
    }
    for (const auto& line : lines) {
        file << line << "\n";
    }
    file.close();
    return true;
}

bool FileHandler::appendLine(const string& filename, const string& line) {
    ofstream file(filename, ios::app);
    if (!file.is_open()) {
        cerr << "[FileHandler] Could not open for appending: " << filename << "\n";
        return false;
    }
    file << line << "\n";
    file.close();
    return true;
}

void FileHandler::ensureFileExists(const string& filename) {
    ifstream test(filename);
    if (!test.good()) {
        ofstream create(filename);
        create.close();
    }
}

vector<string> FileHandler::splitCSV(const string& line, char delimiter) {
    vector<string> tokens;
    stringstream ss(line);
    string token;
    while (getline(ss, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}

string FileHandler::joinCSV(const vector<string>& tokens, char delimiter) {
    string result;
    for (size_t i = 0; i < tokens.size(); ++i) {
        result += tokens[i];
        if (i + 1 < tokens.size()) result += delimiter;
    }
    return result;
}
