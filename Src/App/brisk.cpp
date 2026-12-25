#include <iostream>

#include "HTML/html_parser.hpp"
#include "UI/renderer.hpp"

// #include "engine.hpp"


bool handleArgs(int argc, char **argv) {
    if (argc < 2) {
        // TODO: Add usage
        std::cerr << "NO File Provided\n";
        return false;
    }
    std::cout << *argv << "\n\n";
    return true;
}

int main(int argc, char **argv) {
    std::cout << "This is Brisk Browser." << std::endl;

    if (!handleArgs(argc, argv)) {
        return EXIT_FAILURE;
    }

    char *filename = argv[1];

    parseFile(filename);

    Renderer briskUI;
    briskUI.runPipeline();

    return EXIT_SUCCESS;
}
