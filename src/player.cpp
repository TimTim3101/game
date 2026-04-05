#include "../include/player.h"
#include <SDL2/SDL_image.h>

Player::Player(SDL_Renderer *renderer, const std::string &texturePath, float startX, float startY)
    : Object(texture = nullptr, startX, startY, tileSizeX = 80, tileSizeY = 192, scale = 1.5f) {

    texture = IMG_LoadTexture(renderer, texturePath.c_str());
    if (!texture) {
        std::cerr << "Failed to load texture: " << SDL_GetError() << std::endl;
    }

    speed = 280.f;
    FPS = 0.4f;

    idleD.init(texture, 0, 0, tileSizeX, tileSizeY, 4, FPS);
    walkD.init(texture, 0, 0, tileSizeX, tileSizeY, 1, FPS);
    walkU.init(texture, 0, tileSizeY, tileSizeX, tileSizeY, 1, FPS);
    walkL.init(texture, 0, tileSizeY * 2, tileSizeX, tileSizeY, 1, FPS);
    walkR.init(texture, 0, tileSizeY * 3, tileSizeX, tileSizeY, 1, FPS);
    walkUL.init(texture, 0, tileSizeY * 4, tileSizeX, tileSizeY, 1, FPS);
    walkUR.init(texture, 0, tileSizeY * 5, tileSizeX, tileSizeY, 1, FPS);
    walkDL.init(texture, 0, tileSizeY * 6, tileSizeX, tileSizeY, 1, FPS);
    walkDR.init(texture, 0, tileSizeY * 7, tileSizeX, tileSizeY, 1, FPS);
    currentAnimation = &walkUR;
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

    currentAnimation = &idleD;

    if (keyState[SDL_SCANCODE_W] || keyState[SDL_SCANCODE_UP]) {
        vy -= speed;
        currentAnimation = &walkU;
    }

    if (keyState[SDL_SCANCODE_S] || keyState[SDL_SCANCODE_DOWN]) {
        vy += speed;
        currentAnimation = &walkD;
    }
    if (keyState[SDL_SCANCODE_A] || keyState[SDL_SCANCODE_LEFT]) {
        vx -= speed;
        currentAnimation = &walkL;
    }
    if (keyState[SDL_SCANCODE_D] || keyState[SDL_SCANCODE_RIGHT]) {
        vx += speed;
        currentAnimation = &walkR;
    }
    if ((keyState[SDL_SCANCODE_W] && keyState[SDL_SCANCODE_A]) ||
        (keyState[SDL_SCANCODE_UP] && keyState[SDL_SCANCODE_LEFT])) {
        currentAnimation = &walkUL;
    }
    if ((keyState[SDL_SCANCODE_W] && keyState[SDL_SCANCODE_D]) ||
        (keyState[SDL_SCANCODE_UP] && keyState[SDL_SCANCODE_RIGHT])) {
        currentAnimation = &walkUR;
    }
    if ((keyState[SDL_SCANCODE_S] && keyState[SDL_SCANCODE_A]) ||
        (keyState[SDL_SCANCODE_DOWN] && keyState[SDL_SCANCODE_LEFT])) {
        currentAnimation = &walkDL;
    }
    if ((keyState[SDL_SCANCODE_S] && keyState[SDL_SCANCODE_D]) ||
        (keyState[SDL_SCANCODE_DOWN] && keyState[SDL_SCANCODE_RIGHT])) {
        currentAnimation = &walkDR;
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
