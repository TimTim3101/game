#ifndef RENDERER_H
#define RENDERER_H

#include <SDL2/SDL.h>
#include <iostream>

class Renderer {
  private:
    SDL_Renderer *renderer = nullptr;

  public:
    Renderer(SDL_Window *window);
    ~Renderer();
    SDL_Renderer *get() const;
    void clear();
    void present();
};

#endif
