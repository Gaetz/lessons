#pragma once

#include "Sprite.h"

const float ACCELERATION{ 0.04f };
const float THRUST{ 0.08f };
const float ROTATION_SPEED{ 2 };
const float MAX_LANDING_SPEED{ 1 };
const float MAX_LANDING_ANGLE{ 10 };

class Lander : public Sprite {
public:
    bool engineOn{ false };
    bool turningLeft{ false };
    bool turningRight{ false };

    void load(SDL_Renderer* renderer);
    void update();
    void draw(SDL_Renderer* renderer) override;
    void clean() override;

    bool canLand();
    void reset();
    float getVy() { return vy; }

private:
    float vx{ 0 };
    float vy{ 0 };
    SDL_Texture* flameTexture{ nullptr };
};
