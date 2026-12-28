#include "HTML/tag.hpp"
#include <iostream>

const char *TAGNAMEtoStr(TAGNAME tag) {
    switch (tag) {
    case TAGNAME::HTML:
        return "HTML";
    case TAGNAME::BODY:
        return "BODY";
    case TAGNAME::H1:
        return "H1";
    case TAGNAME::H2:
        return "H2";
    case TAGNAME::H3:
        return "H3";
    case TAGNAME::H4:
        return "H4";
    case TAGNAME::H5:
        return "H5";
    case TAGNAME::H6:
        return "H6";
    case TAGNAME::P:
        return "P";
    case TAGNAME::BR:
        return "BR";
    case TAGNAME::IMG:
        return "IMG";
    case TAGNAME::HR:
        return "HR";
    case TAGNAME::INPUT:
        return "INPUT";
    default:
        return "Undefined";
    };
}

// ----- TagElement -----
TagElement::TagElement(TAGNAME name)
    : Node<TAGNAME>(name) {}

TagElement::TagElement(TAGNAME name, AttributeArray attributes)
    : Node<TAGNAME>(name), attributes(attributes) {}

bool TagElement::isSelfClosing() {
    switch (value) {
    case TAGNAME::BR:
    case TAGNAME::IMG:
    case TAGNAME::HR:
    case TAGNAME::INPUT:
        return true;
    default:
        return false;
    }
}

const char *TagElement::toStr() {
    return TAGNAMEtoStr(value);
}
