#include "Ball.h"

// Avance la balle et la fait rebondir sur les murs
void Ball::update() {
    rect.x = rect.x + speedX;
    rect.y = rect.y + speedY;

    // Mur de droite
    if (rect.x + rect.w > 800) {
        rect.x = 800 - rect.w;
        speedX = -speedX;
    }
    // Mur de gauche
    else if (rect.x < 0) {
        rect.x = 0;
        speedX = -speedX;
    }

    // Mur du haut
    if (rect.y < 0) {
        rect.y = 0;
        speedY = -speedY;
    }
}

// Dessine la balle
void Ball::draw(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &rect);
}

// Replace la balle et inverse sa vitesse verticale
void Ball::bounceY(float newY) {
    rect.y = newY;
    speedY = -speedY;
}

// Replace la balle et la relance vers le haut
void Ball::reset(float newX, float newY) {
    rect.x = newX;
    rect.y = newY;
    speedX = BALL_SPEED;
    speedY = -BALL_SPEED;
}
