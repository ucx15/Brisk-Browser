#include "./tree.hpp"
#include <iostream>


// Standalone Helper Funtions
template <typename T>
void inOrderTraversal(const Node<T> *root) {
    if (root == nullptr) {
        return;
    }

    std::cout << root->value << ' ';

    if (! (root->children.size())) {
        return;
    }

    for (auto child : root->children) {
        inOrderTraversal(child);
        // std::cout << child->value << '\n';
    }

    std::cout << '\n';
}


// Ctors and Dtors
template <typename T>
Tree<T>::Tree(): root(nullptr) {};

template <typename T>
Tree<T>::Tree(Node<T> *root): root(root) {};

template <typename T>
Tree<T>::~Tree() {};

// Methods

template <typename T>
void Tree<T>::traverse() {
    inOrderTraversal((this->root));
}
