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
    bool getNextLine();
private:
    void loadNextLine();
};

#endif