#include <iostream>
#include <string>
#include <vector>
#include <cstdint>

#include "HTML/tokenizer.hpp"

std::vector<Token> tokenize(const char *html, uint64_t length) {
    std::vector<Token> tokens(0);

    uint64_t i = 0;
    while (i < length) {

        // TAG
        if (html[i] == '<') {
            uint64_t start = ++i;

            while (i<length && html[i] != '>') {
                i++;
            }

            if (i >= length) {
                // return tokens;
                break;
            }

            std::string tagstr(html + start, i - start);

            tokens.emplace_back(Token {
                .data = tagstr,
                .type = TokenType::TAG
            });

            i++;
            continue;
        }

        // TEXT DATA
        uint64_t start = i;
        while (i < length && html[i] != '<') {
            i++;
        }

        std::string tagdata;

        for (uint64_t j=start; j<i; j++) {
            if (html[j] != '\n') {
                tagdata += html[j];
            }
        }

        if (!tagdata.empty()) {
            tokens.emplace_back(Token {
                .data = tagdata,
                .type = TokenType::TEXT
            });
        }
    }

    // return true;
    return tokens;
}
