#pragma once

#include "Common/tree.hpp"
#include "HTML/tag.hpp"
#include "HTML/tokenizer.hpp"


Tree<TagElement> buildDOM(std::vector<Token> tokens);

void test();
