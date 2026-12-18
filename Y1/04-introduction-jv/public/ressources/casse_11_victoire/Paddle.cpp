#include "Paddle.h"

// Déplace la raquette sans la laisser sortir de l'écran
void Paddle::update() {
    if (isLeftPressed) {
        rect.x = rect.x - PADDLE_SPEED;
    }
    if (isRightPressed) {
        rect.x = rect.x + PADDLE_SPEED;
    }

    if (rect.x < 0) {
        rect.x = 0;
    }
    if (rect.x + rect.w > 800) {
        rect.x = 800 - rect.w;
    }
}

// Dessine la raquette
void Paddle::draw(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_RenderFillRect(renderer, &rect);
}
