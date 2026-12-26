#include "./node.hpp"


// Ctors
template <typename T>
Node<T>::Node() : value(NULL), parent(nullptr) {}

template <typename T>
Node<T>::Node(T value) : value(value), parent(nullptr) {}

template <typename T>
Node<T>::Node(T value, Node *parent) : value(value), parent(parent) {
    if (parent != nullptr) {
        parent->children.emplace_back(this);
    }
}

template <typename T>
Node<T>::~Node() {}

// Methods
template <typename T>
void Node<T>::addChild(Node<T> *child) {
    children.emplace_back(child);
    child->parent = this;
}
