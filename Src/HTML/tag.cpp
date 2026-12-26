#include "HTML/tag.hpp"

// ----- TagNode -----
TagNode::TagNode(TAGNAME name)
    : Node<TAGNAME>(name), selfClosing(false) {}

TagNode::TagNode(TAGNAME name, AttributeArray attributes)
    : Node<TAGNAME>(name), attributes(attributes), selfClosing(false) {}

TagNode::TagNode(TAGNAME name, AttributeArray attributes, bool selfClosing)
    : Node<TAGNAME>(name), attributes(attributes), selfClosing(selfClosing) {}