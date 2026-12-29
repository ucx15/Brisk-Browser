#pragma once

#include "UI/renderer.hpp"


class Engine {

    // NOTE: Contains a Renderer, Layout, JS Engine

    //TODO:  Parse HTML
    //TODO:  Construct DOM
    //TODO:  Process CSS 
    //TODO:  Construct Layout
    //TODO:  Process JS
    //TODO:  Manage Event Loop
    //TODO:  Render 
    //TODO:  Update

    public:

    Renderer *BriskUI;

    Engine();
    ~Engine();

    bool doTheMagic(int argc, char **argv);

};
