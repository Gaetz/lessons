#pragma once

#include <SDL3/SDL.h>

const float BRICK_WIDTH{ 100 };
const float BRICK_HEIGHT{ 25 };
const float BRICK_SEPARATOR{ 2 };
const int BRICKS_COLUMNS{ 8 };
const int BRICKS_ROWS{ 6 };
const int BRICK_COUNT{ BRICKS_COLUMNS * BRICKS_ROWS };

class Brick {
public:
    void draw(SDL_Renderer* renderer);

    SDL_FRect getRect() { return rect; }

    bool getDestroyed() { return isDestroyed; }
    void setDestroyed(bool destroyed) { isDestroyed = destroyed; }

    void setX(float x) { rect.x = x; }
    void setY(float y) { rect.y = y; }

private:
    SDL_FRect rect{ 0, 0, BRICK_WIDTH, BRICK_HEIGHT };
    bool isDestroyed{ false };
};
