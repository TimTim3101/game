#ifndef WINDOW_H
#define WINDOW_H

#include <SDL2/SDL_image.h>
#include <iostream>
#include <string>

class Window {

  public:
    Window(const std::string &name);
    ~Window();
    SDL_Window *get() const;
    SDL_DisplayMode getDisplayMode() const;
    int getDisplayWidth() const;
    int getDisplayHeight() const;

  private:
    SDL_Window *window = nullptr;
    SDL_DisplayMode displayMode;
};

#endif
