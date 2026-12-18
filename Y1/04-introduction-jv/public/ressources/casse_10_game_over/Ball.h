#pragma once

#include <SDL3/SDL.h>

const float BALL_SIZE{ 25 };
const float BALL_SPEED{ 4 };

class Ball {
public:
    void update();
    void draw(SDL_Renderer* renderer);

    SDL_FRect getRect() { return rect; }

    void bounceY(float newY);
    void reset(float newX, float newY);

private:
    SDL_FRect rect{ 400, 340, BALL_SIZE, BALL_SIZE };
    float speedX{ BALL_SPEED };
    float speedY{ BALL_SPEED };
};
