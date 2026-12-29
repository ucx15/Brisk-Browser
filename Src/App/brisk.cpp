#include <iostream>

#include "Engine/engine.hpp"


int main(int argc, char **argv) {
    std::cout << "This is Brisk Browser." << std::endl;

    Engine BriskEngine = Engine();
    return BriskEngine.doTheMagic(argc, argv);
}
