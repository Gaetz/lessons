#include "Sprite.h"

// Charge une image et retient sa taille
void Sprite::load(SDL_Renderer* renderer, std::string path) {
    SDL_Surface* surface = SDL_LoadPNG(path.c_str());
    texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_DestroySurface(surface);
    w = texture->w;
    h = texture->h;
}

// Dessine l'image à la position du sprite
void Sprite::draw(SDL_Renderer* renderer) {
    SDL_FRect src{ 0, 0, w, h };
    SDL_FRect dst{ x, y, w, h };
    SDL_RenderTextureRotated(renderer, texture, &src, &dst,
                             angle, nullptr, SDL_FLIP_NONE);
}

// Rend l'image à SDL
void Sprite::clean() {
    SDL_DestroyTexture(texture);
}

// Renvoie le rectangle occupé par le sprite
SDL_FRect Sprite::getRect() {
    SDL_FRect rect{ x, y, w, h };
    return rect;
}
