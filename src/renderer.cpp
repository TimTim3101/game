#include "../include/renderer.h"

Renderer::Renderer(SDL_Window *window) {
    renderer = SDL_CreateRenderer(window, -1,
                                  SDL_RENDERER_TARGETTEXTURE | SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer) {
        std::cerr << "Failed to create renderer: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        SDL_Quit();
    }
}

Renderer::~Renderer() {
    SDL_DestroyRenderer(renderer);
}

SDL_Renderer *Renderer::get() const {
    return renderer;
}

void Renderer::clear() {
    SDL_RenderClear(renderer);
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
}

void Renderer::present() {
    SDL_RenderPresent(renderer);
}
