#include "../include/map.h"

Map::Map() : Object(texture, posX, posY, tileSIZE, 5) {
    this->scale = 5;
}

Map::~Map() = default;

void Map::drawMap(SDL_Renderer *renderer, SDL_Texture *tileTextures[], int map[MAP_SIZE_Y][MAP_SIZE_X]) {
    SDL_Rect dst;

    for (size_t row = 0; row < MAP_SIZE_Y; row++) {
        for (size_t col = 0; col < MAP_SIZE_X; col++) {
            int tile = map[row][col];

            dst.x = col * WORLD_TILE_SIZE;
            dst.y = row * WORLD_TILE_SIZE;
            dst.w = WORLD_TILE_SIZE;
            dst.h = WORLD_TILE_SIZE;

            SDL_RenderCopy(renderer, tileTextures[tile], nullptr, &dst);
        }
    }
}
