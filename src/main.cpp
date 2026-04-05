// #include "../include/camera.h"
// #include "../include/map.h"
#include "../include/animation.h"
#include "../include/player.h"
#include "../include/renderer.h"
#include "../include/window.h"

const int MAP_SIZE_X = 7;
const int MAP_SIZE_Y = 12;
const int WORLD_TILE_SIZE = 32 * 5;

void drawMap(SDL_Renderer *renderer, SDL_Texture *tileTextures[3], int map[MAP_SIZE_X][MAP_SIZE_Y]) {
    SDL_Rect dst;

    for (size_t row = 0; row < MAP_SIZE_X; row++) {
        for (size_t col = 0; col < MAP_SIZE_Y; col++) {
            int tile = map[row][col];

            dst.x = col * WORLD_TILE_SIZE;
            dst.y = row * WORLD_TILE_SIZE;
            dst.w = WORLD_TILE_SIZE;
            dst.h = WORLD_TILE_SIZE;

            SDL_RenderCopy(renderer, tileTextures[tile], nullptr, &dst);
        }
    }
}

int map[MAP_SIZE_X][MAP_SIZE_Y] = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
                                   {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
                                   {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
                                   {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

int main() {

    Window window("Dulce: Level Seven");
    Renderer renderer(window.get());

    const int SCREEN_WIDTH = window.getDisplayWidth();
    const int SCREEN_HEIGHT = window.getDisplayHeight();
    std::cout << "Width: " << SCREEN_WIDTH << ", Height: " << SCREEN_HEIGHT << std::endl;

    Player player(renderer.get(), "sprites/character.png", SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f);

    SDL_Texture *fireText = IMG_LoadTexture(renderer.get(), "sprites/blue.png");
    SDL_Texture *wall = IMG_LoadTexture(renderer.get(), "sprites/wall.png");
    SDL_Texture *floor = IMG_LoadTexture(renderer.get(), "sprites/floor.png");

    SDL_Texture *tiles[2] = {wall, floor};

    Animation fire, star, star_1, STAR, fire_1, eye, acc, bullet;
    fire_1.init(fireText, 480, 480, 48, 96, 3, 0.08);
    // acc.init(fireText, 912, 96, 48, 48, 4, 0.1);
    // bullet.init(fireText, 480, 48, 48, 48, 3, 0.08);
    fire.init(fireText, 672, 96, 48, 48, 4, 0.07);
    star.init(fireText, 672, 144, 48, 48, 4, 0.5);
    star_1.init(fireText, 672, 144, 48, 48, 4, 0.3);
    // STAR.init(fireText, 912, 144, 48, 48, 4, 0.1);
    // eye.init(fireText, 1440, 240, 48, 48, 6, 0.09);

    SDL_Event e;

    Uint64 lastTicks = 0;

    bool quit = false;
    while (!quit) {

        Uint64 currentTicks = SDL_GetTicks();
        double deltaTime = (currentTicks - lastTicks) / 1000.0f;
        lastTicks = currentTicks;

        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                quit = true;
            }
            if (e.key.keysym.sym == SDLK_ESCAPE || e.key.keysym.sym == SDLK_q) {
                quit = true;
            }
        }

        player.handleInput();

        player.update(deltaTime);

        fire.update(deltaTime);
        fire_1.update(deltaTime);
        star.update(deltaTime);
        // STAR.update(deltaTime);
        star_1.update(deltaTime);
        // eye.update(deltaTime);
        // acc.update(deltaTime);
        // bullet.update(deltaTime);

        renderer.clear();

        drawMap(renderer.get(), tiles, map);
        fire.render(renderer.get(), 500, 500, 2 * 48, 2 * 48);
        fire_1.render(renderer.get(), 700, 700, 2 * 48, 2 * 96);
        // STAR.render(renderer.get(), 300, 300, 3 * 48, 3 * 48);
        // star.render(renderer.get(), 100, 250, 2 * 48, 2 * 48);
        star_1.render(renderer.get(), 700, 300, 2 * 48, 2 * 48);
        // star.render(renderer.get(), 950, 650, 2 * 48, 2 * 48);
        // star_1.render(renderer.get(), 1350, 660, 2 * 48, 2 * 48);
        star.render(renderer.get(), 1750, 500, 2 * 48, 2 * 48);
        star_1.render(renderer.get(), 1650, 270, 2 * 48, 2 * 48);
        // star.render(renderer.get(), 1450, 170, 2 * 48, 2 * 48);
        // eye.render(renderer.get(), 800, 500, 2 * 48, 2 * 48);
        // for (int i = 0; i < 5 * 128; i += 128) {
        //     acc.render(renderer.get(), 1300, 800 - i, 2 * 64, 2 * 64);
        // }
        // bullet.render(renderer.get(), 950, 500, 2 * 48, 2 * 48);

        player.render(renderer.get());
        renderer.present();
    }

    SDL_DestroyTexture(fireText);
    SDL_DestroyTexture(wall);
    SDL_DestroyTexture(floor);
    for (int i = 0; i < 2; i++) {
        SDL_DestroyTexture(tiles[i]);
    }

    return 0;
}
