#pragma once

#include <cstdint>
#include <string>


enum class TokenType {
    TAG,
    TEXT
};


struct Token {
    std::string data;
    TokenType type;
};

std::vector<Token> tokenize(const char *html, uint64_t length);

