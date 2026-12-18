#include <SDL3/SDL.h>
#include <vector>
#include "Ball.h"
#include "Paddle.h"
#include "Brick.h"

void setup();
void inputs();
void update();
void draw();
void drawDashboard();
void clean();

void resetGame();
int brickIndex(int row, int column);
bool nonColliding(SDL_FRect a, SDL_FRect b);
bool colliding(SDL_FRect a, SDL_FRect b);

const int STARTING_LIVES{ 3 };

SDL_Window* window{ nullptr };
SDL_Renderer* renderer{ nullptr };
bool gameOver{ false };

Ball ball{};
Paddle paddle{};
std::vector<Brick> bricks;

int lives{ STARTING_LIVES };
int remainingBricks{ BRICK_COUNT };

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

// Prépare SDL, la fenêtre, le renderer et le mur de briques
void setup() {
    SDL_Init(SDL_INIT_VIDEO);
    window = SDL_CreateWindow("Casse-brique", 800, 600, 0);
    renderer = SDL_CreateRenderer(window, nullptr);
    SDL_SetRenderVSync(renderer, 1);

    for (int row = 0; row < BRICKS_ROWS; row++) {
        for (int column = 0; column < BRICKS_COLUMNS; column++) {
            Brick brick{};
            brick.setX(column * BRICK_WIDTH);
            brick.setY(row * BRICK_HEIGHT);
            bricks.push_back(brick);
        }
    }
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
            if (event.key.scancode == SDL_SCANCODE_LEFT) {
                paddle.isLeftPressed = true;
            }
            if (event.key.scancode == SDL_SCANCODE_RIGHT) {
                paddle.isRightPressed = true;
            }
            if (event.key.scancode == SDL_SCANCODE_R) {
                resetGame();
            }
        }
        else if (event.type == SDL_EVENT_KEY_UP) {
            if (event.key.scancode == SDL_SCANCODE_LEFT) {
                paddle.isLeftPressed = false;
            }
            if (event.key.scancode == SDL_SCANCODE_RIGHT) {
                paddle.isRightPressed = false;
            }
        }
    }
}

// Fait avancer le jeu d'une image
void update() {
    // La partie est finie : plus rien ne bouge
    if (lives <= 0 || remainingBricks <= 0) {
        return;
    }

    ball.update();
    paddle.update();

    SDL_FRect ballRect = ball.getRect();
    SDL_FRect paddleRect = paddle.getRect();

    // Collision balle-raquette
    if (colliding(paddleRect, ballRect)) {
        ball.bounceY(paddleRect.y - BALL_SIZE);
    }

    // Collision balle-brique : la brique sous le centre de la balle
    ballRect = ball.getRect();
    int column = static_cast<int>((ballRect.x + BALL_SIZE / 2) / BRICK_WIDTH);
    int row = static_cast<int>((ballRect.y + BALL_SIZE / 2) / BRICK_HEIGHT);
    int index = brickIndex(row, column);

    if (index >= 0 && index < BRICK_COUNT && !bricks[index].getDestroyed()) {
        SDL_FRect brickRect = bricks[index].getRect();
        bricks[index].setDestroyed(true);
        remainingBricks = remainingBricks - 1;

        // Replacer la balle du côté par lequel elle est arrivée
        if (ballRect.y < brickRect.y) {
            ball.bounceY(brickRect.y - BALL_SIZE);
        }
        else {
            ball.bounceY(brickRect.y + brickRect.h);
        }
    }

    // La balle est sortie par le bas
    if (ball.getRect().y > 600) {
        lives = lives - 1;
        ball.reset(paddleRect.x + PADDLE_WIDTH / 2 - BALL_SIZE / 2, PADDLE_Y - BALL_SIZE);
    }
}

// Dessine une image
void draw() {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    for (Brick brick : bricks) {
        brick.draw(renderer);
    }

    ball.draw(renderer);
    paddle.draw(renderer);
    drawDashboard();

    SDL_RenderPresent(renderer);
}

// Affiche les vies et le résultat de la partie
void drawDashboard() {
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_SetRenderScale(renderer, 2, 2);
    SDL_RenderDebugTextFormat(renderer, 10, 274, "Vies : %d", lives);

    if (lives <= 0) {
        SDL_RenderDebugText(renderer, 164, 140, "GAME OVER");
        SDL_RenderDebugText(renderer, 144, 155, "R pour rejouer");
    }
    else if (remainingBricks <= 0) {
        SDL_RenderDebugText(renderer, 168, 140, "VICTOIRE");
        SDL_RenderDebugText(renderer, 144, 155, "R pour rejouer");
    }

    SDL_SetRenderScale(renderer, 1, 1);
}

// Rend à SDL tout ce qu'on lui a demandé
void clean() {
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

// Commence une nouvelle partie
void resetGame() {
    lives = STARTING_LIVES;
    remainingBricks = BRICK_COUNT;

    for (int i = 0; i < BRICK_COUNT; i++) {
        bricks[i].setDestroyed(false);
    }

    SDL_FRect paddleRect = paddle.getRect();
    ball.reset(paddleRect.x + PADDLE_WIDTH / 2 - BALL_SIZE / 2, PADDLE_Y - BALL_SIZE);
}

// L'index dans le vecteur de la brique située à cette ligne et cette colonne
int brickIndex(int row, int column) {
    return row * BRICKS_COLUMNS + column;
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
