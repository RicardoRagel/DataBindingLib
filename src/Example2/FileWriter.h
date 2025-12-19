#pragma once

#include <string>
#include <fstream>

class FileWriter {
private:
    std::ofstream file;
    
public:
    FileWriter();
    ~FileWriter();
    
    bool open();
    void close();
    bool isOpen() const;
    void write(const std::string& data);
    bool writeAndCheck(const std::string& data);
    void clean();
};
