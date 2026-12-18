#include <SDL3/SDL.h>

void setup();
void inputs();
void update();
void draw();
void clean();

const float BALL_SIZE{ 25 };
const float BALL_SPEED{ 4 };

SDL_Window* window{ nullptr };
SDL_Renderer* renderer{ nullptr };
bool gameOver{ false };

SDL_FRect ball{ 400, 340, BALL_SIZE, BALL_SIZE };
float ballSpeedX{ BALL_SPEED };
float ballSpeedY{ BALL_SPEED };

int main() {
    setup();

    while (!gameOver) {
        inputs();
        update();
        draw();
    }

    clean();
    return 0;
}

// Prépare SDL, la fenêtre et le renderer
void setup() {
    SDL_Init(SDL_INIT_VIDEO);
    window = SDL_CreateWindow("Casse-brique", 800, 600, 0);
    renderer = SDL_CreateRenderer(window, nullptr);
    SDL_SetRenderVSync(renderer, 1);
}

// Lit le clavier et la fermeture de la fenêtre
void inputs() {
    SDL_Event event{};
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) {
            gameOver = true;
        }
        else if (event.type == SDL_EVENT_KEY_DOWN) {
            if (event.key.scancode == SDL_SCANCODE_ESCAPE) {
                gameOver = true;
            }
        }
    }
}

// Fait avancer le jeu d'une image
void update() {
    ball.x = ball.x + ballSpeedX;
    ball.y = ball.y + ballSpeedY;

    // Mur de droite
    if (ball.x + ball.w > 800) {
        ball.x = 800 - ball.w;
        ballSpeedX = -ballSpeedX;
    }
    // Mur de gauche
    else if (ball.x < 0) {
        ball.x = 0;
        ballSpeedX = -ballSpeedX;
    }

    // Mur du haut
    if (ball.y < 0) {
        ball.y = 0;
        ballSpeedY = -ballSpeedY;
    }
    // Mur du bas, provisoire
    else if (ball.y + ball.h > 600) {
        ball.y = 600 - ball.h;
        ballSpeedY = -ballSpeedY;
    }
}

// Dessine une image
void draw() {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &ball);

    SDL_RenderPresent(renderer);
}

// Rend à SDL tout ce qu'on lui a demandé
void clean() {
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}
