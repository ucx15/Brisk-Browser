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
    P
};


class TagNode : public Node<TAGNAME> {
public:
    AttributeArray attributes;
    bool selfClosing;

    // Ctors
    TagNode(TAGNAME name);
    TagNode(TAGNAME name, AttributeArray attributes);
    TagNode(TAGNAME name, AttributeArray attributes, bool selfClosing);
};
