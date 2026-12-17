#include <SDL3/SDL.h>
#include <cstdlib>
#include <ctime>
#include <vector>
#include "Sprite.h"
#include "Lander.h"

void inputs();
void update();
void draw(SDL_Renderer* renderer);

bool gameOver{ false };

Lander lander{};
std::vector<Sprite> stars;
SDL_FRect base{ 0, 570, 120, 30 };

int main() {
    srand(static_cast<unsigned int>(time(0)));

    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* window = SDL_CreateWindow("Lunar Lander", 800, 600, 0);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);
    SDL_SetRenderVSync(renderer, 1);

    lander.load(renderer);
    lander.x = 370;

    base.x = rand() % 680;

    for (int i = 0; i < 10; i++) {
        Sprite star{};
        star.load(renderer, "star.png");
        star.x = rand() % 800;
        star.y = rand() % 400;
        stars.push_back(star);
    }

    while (!gameOver) {
        inputs();
        update();
        draw(renderer);
    }

    lander.clean();
    for (Sprite star : stars) {
        star.clean();
    }
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}

void inputs() {
    SDL_Event event{};
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) {
            gameOver = true;
        }
        else if (event.type == SDL_EVENT_KEY_DOWN) {
            if (event.key.scancode == SDL_SCANCODE_SPACE) {
                lander.engineOn = true;
            }
            if (event.key.scancode == SDL_SCANCODE_LEFT) {
                lander.turningLeft = true;
            }
            if (event.key.scancode == SDL_SCANCODE_RIGHT) {
                lander.turningRight = true;
            }
        }
        else if (event.type == SDL_EVENT_KEY_UP) {
            if (event.key.scancode == SDL_SCANCODE_SPACE) {
                lander.engineOn = false;
            }
            if (event.key.scancode == SDL_SCANCODE_LEFT) {
                lander.turningLeft = false;
            }
            if (event.key.scancode == SDL_SCANCODE_RIGHT) {
                lander.turningRight = false;
            }
        }
    }
}

void update() {
    lander.update();
}

void draw(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    for (Sprite star : stars) {
        star.draw(renderer);
    }

    SDL_SetRenderDrawColor(renderer, 150, 150, 150, 255);
    SDL_RenderFillRect(renderer, &base);

    lander.draw(renderer);

    SDL_RenderPresent(renderer);
}
