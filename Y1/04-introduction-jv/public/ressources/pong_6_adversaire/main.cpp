#include <SDL3/SDL.h>

bool nonColliding(SDL_FRect a, SDL_FRect b);
bool colliding(SDL_FRect a, SDL_FRect b);

int main() {
    // Préparer
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* window = SDL_CreateWindow("Pong", 800, 600, 0);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);
    SDL_SetRenderVSync(renderer, 1);

    bool gameover{ false };
    SDL_FRect leftPaddle{ 0, 300, 25, 100 };
    SDL_FRect rightPaddle{ 775, 100, 25, 100 };
    SDL_FRect ball{ 400, 300, 25, 25 };
    float ballSpeedX{ -4 };
    float ballSpeedY{ 2 };

    // La boucle de jeu
    while (!gameover) {
        // Les événements
        SDL_Event event{};
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                gameover = true;
            }
            if (event.type == SDL_EVENT_KEY_DOWN) {
                if (event.key.scancode == SDL_SCANCODE_UP) {
                    leftPaddle.y = leftPaddle.y - 20;
                }
                else if (event.key.scancode == SDL_SCANCODE_DOWN) {
                    leftPaddle.y = leftPaddle.y + 20;
                }
            }
        }

        // Mettre à jour : la balle
        ball.x = ball.x + ballSpeedX;
        ball.y = ball.y + ballSpeedY;

        // L'adversaire suit la balle
        if (rightPaddle.y < ball.y) {
            rightPaddle.y = rightPaddle.y + 1.5f;
        }
        else if (rightPaddle.y > ball.y) {
            rightPaddle.y = rightPaddle.y - 1.5f;
        }

        // Rebond en haut et en bas
        if (ball.y <= 0) {
            ballSpeedY = -ballSpeedY;
        }
        if (ball.y + ball.h >= 600) {
            ballSpeedY = -ballSpeedY;
        }

        // Rebond sur les raquettes
        if (colliding(leftPaddle, ball)) {
            ballSpeedX = -ballSpeedX * 1.1f;
            ball.x = leftPaddle.x + leftPaddle.w;
        }
        if (colliding(rightPaddle, ball)) {
            ballSpeedX = -ballSpeedX * 1.1f;
            ball.x = rightPaddle.x - ball.w;
        }

        // Dessiner
        SDL_SetRenderDrawColor(renderer, 0, 0, 50, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderFillRect(renderer, &leftPaddle);
        SDL_RenderFillRect(renderer, &rightPaddle);

        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        SDL_RenderFillRect(renderer, &ball);

        SDL_RenderPresent(renderer);
    }

    // Nettoyer
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}

// Vrai si les deux rectangles ne se touchent pas
bool nonColliding(SDL_FRect a, SDL_FRect b) {
    if (b.x > a.x + a.w) {          // b est à droite de a
        return true;
    }
    else if (b.x + b.w < a.x) {     // b est à gauche de a
        return true;
    }
    else if (b.y > a.y + a.h) {     // b est en dessous de a
        return true;
    }
    else if (b.y + b.h < a.y) {     // b est au-dessus de a
        return true;
    }
    else {
        return false;
    }
}

// Vrai si les deux rectangles se touchent
bool colliding(SDL_FRect a, SDL_FRect b) {
    return !nonColliding(a, b);
}
