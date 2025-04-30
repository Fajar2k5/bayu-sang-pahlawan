#ifndef FILEREADER_HPP
#define FILEREADER_HPP

#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <stdexcept>
using namespace std;


class FileReader {
private:
    ifstream file;
    string currentLine;
    istringstream lineStream;
public:
    FileReader(const string& fileName);
    ~FileReader();

    bool getNextItem(string& item);
    bool getNextInt(int& item);
    bool getNextFloat(float& number);
    bool getNextDouble(double& number);
    bool getNextQuotedString(string& quoted);
    vector<string> getNextStringList();
    vector<pair<string, double>> getNextStringDoublePairs(bool& valid);
    bool getNextLine();
private:
    void loadNextLine();
    void skipWhiteSpace();
};

#endif