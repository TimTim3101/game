#ifndef OBJECT_H
#define OBJECT_H

#include <SDL2/SDL.h>
#include <iostream>
#include <string>

class Object {
  protected:
    SDL_Texture *texture = nullptr;
    double posX, posY;
    SDL_Rect src;
    SDL_FRect dst;
    int tileSizeX;
    int tileSizeY;
    float scale;

  public:
    Object(SDL_Texture *texture, double posX, double posY, int tileSizeX, int tileSizeY, double scale) {
        this->texture = texture;
        this->posX = posX;
        this->posY = posY;
        this->tileSizeX = tileSizeX;
        this->tileSizeY = tileSizeY;
        this->scale = scale;

        src = {0, 0, tileSizeX, tileSizeY};
        dst.w = scale * src.w;
        dst.h = scale * src.h;
        dst.x = static_cast<int>(posX);
        dst.y = static_cast<int>(posY);
    }

    virtual ~Object() = default;

    virtual void render(SDL_Renderer *renderer) {
        if (!texture)
            return;
        dst.x = posX - dst.w / 2;
        dst.y = posY - dst.h / 2;
        SDL_RenderCopyF(renderer, texture, nullptr, &dst);
    };

    virtual void update(double deltaTime) = 0;
};

#endif
