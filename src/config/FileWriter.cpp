#include "../../include/config/FileWriter.hpp"

FileWriter::FileWriter(const string& fileName) {
    file.open(fileName);
    if (!file.is_open()) {
        throw runtime_error("Failed to open file for writing: " + fileName);
    }
}

FileWriter::~FileWriter() {
    if (file.is_open()) {
        file.close();
    }
}

void FileWriter::writeItem(const string& item) {
    file << item << " ";
}

void FileWriter::writeInt(int value) {
    file << value << " ";
}

void FileWriter::writeFloat(float value, int precision) {
    file << fixed << setprecision(precision) << value << " ";
}

void FileWriter::writeDouble(double value, int precision) {
    file << fixed << setprecision(precision) << value << " ";
}

void FileWriter::writeQuotedString(const string& text) {
    file << "\"" << text << "\" ";
}

void FileWriter::writeStringList(const vector<string>& list) {
    for (const auto& str : list) {
        file << str << " ";
    }
}

void FileWriter::writeStringDoublePairs(const vector<pair<string, double>>& pairs, int precision) {
    for (const auto& [str, val] : pairs) {
        file << str << " " << fixed << setprecision(precision) << val << " ";
    }
}

void FileWriter::endLine() {
    file << '\n';
}
