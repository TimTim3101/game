#ifndef PLAYER_H
#define PLAYER_H

#include "animation.h"
#include "object.h"
#include <SDL2/SDL.h>

enum ANIMATION {
    IDLE,
    WALK_L,
    WALK_R,
    WALK_U,
    WALK_D
};

class Player : public Object {
  private:
    Animation idleD;
    Animation walkR;
    Animation walkL;
    Animation walkU;
    Animation walkD;
    Animation walkUL;
    Animation walkUR;
    Animation walkDL;
    Animation walkDR;
    Animation *currentAnimation = nullptr;

    int tileSizeX;
    int tileSizeY;
    double FPS;
    double vx, vy;
    float scale;
    double speed;

    SDL_Texture *texture = nullptr;
    const Uint8 *keyState = nullptr;

  public:
    Player(SDL_Renderer *renderer, const std::string &texturePath, float posX, float posY);
    ~Player() override;

    void handleInput();
    void update(double deltaTime) override;
    void render(SDL_Renderer *renderer) override;
};

#endif
