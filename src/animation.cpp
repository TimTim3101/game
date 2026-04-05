#include "../include/animation.h"

Animation::Animation() = default;

Animation::~Animation() = default;

void Animation::init(SDL_Texture *textureSheet, int x, int y, int frameWidth, int frameHeight, int framesCount,
                     float frameDuration) {
    this->textureSheet = textureSheet;
    this->frameWidth = frameWidth;
    this->frameHeight = frameHeight;
    this->framesCount = framesCount;
    this->frameDuration = frameDuration;

    frames.clear();
    currentFrameIndex = 0;
    timeSinceLastFrame = 0.0f;

    for (int i = 0; i < framesCount; i++) {
        SDL_Rect frame;
        frame.x = x + i * frameWidth;
        frame.y = y;
        frame.w = frameWidth;
        frame.h = frameHeight;
        frames.push_back(frame);
    }
}

void Animation::update(double deltaTime) {
    timeSinceLastFrame += deltaTime;
    if (framesCount <= 0)
        return;
    if (timeSinceLastFrame >= frameDuration) {
        currentFrameIndex = (currentFrameIndex + 1) % framesCount;
        timeSinceLastFrame -= frameDuration;
    }
}

void Animation::render(SDL_Renderer *renderer, int x, int y, int w, int h, double angle, SDL_RendererFlip flip) {
    currentFrameIndex %= frames.size();
    if (!textureSheet || frames.empty())
        return;
    SDL_Rect destionationRect = {x, y, w, h};
    SDL_RenderCopyEx(renderer, textureSheet, &frames[currentFrameIndex], &destionationRect, angle, NULL, flip);
}
