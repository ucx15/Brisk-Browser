#pragma once

#include "node.hpp"


template <typename T>
class Tree {

public:
    Node<T> *root;

    // ctors and dtors
    
    Tree();
    Tree(Node<T> *root);

    ~Tree();

    // inorder traversal
    void traverse();
};

template <typename T>
void inOrderTraversal(const Node<T> *root);

#include "./tree.tpp"
