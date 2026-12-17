#include "Lander.h"

// Charge les deux images de la sonde : moteur éteint, moteur allumé
void Lander::load(SDL_Renderer* renderer) {
    Sprite::load(renderer, "probe.png");

    SDL_Surface* surface = SDL_LoadPNG("probe-flame.png");
    flameTexture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_DestroySurface(surface);
}

// Fait tomber la sonde, ou la pousse si le moteur est allumé
void Lander::update() {
    vy = vy + ACCELERATION;
    if (engineOn) {
        vy = vy + THRUST;
    }

    y = y + vy;
}

// Dessine la sonde, avec la flamme si le moteur est allumé
void Lander::draw(SDL_Renderer* renderer) {
    if (engineOn) {
        SDL_FRect src{ 0, 0, w, h };
        SDL_FRect dst{ x, y, w, h };
        SDL_RenderTexture(renderer, flameTexture, &src, &dst);
    }
    else {
        Sprite::draw(renderer);
    }
}

// Rend les deux images à SDL
void Lander::clean() {
    SDL_DestroyTexture(flameTexture);
    Sprite::clean();
}
