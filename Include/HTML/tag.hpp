#pragma once

#include <string>
#include <unordered_map>

#include "Common/node.hpp"

#define AttributeArray std::unordered_map<std::string, std::string>

enum TAGNAME {
    HTML,
    BODY,
    H1,
    H2,
    H3,
    H4,
    H5,
    H6,
    P,
    BR,
    IMG,
    HR,
    INPUT,
    META,
    DOCTYPE
};

const char * TAGNAMEtoStr(TAGNAME tag);

class TagElement : public Node<TAGNAME> {
public:
    AttributeArray attributes;

    // Ctors
    TagElement(TAGNAME name);
    TagElement(TAGNAME name, AttributeArray attributes);

    bool isSelfClosing();
    const char* toStr();
};
