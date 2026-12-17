#include "Lander.h"
#include <cmath>

// Charge les deux images de la sonde : moteur éteint, moteur allumé
void Lander::load(SDL_Renderer* renderer) {
    Sprite::load(renderer, "probe.png");

    SDL_Surface* surface = SDL_LoadPNG("probe-flame.png");
    flameTexture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_DestroySurface(surface);
}

// Fait tourner, tomber et avancer la sonde
void Lander::update() {
    // Tourner
    if (turningLeft) {
        angle = angle - ROTATION_SPEED;
    }
    if (turningRight) {
        angle = angle + ROTATION_SPEED;
    }

    // Garder l'angle entre -180 et 180
    if (angle > 180) {
        angle = angle - 360;
    }
    if (angle < -180) {
        angle = angle + 360;
    }

    // Tomber, ou pousser si le moteur est allumé
    vy = vy + ACCELERATION;
    if (engineOn) {
        float radians = angle * SDL_PI_F / 180;
        vx = vx + THRUST * std::sin(radians);
        vy = vy - THRUST * std::cos(radians);
    }

    x = x + vx;
    y = y + vy;
}

// Dessine la sonde, avec la flamme si le moteur est allumé
void Lander::draw(SDL_Renderer* renderer) {
    if (engineOn) {
        SDL_FRect src{ 0, 0, w, h };
        SDL_FRect dst{ x, y, w, h };
        SDL_RenderTextureRotated(renderer, flameTexture, &src, &dst,
                                 angle, nullptr, SDL_FLIP_NONE);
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

// Vrai si la sonde est assez lente et assez droite pour se poser
bool Lander::canLand() {
    bool slow = vy < MAX_LANDING_SPEED;
    bool straight = angle > -MAX_LANDING_ANGLE && angle < MAX_LANDING_ANGLE;
    return slow && straight;
}

// Remet la sonde à son point de départ
void Lander::reset() {
    x = 370;
    y = 0;
    vx = 0;
    vy = 0;
    angle = 0;
}
