#pragma once

#include "Sprite.h"

const float ACCELERATION{ 0.04f };
const float THRUST{ -0.08f };

class Lander : public Sprite {
public:
    bool engineOn{ false };

    void update();

private:
    float vy{ 0 };
};
