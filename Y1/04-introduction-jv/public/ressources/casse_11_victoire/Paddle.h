#pragma once

#include <SDL3/SDL.h>

const float PADDLE_WIDTH{ 125 };
const float PADDLE_HEIGHT{ 25 };
const float PADDLE_SPEED{ 8 };
const float PADDLE_Y{ 600 - PADDLE_HEIGHT };

class Paddle {
public:
    bool isLeftPressed{ false };
    bool isRightPressed{ false };

    void update();
    void draw(SDL_Renderer* renderer);

    SDL_FRect getRect() { return rect; }

private:
    SDL_FRect rect{ 400, PADDLE_Y, PADDLE_WIDTH, PADDLE_HEIGHT };
};
