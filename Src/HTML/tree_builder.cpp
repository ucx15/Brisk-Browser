#include "HTML/tree_builder.hpp"
#include <iostream>

Tree<TagElement> buildDOM(std::vector<Token> tokens) {
    
    // OUTPUT
    for (const auto &token : tokens) {
        std::cout << "TOKEN: " << token.data << "  " << (token.type == TokenType::TEXT ? "Text" : "Tag") << '\n';
    }

    return NULL;
}

void test() {
    std::cout << "Test your Treeeeeee!!!!!\n";

    TagElement t1 = TagElement(TAGNAME::INPUT);
    TagElement t2 = TagElement(TAGNAME::H1);

    std::cout << "t1: " << t1.toStr() << " " << t1.isSelfClosing() << '\n';
    std::cout << "t2: " << t2.toStr() << " " << t2.isSelfClosing() << '\n';

    Tree<int> expr;

    Node<int> n0(0);

    Node<int> n1(1);
    Node<int> n2(2);
    Node<int> n3(3);
    Node<int> n4(4);

    Node<int> n5(5);

    Node<int> n6(6);

    Node<int> n7(7);

    Node<int> n8(8);

    n0.addChild(&n1);
    n0.addChild(&n2);
    n0.addChild(&n3);
    n0.addChild(&n4);

    n1.addChild(&n5);
    n2.addChild(&n6);
    n3.addChild(&n7);
    n4.addChild(&n8);

    expr.root = &n0;

    expr.traverse();
}
