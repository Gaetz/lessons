#include <SDL3/SDL.h>
#include "Sprite.h"

void inputs();
void update();
void draw(SDL_Renderer* renderer);

const float ACCELERATION{ 0.04f };
const float THRUST{ -0.08f };

bool gameOver{ false };
bool keySpace{ false };

Sprite lander{};
float landerVY{ 0 };

int main() {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* window = SDL_CreateWindow("Lunar Lander", 800, 600, 0);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);
    SDL_SetRenderVSync(renderer, 1);

    lander.load(renderer, "probe.png");
    lander.x = 370;

    while (!gameOver) {
        inputs();
        update();
        draw(renderer);
    }

    lander.clean();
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
                keySpace = true;
            }
        }
        else if (event.type == SDL_EVENT_KEY_UP) {
            if (event.key.scancode == SDL_SCANCODE_SPACE) {
                keySpace = false;
            }
        }
    }
}

void update() {
    landerVY = landerVY + ACCELERATION;
    if (keySpace) {
        landerVY = landerVY + THRUST;
    }

    lander.y = lander.y + landerVY;
}

void draw(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    lander.draw(renderer);

    SDL_RenderPresent(renderer);
}
