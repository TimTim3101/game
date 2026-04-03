#include "../include/player.h"
#include <SDL2/SDL_image.h>

Player::Player(SDL_Renderer *renderer, const std::string &texturePath, float startX, float startY)
    : Object(texture = nullptr, startX, startY, tileSizeX = 64, tileSizeY = 191, scale = 1.5f) {

    texture = IMG_LoadTexture(renderer, texturePath.c_str());
    if (!texture) {
        std::cerr << "Failed to load texture: " << SDL_GetError() << std::endl;
    }

    speed = 400.f;
    FPS = 0.1f;

    idleD.init(texture, 0, 0, tileSizeX, tileSizeY, 1, FPS);
    walkLeft.init(texture, 0, 384, tileSizeX, tileSizeY, 1, FPS);
    walkRight.init(texture, 0, 576, tileSizeX, tileSizeY, 1, FPS);
    walkDown.init(texture, 0, 0, tileSizeX, tileSizeY, 1, FPS);
    walkUp.init(texture, 0, 192, tileSizeX, tileSizeY, 1, FPS);
    currentAnimation = &idleD;
}

Player::~Player() {
    SDL_DestroyTexture(texture);
}

void Player::render(SDL_Renderer *renderer) {
    if (!currentAnimation)
        return;
    currentAnimation->render(renderer, dst.x, dst.y, scale * tileSizeX, scale * tileSizeY);
}

void Player::handleInput() {
    keyState = SDL_GetKeyboardState(nullptr);
    vx = 0, vy = 0;

    if (!currentAnimation)
        return;

    // default animation
    currentAnimation = &idleD;

    if (keyState[SDL_SCANCODE_W] || keyState[SDL_SCANCODE_UP]) {
        vy -= speed;
        currentAnimation = &walkUp;
    }
    if (keyState[SDL_SCANCODE_S] || keyState[SDL_SCANCODE_DOWN]) {
        vy += speed;
        currentAnimation = &walkDown;
    }
    if (keyState[SDL_SCANCODE_A] || keyState[SDL_SCANCODE_LEFT]) {
        vx -= speed;
        currentAnimation = &walkLeft;
    }
    if (keyState[SDL_SCANCODE_D] || keyState[SDL_SCANCODE_RIGHT]) {
        vx += speed;
        currentAnimation = &walkRight;
    }

    double length = sqrt(vx * vx + vy * vy);
    if (length != 0.0f) {
        vx /= length;
        vy /= length;
    }
}

void Player::update(double deltaTime) {
    posX += vx * deltaTime * speed;
    posY += vy * deltaTime * speed;

    dst.x = posX - dst.w / 2;
    dst.y = posY - dst.h / 2;

    if (!currentAnimation)
        return;

    currentAnimation->update(deltaTime);
}
