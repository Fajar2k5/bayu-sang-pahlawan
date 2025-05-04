#ifndef FILEWRITER_HPP
#define FILEWRITER_HPP

#include <fstream>
#include <string>
#include <vector>
#include <stdexcept>
#include <utility>
#include <iomanip>
using namespace std;

class FileWriter {
private:
    ofstream file;
public:
    FileWriter(const string& fileName);
    ~FileWriter();

    void writeItem(const string& item);
    void writeInt(int value);
    void writeFloat(float value, int precision = 2);
    void writeDouble(double value, int precision = 2);
    void writeQuotedString(const string& text);
    void writeStringList(const vector<string>& list);
    void writeStringDoublePairs(const vector<pair<string, double>>& pairs, int precision = 2);
    void endLine(); 
};

#endif