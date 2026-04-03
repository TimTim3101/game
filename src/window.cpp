#include "../include/window.h"
#include <SDL2/SDL_video.h>

Window::Window(const std::string &name) {

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cout << "Failed to init SDL. SDL_Error: " << SDL_GetError() << std::endl;
        SDL_Quit();
    }

    if (SDL_GetDesktopDisplayMode(0, &displayMode) != 0) {
        std::cout << "Couldn't get desktop display mode. SDL_Error: " << SDL_GetError() << std::endl;
        SDL_Quit();
    }

    window =
        SDL_CreateWindow(name.c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, displayMode.w, displayMode.h,
                         SDL_WINDOW_SHOWN | SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_FULLSCREEN);

    SDL_ShowCursor(SDL_DISABLE);

    if (!window) {
        std::cerr << "Failed to create a window: " << SDL_GetError() << std::endl;
    }
}

SDL_Window *Window::get() const {
    return window;
}

SDL_DisplayMode Window::getDisplayMode() const {
    return displayMode;
}

int Window::getDisplayWidth() const {
    return getDisplayMode().w;
}

int Window::getDisplayHeight() const {
    return getDisplayMode().h;
}

Window::~Window() {
    if (window) {
        SDL_DestroyWindow(window);
    }
    SDL_QuitSubSystem(SDL_WINDOW_SHOWN | SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
    SDL_Quit();
}
