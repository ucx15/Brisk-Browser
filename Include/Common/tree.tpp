#include "./tree.hpp"
#include <iostream>


// Ctors and Dtors
template <typename T>
Tree<T>::Tree() {};

template <typename T>
Tree<T>::Tree(Node<T> *root) {};

template <typename T>
Tree<T>::~Tree() {};

// Methods
template <typename T>
void Tree<T>::traverse() {
    if (root != nullptr & root->children != nullptr) {
        for (auto child : root->children) {
            std::cout << child->value << '\n';
        }
    }
};
