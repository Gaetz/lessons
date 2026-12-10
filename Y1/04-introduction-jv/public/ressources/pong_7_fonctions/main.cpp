#include <SDL3/SDL.h>

void setup();
void handleInputs();
void update();
void draw();
void cleanup();

bool nonColliding(SDL_FRect a, SDL_FRect b);
bool colliding(SDL_FRect a, SDL_FRect b);

SDL_Window* window{ nullptr };
SDL_Renderer* renderer{ nullptr };
bool gameover{ false };
SDL_FRect leftPaddle{ 0, 300, 25, 100 };
SDL_FRect rightPaddle{ 775, 100, 25, 100 };
SDL_FRect ball{ 400, 300, 25, 25 };
float ballSpeedX{ -4 };
float ballSpeedY{ 2 };

int main() {
    setup();

    while (!gameover) {
        handleInputs();
        update();
        draw();
    }

    cleanup();
    return 0;
}

// Prépare SDL, la fenêtre et le renderer
void setup() {
    SDL_Init(SDL_INIT_VIDEO);
    window = SDL_CreateWindow("Pong", 800, 600, 0);
    renderer = SDL_CreateRenderer(window, nullptr);
    SDL_SetRenderVSync(renderer, 1);
}

// Lit le clavier et la fermeture de la fenêtre
void handleInputs() {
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
}

// Fait avancer le jeu d'une image
void update() {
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
}

// Dessine une image
void draw() {
    SDL_SetRenderDrawColor(renderer, 0, 0, 50, 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &leftPaddle);
    SDL_RenderFillRect(renderer, &rightPaddle);

    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_RenderFillRect(renderer, &ball);

    SDL_RenderPresent(renderer);
}

// Rend à SDL tout ce qu'on lui a demandé
void cleanup() {
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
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
