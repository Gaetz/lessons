#pragma once

#include "Sprite.h"

const float ACCELERATION{ 0.04f };
const float THRUST{ -0.08f };

class Lander : public Sprite {
public:
    bool engineOn{ false };

    void load(SDL_Renderer* renderer);
    void update();
    void draw(SDL_Renderer* renderer) override;
    void clean() override;

private:
    float vy{ 0 };
    SDL_Texture* flameTexture{ nullptr };
};
