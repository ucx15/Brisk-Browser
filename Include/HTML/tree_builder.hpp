#pragma once

#include "Common/tree.hpp"
#include "HTML/tag.hpp"
#include "HTML/tokenizer.hpp"


Tree<TagNode> buildDOM(std::vector<Token> tokens);

void test();
