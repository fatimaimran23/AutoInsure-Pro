#pragma once
#include <string>
#include <vector>

using namespace std;

class FileHandler {
public:
    static vector<string> readLines(const string& filename);

    static bool writeLines(const string& filename,
        const vector<string>& lines);

    static bool appendLine(const string& filename, const string& line);

    static void ensureFileExists(const string& filename);

    static vector<string> splitCSV(const string& line, char delimiter = '|');

    static string joinCSV(const vector<string>& tokens, char delimiter = '|');
};