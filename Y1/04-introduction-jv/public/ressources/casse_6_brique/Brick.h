#pragma once

#include <SDL3/SDL.h>

const float BRICK_WIDTH{ 100 };
const float BRICK_HEIGHT{ 25 };

class Brick {
public:
    void draw(SDL_Renderer* renderer);

    SDL_FRect getRect() { return rect; }

    void setX(float x) { rect.x = x; }
    void setY(float y) { rect.y = y; }

private:
    SDL_FRect rect{ 0, 0, BRICK_WIDTH, BRICK_HEIGHT };
};
