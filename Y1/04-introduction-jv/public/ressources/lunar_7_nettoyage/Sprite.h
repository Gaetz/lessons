#pragma once

#include <SDL3/SDL.h>
#include <string>

class Sprite {
public:
    float x{ 0 };
    float y{ 0 };

    void load(SDL_Renderer* renderer, std::string path);
    virtual void draw(SDL_Renderer* renderer);
    virtual void clean();

protected:
    SDL_Texture* texture{ nullptr };
    float w{ 0 };
    float h{ 0 };
};
