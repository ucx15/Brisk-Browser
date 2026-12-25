#include <chrono>
#include <iostream>

#include "UI/renderer.hpp"

using namespace std::chrono;

Renderer::Renderer() {
    isRunning = true;
    deltaTime = 0.0f;
    this->setup();
}

Renderer::~Renderer() {
    this->destroy();
}

void Renderer::handleEvents() {
    while (SDL_PollEvent(&SDLEvent)) {
        if (SDLEvent.type == SDL_EVENT_QUIT) {
            isRunning = false;
        }
    }
}

void Renderer::setup() {

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS)) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        exit(EXIT_FAILURE);
    }

    SDLWindow = SDL_CreateWindow("Brisk", 800, 600, 0);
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
        800, 600);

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

void Renderer::frame() {
    auto t_delta1 = high_resolution_clock::now();
    while (isRunning) {
        // Deltatime Calculation
        auto t_delta2 = high_resolution_clock::now();
        deltaTime = duration_cast<microseconds>(t_delta2 - t_delta1).count() / 1E6F;
        t_delta1 = high_resolution_clock::now();
        
        // Event Handling
        this->handleEvents();

        // std::cout << "dt: " << deltaTime << '\n';
    }
}

void Renderer::runPipeline() {
    // this->setup();
    this->frame();
    // this->destroy();
}