#include <iostream>
#include <string>
#include <vector>

#include "HTML/html_parser.hpp"
#include "HTML/tokenizer.hpp"
#include "HTML/tree_builder.hpp"
#include "Utils/utils.hpp"


bool parseHTML(const char* html, uint64_t length) {
    // return tokenize(html, length);
    std::vector<Token> tokens = tokenize(html, length);
    // auto DOM = buildDOM(tokens);
    
    test();
    return true;

    // OUTPUT
    for (const auto& token : tokens) {
        std::cout << "TOKEN: " << token.data << "  " << (token.type == TokenType::TEXT? "Text" : "Tag") << '\n';
    }
    return true;
}


bool parseFile(char *filename) {
    uint64_t fileLength;
    char *fileData;

    if (!readFile(filename, &fileLength, &fileData)) {
        std::cerr << "File Reading fucked up!!!\n";
        return false;
    };
    
    std::cout << "Length: " << fileLength << "\n";
    // std::cout << "Data: " << fileData << "\n";
    parseHTML(fileData, fileLength);
    
    
    delete[] fileData;
    return true;
}