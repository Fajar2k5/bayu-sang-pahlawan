#include "../../include/config/FileReader.hpp"

FileReader::FileReader(const string& fileName) {
    file.open(fileName);
    if (!file.is_open()) {
        throw runtime_error("Failed to open file: " + fileName);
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

std::vector<std::string> FileReader::getNextStringList() {
        skipWhiteSpace();
        std::vector<std::string> list;
        std::string word;
        while (lineStream >> word) {
            list.push_back(word);
        }
        return list;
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