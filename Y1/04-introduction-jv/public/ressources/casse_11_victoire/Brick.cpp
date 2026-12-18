#include "Brick.h"

// Dessine la brique, un peu plus petite que sa place
void Brick::draw(SDL_Renderer* renderer) {
    if (isDestroyed) {
        return;
    }

    SDL_FRect reducedRect = rect;
    reducedRect.w = reducedRect.w - BRICK_SEPARATOR;
    reducedRect.h = reducedRect.h - BRICK_SEPARATOR;

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &reducedRect);
}
