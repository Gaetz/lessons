#include <SDL3/SDL.h>
#include <cstdlib>
#include <ctime>
#include <vector>
#include "Sprite.h"
#include "Lander.h"

void inputs();
void update();
void draw(SDL_Renderer* renderer);
void drawDashboard(SDL_Renderer* renderer);
void resetGame();

bool nonColliding(SDL_FRect a, SDL_FRect b);
bool colliding(SDL_FRect a, SDL_FRect b);

bool gameOver{ false };
bool landed{ false };
bool crashed{ false };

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
    resetGame();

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
            if (event.key.scancode == SDL_SCANCODE_R) {
                resetGame();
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
    // La partie est finie : plus rien ne bouge
    if (landed || crashed) {
        return;
    }

    lander.update();

    SDL_FRect rect = lander.getRect();
    if (colliding(base, rect)) {
        bool onBase = rect.x >= base.x && rect.x + rect.w <= base.x + base.w;
        if (onBase && lander.canLand()) {
            landed = true;
        }
        else {
            crashed = true;
        }
    }
    else if (rect.y + rect.h > 600) {
        crashed = true;
    }
}

void draw(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    for (Sprite star : stars) {
        star.draw(renderer);
    }

    if (landed) {
        SDL_SetRenderDrawColor(renderer, 0, 200, 0, 255);
    }
    else if (crashed) {
        SDL_SetRenderDrawColor(renderer, 200, 0, 0, 255);
    }
    else {
        SDL_SetRenderDrawColor(renderer, 150, 150, 150, 255);
    }
    SDL_RenderFillRect(renderer, &base);

    lander.draw(renderer);
    drawDashboard(renderer);

    SDL_RenderPresent(renderer);
}

// Affiche la vitesse, l'angle et le résultat
void drawDashboard(SDL_Renderer* renderer) {
    // Vert si la sonde peut se poser, rouge sinon
    if (lander.canLand()) {
        SDL_SetRenderDrawColor(renderer, 0, 200, 0, 255);
    }
    else {
        SDL_SetRenderDrawColor(renderer, 200, 0, 0, 255);
    }

    SDL_SetRenderScale(renderer, 2, 2);
    SDL_RenderDebugTextFormat(renderer, 10, 10, "Vitesse : %.1f", lander.getVy());
    SDL_RenderDebugTextFormat(renderer, 10, 25, "Angle   : %.0f", lander.angle);

    if (landed) {
        SDL_RenderDebugText(renderer, 110, 140, "Alunissage reussi ! (R)");
    }
    else if (crashed) {
        SDL_RenderDebugText(renderer, 160, 140, "Crash ! (R)");
    }
    SDL_SetRenderScale(renderer, 1, 1);
}

// Commence une nouvelle partie
void resetGame() {
    lander.reset();
    base.x = rand() % 680;
    landed = false;
    crashed = false;
}

// Vrai si les deux rectangles ne se touchent pas
bool nonColliding(SDL_FRect a, SDL_FRect b) {
    if (b.x > a.x + a.w) {          // b est à droite de a
        return true;
    }
    else if (b.x + b.w < a.x) {     // b est à gauche de a
        return true;
    }
    else if (b.y > a.y + a.h) {     // b est en dessous de a
        return true;
    }
    else if (b.y + b.h < a.y) {     // b est au-dessus de a
        return true;
    }
    else {
        return false;
    }
}

// Vrai si les deux rectangles se touchent
bool colliding(SDL_FRect a, SDL_FRect b) {
    return !nonColliding(a, b);
}
