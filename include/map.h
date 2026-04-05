#ifndef MAP_H
#define MAP_H

#include "object.h"
#include <SDL2/SDL.h>

enum tileSet {
    NONE = -1,
    FLOOR,
    WALL,
    SMT,
    ALL
};

class Map : public Object {
  private:
    const static int MAP_SIZE_X = 6;
    const static int MAP_SIZE_Y = 11;
    const int tileSIZE = 32;
    const int WORLD_TILE_SIZE = tileSIZE * 5; // 5 - scale
    SDL_Texture *texture = nullptr;
    // tileSet level[6][11] = {{WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, NONE},
    //                         {WALL, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, WALL, NONE},
    //                         {WALL, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, WALL, WALL},
    //                         {WALL, WALL, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, WALL},
    //                         {NONE, WALL, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, FLOOR, WALL},
    //                         {NONE, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL}};

    // SDL_Texture *floor_texture = IMG_LoadTexture(renderer.get(), "sprites/floor.png");
    // SDL_Texture *wall_texture = IMG_LoadTexture(renderer.get(), "sprites/wall.png");
    // SDL_Texture *smt_texture = IMG_LoadTexture(renderer.get(), "sprites/Sprite-0001.png");
    // SDL_Texture *textures[ALL] = {floor_texture, wall_texture, smt_texture};
    // SDL_DestroyTexture(wall_texture);
    // SDL_DestroyTexture(floor_texture);
    // SDL_DestroyTexture(smt_texture);

  public:
    Map();
    ~Map();
    void drawMap(SDL_Renderer *renderer, SDL_Texture *tileTextures[], int map[MAP_SIZE_Y][MAP_SIZE_X]);
};

#endif
