#include <cstdint>
#include <fstream>

#include "Utils/utils.hpp"


bool readFile(const char *filename, uint64_t* length, char ** data) {

    std::ifstream file(filename, std::ifstream::binary);
    if (!file) {
        return false;
    }

    file.seekg(0, file.end);
    uint32_t fileLength = file.tellg();
    file.seekg(0, file.beg);

    *length = fileLength;

    *data = new char[fileLength];

    file.read(*data, fileLength);
    file.close();
    return true;
}
