#pragma once


#include <vector>
#include <string>
#include <unordered_map>



#define AttributeArray std::unordered_map<std::string, std::string>



template <typename T>
class Node {
public:
    T value;
    std::vector<Node<T> *> children;
    Node *parent;

    // Constructors
    Node();
    Node(T value);
    Node(T value, const Node *parent);

    // Destructors
    ~Node();

    // Methods
public:
    void addChild(Node<T> *child);
};


template <typename T>
class TagNode : public Node {
public:
    AttributeArray attributes;
    bool selfClosing;

    // Ctors
    TagNode(std::string value);
    TagNode(std::string value, AttributeArray attributes);
    TagNode(std::string value, AttributeArray attributes, bool selfClosing);
};
