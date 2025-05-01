#include "../../include/config/FileReader.hpp"
#include "../../include/config/ConfigExceptions.hpp"

FileReader::FileReader(const string& fileName) {
    file.open(fileName);
    if (!file.is_open()) {
        throw ConfigNotFoundException(fileName);
    }
    loadNextLine();
}

FileReader::~FileReader() {
    if (file.is_open())
        file.close();
}

bool FileReader::getNextItem(string& item) {
    skipWhiteSpace();
    if (!lineStream.good()) return false;
    if (lineStream >> item) {
        return true;
    } else {
        return false;
    }
}
bool FileReader::getNextInt(int& number) {
    skipWhiteSpace();
    if (!lineStream.good()) return false;
    if (lineStream >> number) {
        return true;
    } else {
        return false;
    }
}

bool FileReader::getNextFloat(float& number) {
    skipWhiteSpace();
    if (!lineStream.good()) return false;
    if (lineStream >> number) {
        return true;
    } else {
        return false;
    }
}

bool FileReader::getNextDouble(double& number) {
    skipWhiteSpace();
    if (!lineStream.good()) return false;
    if (lineStream >> number) {
        return true;
    } else {
        return false;
    }
}

bool FileReader::getNextQuotedString(string& quoted) {
    skipWhiteSpace();
    if (!lineStream.good()) return false;

    char ch;
    lineStream >> ch;
    if (ch != '\"') return false;

    getline(lineStream, quoted, '\"');
    return true;
}

vector<string> FileReader::getNextStringList() {
    skipWhiteSpace();
    std::vector<std::string> list;
    std::string word;
    while (lineStream >> word) {
        if (word == "-") break;
        list.push_back(word);
    }
    return list;
}

vector<pair<string, double>> FileReader::getNextStringDoublePairs(bool& valid) {
    skipWhiteSpace();
    vector<pair<string, double>> pairs;
    string key;
    double value;
    valid = true;

    while (lineStream >> key) {
        if (key == "-") break;

        if (!(lineStream >> value)) {
            valid = false;
            break; // Failed to read a double after the string
        }

        pairs.emplace_back(key, value);
    }

    return pairs;
}

bool FileReader::getNextLine() {
    if (getline(file, currentLine)) {
        lineStream.clear();
        lineStream.str(currentLine);
        return true;
    } else {
        return false;
    }
}

void FileReader::loadNextLine() {
    getNextLine();
}

void FileReader::skipWhiteSpace() {
    while (lineStream.peek() == ' ') {
        lineStream.get();
    }
}