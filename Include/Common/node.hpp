#pragma once

#include <vector>


template <typename T>
class Node {
public:
    T value;
    std::vector<Node<T> *> children;
    Node *parent;

    // Constructors
    Node();
    Node(T value);
    Node(T value, Node *parent);

    // Destructors
    ~Node();

    // Methods
public:
    void addChild(Node<T> *child);
};

#include "./node.tpp"
