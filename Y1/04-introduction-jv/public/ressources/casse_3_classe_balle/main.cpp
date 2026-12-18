#include <SDL3/SDL.h>
#include "Ball.h"

void setup();
void inputs();
void update();
void draw();
void clean();

SDL_Window* window{ nullptr };
SDL_Renderer* renderer{ nullptr };
bool gameOver{ false };

Ball ball{};

int main() {
    setup();

    while (!gameOver) {
        inputs();
        update();
        draw();
    }

    clean();
    return 0;
}

// Prépare SDL, la fenêtre et le renderer
void setup() {
    SDL_Init(SDL_INIT_VIDEO);
    window = SDL_CreateWindow("Casse-brique", 800, 600, 0);
    renderer = SDL_CreateRenderer(window, nullptr);
    SDL_SetRenderVSync(renderer, 1);
}

// Lit le clavier et la fermeture de la fenêtre
void inputs() {
    SDL_Event event{};
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) {
            gameOver = true;
        }
        else if (event.type == SDL_EVENT_KEY_DOWN) {
            if (event.key.scancode == SDL_SCANCODE_ESCAPE) {
                gameOver = true;
            }
        }
    }
}

// Fait avancer le jeu d'une image
void update() {
    ball.update();
}

// Dessine une image
void draw() {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    ball.draw(renderer);

    SDL_RenderPresent(renderer);
}

// Rend à SDL tout ce qu'on lui a demandé
void clean() {
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}
