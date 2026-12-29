#pragma once

#include "SDL3/SDL.h"
#include "HTML/tree_builder.hpp"


void handleEvents();
void setup_renderer();

class Renderer {
public:
    Renderer();
    ~Renderer();

private:
    bool isRunning;
    float deltaTime;  // in microseconds

    SDL_Event SDLEvent;
    SDL_Window *SDLWindow;
    SDL_Renderer *SDLRenderer;
    SDL_Texture *SDLTexture;

    int width;
    int height;

    void setup();
    void destroy();

    void handleEvents();
    void frame();

public:
    void runPipeline(Tree<TagElement>);
};
