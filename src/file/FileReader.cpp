#include "../../include/FileReader.hpp"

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
    if (!lineStream.good()) return false;

    if (lineStream >> item) {
        return true;
    } else {
        return false;
    }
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