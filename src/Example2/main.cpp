#include <iostream>

#include "FileWriter.h"
#include "DB/Property.h"

int main() {
    FileWriter fw;
    fw.open();
    
    // Write into a file everytime a string is changed
    DB::String str;
    str.bind(&fw, &FileWriter::write);
    str.set("Hey there\n");

    // In case of the variable to write is different of a string, simply use an adapter function
    DB::Int i;
    i.bind([&fw](const int& value) {
        fw.write(std::to_string(value) + "\n");
    });
    i.set(1);
    i.set(2);
    i.set(3);

    str.set("Goodbye!\n");

    fw.close();
    return 0;
}
