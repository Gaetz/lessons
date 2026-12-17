#pragma once

#include <SDL3/SDL.h>
#include <string>

class Sprite {
public:
    float x{ 0 };
    float y{ 0 };
    float angle{ 0 };       // en degrés, dans le sens des aiguilles d'une montre

    void load(SDL_Renderer* renderer, std::string path);
    virtual void draw(SDL_Renderer* renderer);
    virtual void clean();

    SDL_FRect getRect();

protected:
    SDL_Texture* texture{ nullptr };
    float w{ 0 };
    float h{ 0 };
};
