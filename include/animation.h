#ifndef ANIMATION_H
#define ANIMATION_H

#include <SDL2/SDL.h>
#include <vector>

class Animation {

  private:
    std::vector<SDL_Rect> frames;
    SDL_Texture *textureSheet = nullptr;
    double timeSinceLastFrame;
    unsigned int currentFrameIndex;
    float frameDuration;
    int frameWidth;
    int frameHeight;
    int framesCount;

  public:
    Animation();
    ~Animation();
    void init(SDL_Texture *textureSheet /* The set where all sprites and animations are.*/,
              int x /*The X position where sprite is.*/, int y /*The Y position where sprite is.*/,
              int frameWidth /*The X size of the sprite.*/, int frameHeight /*The Y size of the sprite.*/,
              int framesCount /*How many sprites in the animation.*/,
              float frameDuration /*How fast animation should work.*/);
    void update(double deltaTime);
    void render(SDL_Renderer *renderer, int x, int y, int w, int h, double angle = 0.0f,
                SDL_RendererFlip flip = SDL_FLIP_NONE);
};

#endif
