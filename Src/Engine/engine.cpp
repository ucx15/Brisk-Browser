#include <iostream>
#include <vector>

#include <Utils/utils.hpp>
#include "Engine/engine.hpp"

// #include "HTML/html_parser.hpp"
#include <HTML/tokenizer.hpp>
#include <HTML/tree_builder.hpp>


bool handleArgs(int argc, char **argv) {
    if (argc < 2) {
        // TODO: Add usage
        std::cerr << "NO File Provided\n";
        return false;
    }
    std::cout << *argv << "\n\n";
    return true;
}


// ------ Engine  Class ------

// Ctors and Dtors
Engine::Engine() {
    // BriskLayout = new Layout();
    // BriskUI = new Renderer();
}

Engine::~Engine() {}


// Methods
bool Engine::doTheMagic(int argc, char** argv) {
        if (!handleArgs(argc, argv)) {
        return EXIT_FAILURE;
    }

    char *filename = argv[1];

    uint64_t length;
    char *data;

    readFile(filename, &length, &data);

    std::vector<Token> tokens = tokenize(data, length);
    Tree<TagElement> DOM = buildDOM(tokens);

    // BiskLayout(DOM)

    // TODO: Implement a layout system
    // BriskUI->runPipeline(DOM);  // <- NOTE: this is curerntly doing work of layout
    // BriskUI.renderDOM(DOM);

    return 0;
}
