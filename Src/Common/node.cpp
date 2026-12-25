#include <vector>
#include <string>

#include "Common/node.hpp"


// ----- Node -----

// Ctors
template <typename T>
Node<T>::Node() : value(NULL), parent(nullptr) {}

template <typename T>
Node<T>::Node(T value) : value(value) {}

template <typename T>
Node<T>::Node(T value, const Node *parent) : value(value), parent(parent) {}


// Methods
template <typename T>
void Node<T>::addChild(Node<T> *child) {
    children.emplace_back(child);
    child->parent = this;
}



// ----- TagNode -----
template <typename T>
TagNode<T>::TagNode(std::string name) {};

template <typename T>
TagNode<T>::TagNode(std::string name, AttributeArray attributes) {};

template <typename T>
TagNode<T>::TagNode(std::string name, AttributeArray attributes, bool selfClosing) {};
