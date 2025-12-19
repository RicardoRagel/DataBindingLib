#include "FileWriter.h"

FileWriter::FileWriter() = default;

FileWriter::~FileWriter() {
    close();
}

bool FileWriter::open() {
    if (!file.is_open()) {
        file.open("output.txt", std::ios::out | std::ios::app);
    }
    return file.is_open();
}

void FileWriter::close() {
    if (file.is_open()) {
        file.close();
    }
}

bool FileWriter::isOpen() const {
    return file.is_open();
}

void FileWriter::write(const std::string& data) {
    if (file.is_open()) {
        file << data;
    }
}

bool FileWriter::writeAndCheck(const std::string& data) {
    if (!file.is_open()) {
        return false;
    }
    file << data;
    return file.good();
}
