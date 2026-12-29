#include <chrono>
#include <iostream>

#include "UI/renderer.hpp"

using namespace std::chrono;

Renderer::Renderer() {
    isRunning = true;
    deltaTime = 0.0f;
    width = 800;
    height = 600;

    this->setup();
}

Renderer::~Renderer() {
    this->destroy();
}

void Renderer::setup() {

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS)) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        exit(EXIT_FAILURE);
    }

    SDLWindow = SDL_CreateWindow("Brisk", width, height, SDL_WINDOW_RESIZABLE);
    if (!SDLWindow) {
        SDL_Log("SDL_CreateWindow creation failed: %s", SDL_GetError());
        exit(EXIT_FAILURE);
    }

    SDLRenderer = SDL_CreateRenderer(SDLWindow, NULL);
    if (!SDLRenderer) {
        SDL_Log("SDL_CreateRenderer creation failed: %s", SDL_GetError());
        exit(EXIT_FAILURE);
    }

    SDLTexture = SDL_CreateTexture(
        SDLRenderer,
        SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING,
        width, height);

    if (!SDLTexture) {
        SDL_Log("SDL_CreateTexture failed: %s", SDL_GetError());
        exit(EXIT_FAILURE);
    }
}

void Renderer::destroy() {
    SDL_DestroyTexture(SDLTexture);
    SDL_DestroyRenderer(SDLRenderer);
    SDL_DestroyWindow(SDLWindow);
    SDL_Quit();
}

void Renderer::handleEvents() {
    while (SDL_PollEvent(&SDLEvent)) {

        switch (SDLEvent.type) {
        case SDL_EVENT_QUIT:
            isRunning = false;
            break;

        case SDL_EVENT_WINDOW_RESIZED:
            width = SDLEvent.window.data1;
            height = SDLEvent.window.data2;
            break;
        }
    }
}


void Renderer::frame() {
    auto t_delta1 = high_resolution_clock::now();
    while (isRunning) {
        // Deltatime Calculation
        auto t_delta2 = high_resolution_clock::now();
        deltaTime = duration_cast<microseconds>(t_delta2 - t_delta1).count() / 1E6F;
        t_delta1 = high_resolution_clock::now();

        // Event Handling
        this->handleEvents();

        // Clear screen with black
        SDL_SetRenderDrawColor(SDLRenderer, 0, 0, 0, 255);
        SDL_RenderClear(SDLRenderer);

        // Draw a blue rectangle
        SDL_FRect rect = {
            (width - 200.0f) / 2.0f,
            (height - 150.0f) / 2.0f,
            200.0f,
            150.0f};
    
        SDL_SetRenderDrawColor(SDLRenderer, 0, 0, 255, 255);
        SDL_RenderFillRect(SDLRenderer, &rect);

        // Display the frame
        SDL_RenderPresent(SDLRenderer);
        // std::cout << "dt: " << deltaTime << '\n';
    }
}

void Renderer::runPipeline(Tree<TagElement> DOM) {
    
    // this->setup();
    this->frame();
    // this->destroy();
}
