# Cours 05 — Casse-brique : une impression de déjà-vu

> **Avant** : [Pong](01-pong.md) pour SDL3, la boucle de jeu et la collision ; [De la `struct` à la classe](03-pokemon-classes.md) pour les classes ; [Lunar Lander](04-lunar-lander.md) pour le découpage `.h` / `.cpp`.
>
> **Comment travailler** : un nouveau projet *Application console*, avec SDL3 installé comme pour Pong (section 1 du cours 01). Les dossiers `casse_1_base` à `casse_12_optimisation` contiennent le code complet de chaque étape, pour comparer.
>
> **Essaie avant de lire.** Ce cours est un cours d'application : chaque étape commence par ce qu'il faut obtenir, souvent sous forme d'algorithme en commentaires. Prends le temps d'écrire ton code avant de regarder celui qui suit. Si tu bloques, ne cherche pas sur internet : prends une feuille, écris ce que tu veux faire, et découpe-le en étapes plus petites.

Casser un mur de briques avec une balle, sans la laisser tomber. Le premier jeu de ce genre, *Breakout*, date de 1976.

![Une partie en cours : le mur est entamé, la balle descend vers la raquette rouge, il reste trois vies](img/casse-12-partie.png)

Les règles semblent très différentes de celles du Pong. Pourtant, tu vas utiliser **les mêmes algorithmes** : une balle qui avance, des rebonds qui inversent une vitesse, un rectangle qui en touche un autre. Tu sais déjà programmer un casse-brique, tu ne le sais pas encore.

Comme pour tout jeu, on avance dans cet ordre :

1. **Afficher** les éléments de jeu
2. Les **interactions du joueur** avec ces éléments
3. Les **interactions des éléments entre eux**
4. Les **règles**
5. Les **finitions**
6. Les **tests** — pas à la fin : à chaque étape. Il est bien plus simple de réparer un petit morceau de code que de chercher dans un jeu entier.

## 1. Étape 1 — une base propre

Un casse-brique commence comme n'importe quel jeu : une fenêtre, une boucle, un nettoyage. C'est la dernière étape du Pong, recopiée.

```cpp
#include <SDL3/SDL.h>

void setup();
void inputs();
void update();
void draw();
void clean();

SDL_Window* window{ nullptr };
SDL_Renderer* renderer{ nullptr };
bool gameOver{ false };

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
}

// Dessine une image
void draw() {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    SDL_RenderPresent(renderer);
}

// Rend à SDL tout ce qu'on lui a demandé
void clean() {
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}
```

Une fenêtre noire de 800 sur 600 s'ouvre, Échap la ferme. `update()` est vide : c'est elle qu'on va remplir pendant tout le cours.

> **Piège** : dans `setup()`, n'écris pas `SDL_Window* window = ...`. Avec le type devant, tu crées une **deuxième** variable, locale à la fonction ; la variable globale resterait à `nullptr` et le dessin planterait. La variable est déjà déclarée en haut : ici, on ne fait que la remplir.

> **Essaie** : change le titre de la fenêtre, puis la couleur du fond. Trois des quatre nombres de `SDL_SetRenderDrawColor` t'intéressent : lesquels ?

## 2. Étape 2 — la balle rebondit

Comme dans le Pong : une balle qui apparaît, qui se déplace, et qui rebondit sur les bords. Tu l'as déjà écrit ; c'est le moment de vérifier que tu avais compris.

Avant de coder, une habitude à prendre tout de suite. Les nombres qui règlent le jeu — taille, vitesse, nombre de vies — s'appellent les **constantes d'équilibrage**. On les écrit en majuscules, tout en haut du fichier, et on ne les répète jamais ailleurs. Équilibrer le jeu, ce sera changer une ligne, pas chercher un 4 perdu au milieu du code.

```cpp
const float BALL_SIZE{ 25 };
const float BALL_SPEED{ 4 };
```

Puis la balle, sous `gameOver` :

```cpp
SDL_FRect ball{ 400, 340, BALL_SIZE, BALL_SIZE };
float ballSpeedX{ BALL_SPEED };
float ballSpeedY{ BALL_SPEED };
```

Dans `update()`, on avance, puis on regarde les murs. Rebondir, c'est deux choses : **replacer** la balle contre le mur, et **inverser** la vitesse correspondante.

```cpp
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
```

Et le dessin, dans `draw()`, entre `SDL_RenderClear` et `SDL_RenderPresent` :

```cpp
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &ball);
```

![Une balle blanche carrée dans une fenêtre noire](img/casse-2-balle.png)

Les murs de gauche et de droite sont reliés par un `else` : la balle ne peut pas toucher les deux dans la même image. Le mur du bas, lui, est **provisoire** : dans un vrai casse-brique, la balle qui passe en bas est perdue. On le garde tant que la raquette n'existe pas, pour que la balle reste visible.

> **Essaie** : mets `ballSpeedY` à 0 au départ. Que devient la trajectoire ? Puis `BALL_SPEED` à 1, et à 12. Le jeu est-il encore jouable ?

## 3. Étape 3 — la classe `Ball`

Le cours sur le Pong s'était terminé sur une gêne : la position de la balle est dans `ball`, mais sa vitesse est à côté, dans deux variables séparées. Trois variables pour une seule chose. Tu sais maintenant fabriquer la boîte qui manquait.

Comme pour `Sprite`, la classe prend ses deux fichiers. `Ball.h`, l'en-tête — le sommaire :

```cpp
#pragma once

#include <SDL3/SDL.h>

const float BALL_SIZE{ 25 };
const float BALL_SPEED{ 4 };

class Ball {
public:
    void update();
    void draw(SDL_Renderer* renderer);

private:
    SDL_FRect rect{ 400, 340, BALL_SIZE, BALL_SIZE };
    float speedX{ BALL_SPEED };
    float speedY{ BALL_SPEED };
};
```

Et `Ball.cpp`, le contenu — c'est le code de l'étape 2, qui a seulement changé de place :

```cpp
#include "Ball.h"

// Avance la balle et la fait rebondir sur les murs
void Ball::update() {
    rect.x = rect.x + speedX;
    rect.y = rect.y + speedY;

    // Mur de droite
    if (rect.x + rect.w > 800) {
        rect.x = 800 - rect.w;
        speedX = -speedX;
    }
    // Mur de gauche
    else if (rect.x < 0) {
        rect.x = 0;
        speedX = -speedX;
    }

    // Mur du haut
    if (rect.y < 0) {
        rect.y = 0;
        speedY = -speedY;
    }
    // Mur du bas, provisoire
    else if (rect.y + rect.h > 600) {
        rect.y = 600 - rect.h;
        speedY = -speedY;
    }
}

// Dessine la balle
void Ball::draw(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &rect);
}
```

Les constantes aussi ont déménagé : `BALL_SIZE` et `BALL_SPEED` concernent la balle, elles vivent dans `Ball.h`. Comme `main.cpp` inclut cet en-tête, elles y restent disponibles.

Dans `main.cpp`, ajoute `#include "Ball.h"`, remplace les trois variables globales par une seule :

```cpp
Ball ball{};
```

et le corps de `update()` et le dessin par deux lignes :

```cpp
    ball.update();
```

```cpp
    ball.draw(renderer);
```

Lance : rien n'a changé à l'écran. C'est le but. Le jeu a maintenant un objet `ball` qui sait tout faire tout seul, et `main.cpp` a maigri de vingt lignes.

> **Essaie** : écris `ball.rect.x = 0;` dans `update()` de `main.cpp`. Le compilateur refuse. Quel mot de `Ball.h` l'explique, et pourquoi est-ce une bonne nouvelle ?

## 4. Étape 4 — une raquette qui se déplace

Comme dans le Pong, mais horizontale, vers le bas de l'écran — pas forcément tout en bas. On la déplace avec les flèches gauche et droite, et elle ne doit pas sortir de l'écran.

`Paddle.h` :

```cpp
#pragma once

#include <SDL3/SDL.h>

const float PADDLE_WIDTH{ 125 };
const float PADDLE_HEIGHT{ 25 };
const float PADDLE_SPEED{ 8 };
const float PADDLE_Y{ 600 - PADDLE_HEIGHT };

class Paddle {
public:
    bool isLeftPressed{ false };
    bool isRightPressed{ false };

    void update();
    void draw(SDL_Renderer* renderer);

private:
    SDL_FRect rect{ 400, PADDLE_Y, PADDLE_WIDTH, PADDLE_HEIGHT };
};
```

`Paddle.cpp` :

```cpp
#include "Paddle.h"

// Déplace la raquette sans la laisser sortir de l'écran
void Paddle::update() {
    if (isLeftPressed) {
        rect.x = rect.x - PADDLE_SPEED;
    }
    if (isRightPressed) {
        rect.x = rect.x + PADDLE_SPEED;
    }

    if (rect.x < 0) {
        rect.x = 0;
    }
    if (rect.x + rect.w > 800) {
        rect.x = 800 - rect.w;
    }
}

// Dessine la raquette
void Paddle::draw(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_RenderFillRect(renderer, &rect);
}
```

Deux remarques sur cette classe.

`PADDLE_Y` se **calcule** à partir de `PADDLE_HEIGHT` : la raquette touche le bas de l'écran, quelle que soit sa hauteur. Un nombre qu'on peut calculer est un nombre qu'on n'aura pas à corriger.

`isLeftPressed` et `isRightPressed` sont **publics**, comme `x` et `y` du `Sprite`. Ce ne sont pas des réglages internes : ce sont deux interrupteurs que le jeu actionne de l'extérieur. La raquette ne lit pas le clavier, c'est le clavier qui lui parle.

Dans `main.cpp`, ajoute `#include "Paddle.h"`, l'objet `Paddle paddle{};`, l'appel `paddle.update();` et `paddle.draw(renderer);`. Reste le clavier, dans `inputs()` :

```cpp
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
        }
        else if (event.type == SDL_EVENT_KEY_UP) {
            if (event.key.scancode == SDL_SCANCODE_LEFT) {
                paddle.isLeftPressed = false;
            }
            if (event.key.scancode == SDL_SCANCODE_RIGHT) {
                paddle.isRightPressed = false;
            }
        }
```

![La balle en haut à droite, la raquette rouge en bas de l'écran](img/casse-4-raquette.png)

Dans le Pong, une pression de touche déplaçait la raquette de 20 d'un coup. Ici, on veut un mouvement continu tant que la touche reste enfoncée. SDL n'envoie pas d'événement « la touche est toujours enfoncée » : elle en envoie un à l'appui (`SDL_EVENT_KEY_DOWN`) et un au relâchement (`SDL_EVENT_KEY_UP`). On retient donc l'état dans un `bool`, exactement comme le moteur de la sonde.

> **Essaie** : garde la flèche gauche enfoncée et appuie en même temps sur la droite. Que fait la raquette, et pourquoi ? Puis enlève les quatre lignes qui empêchent de sortir de l'écran, et va voir ce qu'il y a dehors.

## 5. Étape 5 — la balle rebondit sur la raquette

L'algorithme est celui du Pong :

```cpp
    // Récupérer les rectangles de la balle et de la raquette
    // S'il y a intersection entre les deux
        // Replacer la balle juste au-dessus de la raquette
        // Inverser la vitesse verticale de la balle
```

Il te manque deux choses pour l'écrire : voir le rectangle de la balle depuis `main.cpp`, et lui demander de rebondir. Deux fonctions publiques suffisent. Dans `Ball.h` :

```cpp
    SDL_FRect getRect() { return rect; }

    void bounceY(float newY);
```

Dans `Ball.cpp` :

```cpp
// Replace la balle et inverse sa vitesse verticale
void Ball::bounceY(float newY) {
    rect.y = newY;
    speedY = -speedY;
}
```

`getRect()` renvoie une **copie** du rectangle : `main.cpp` peut le lire, pas le modifier. Pour modifier, il faut passer par une fonction de la classe, comme `bounceY`. Ajoute la même fonction `getRect()` à `Paddle`.

Recopie ensuite du Pong les deux fonctions de collision, en bas de `main.cpp`, sans oublier leurs prototypes en haut :

```cpp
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
```

L'algorithme devient, dans `update()` :

```cpp
    ball.update();
    paddle.update();

    SDL_FRect ballRect = ball.getRect();
    SDL_FRect paddleRect = paddle.getRect();

    // Collision balle-raquette
    if (colliding(paddleRect, ballRect)) {
        ball.bounceY(paddleRect.y - BALL_SIZE);
    }
```

`paddleRect.y - BALL_SIZE`, c'est « juste au-dessus de la raquette » : le haut de la raquette, moins la hauteur de la balle. Sans ce replacement, la balle inverserait bien sa vitesse, mais en repartant d'un point situé à l'intérieur de la raquette. C'est surtout à l'étape 8 que cela comptera : replacer la balle hors de la brique qu'elle vient de casser l'empêchera d'en casser une deuxième dans la foulée.

SDL sait aussi tester une intersection, avec `SDL_HasRectIntersectionFloat`. On garde nos deux fonctions : elles sont à nous, et on sait exactement ce qu'elles font.

Tu as maintenant de bonnes bases pour les contrôles. Tout le reste du jeu, c'est le mur.

> **Essaie** : la balle repart toujours avec le même angle, où qu'elle touche la raquette. Avec quelle variable de `Ball` pourrais-tu la faire repartir vers la gauche si elle touche le bord gauche de la raquette ? (C'est l'exercice 1.)

## 6. Étape 6 — afficher une brique

On pourrait utiliser un simple `SDL_FRect` pour une brique. Mais une brique n'est pas qu'un rectangle : il faudra savoir si elle est encore là. Autant lui faire une classe tout de suite — tu me fais confiance, on y reviendra à l'étape 8.

`Brick.h` :

```cpp
#pragma once

#include <SDL3/SDL.h>

const float BRICK_WIDTH{ 100 };
const float BRICK_HEIGHT{ 25 };

class Brick {
public:
    void draw(SDL_Renderer* renderer);

    SDL_FRect getRect() { return rect; }

    void setX(float x) { rect.x = x; }
    void setY(float y) { rect.y = y; }

private:
    SDL_FRect rect{ 0, 0, BRICK_WIDTH, BRICK_HEIGHT };
};
```

`Brick.cpp` :

```cpp
#include "Brick.h"

// Dessine la brique
void Brick::draw(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &rect);
}
```

Toutes les briques ont la même taille : elle est dans le rectangle dès sa création. Seule la position change d'une brique à l'autre, d'où les deux fonctions `setX` et `setY`. Une largeur de 100 et une hauteur de 25 seront pratiques pour la suite.

Dans `main.cpp` : `#include "Brick.h"`, un objet `Brick brick{};`, sa position à la fin de `setup()`, et son dessin dans `draw()` — avant la balle, pour que la balle passe par-dessus.

```cpp
    brick.setX(300);
    brick.setY(100);
```

![Une brique blanche isolée, la balle et la raquette](img/casse-6-brique.png)

> **Essaie** : ajoute une deuxième brique à côté de la première. Combien de lignes as-tu écrites ? Et pour quarante briques ?

## 7. Étape 7 — le mur

On veut 6 lignes de 8 briques, soit 48 briques. Quarante-huit variables et quarante-huit copier-coller : hors de question. Le copier-coller n'est presque jamais une bonne idée ; ici, c'est une boucle qu'il faut.

Les briques occupent les cases d'un tableau à double entrée. Chaque case a un numéro de **ligne** et un numéro de **colonne**, en comptant à partir de zéro. On remplit une ligne entière de gauche à droite, puis on passe à la ligne suivante : c'est exactement ce que font deux boucles `for` imbriquées, l'une dans l'autre.

```cpp
    // Pour chaque ligne, de 0 à BRICKS_ROWS - 1
        // Pour chaque colonne, de 0 à BRICKS_COLUMNS - 1
            // Créer une brique aux bonnes coordonnées
            // Ranger la brique dans le vecteur de briques
```

Les bonnes coordonnées se calculent : `y` vaut la ligne multipliée par la hauteur d'une brique, `x` vaut la colonne multipliée par sa largeur.

Ajoute les constantes dans `Brick.h` :

```cpp
const float BRICK_SEPARATOR{ 2 };
const int BRICKS_COLUMNS{ 8 };
const int BRICKS_ROWS{ 6 };
const int BRICK_COUNT{ BRICKS_COLUMNS * BRICKS_ROWS };
```

Dans `main.cpp`, `#include <vector>`, et la brique unique devient une liste :

```cpp
std::vector<Brick> bricks;
```

À la fin de `setup()` :

```cpp
    for (int row = 0; row < BRICKS_ROWS; row++) {
        for (int column = 0; column < BRICKS_COLUMNS; column++) {
            Brick brick{};
            brick.setX(column * BRICK_WIDTH);
            brick.setY(row * BRICK_HEIGHT);
            bricks.push_back(brick);
        }
    }
}
```

La brique est créée dans la boucle, remplie, puis **rangée** dans le vecteur par `push_back`. Au tour suivant, `Brick brick{};` en fabrique une neuve. Les briques se retrouvent dans le vecteur dans l'ordre où on les a créées : la ligne 0 de gauche à droite, puis la ligne 1, et ainsi de suite. Retiens cet ordre, il servira à l'étape 12.

Le dessin, dans `draw()` :

```cpp
    for (Brick brick : bricks) {
        brick.draw(renderer);
    }
```

Ici, `brick` est une **photocopie** de la brique rangée dans le vecteur. Pour dessiner, c'est sans importance : on ne fait que lire. On verra à l'étape suivante que ce n'est pas toujours sans conséquence.

Si tu t'arrêtes là, ton mur est parfait… au point d'être un bloc blanc. Les briques se touchent, parce que leur dessin occupe toute la place qui leur est allouée. Deux solutions : espacer les briques, ou dessiner chaque brique un peu plus petite que sa place. La seconde est bien plus simple — c'est à cela que sert `BRICK_SEPARATOR`. Dans `Brick.cpp` :

```cpp
// Dessine la brique, un peu plus petite que sa place
void Brick::draw(SDL_Renderer* renderer) {
    SDL_FRect reducedRect = rect;
    reducedRect.w = reducedRect.w - BRICK_SEPARATOR;
    reducedRect.h = reducedRect.h - BRICK_SEPARATOR;

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &reducedRect);
}
```

`SDL_FRect reducedRect = rect;` est une photocopie, elle aussi : on rétrécit la copie, et le vrai rectangle de la brique — celui qui servira aux collisions — garde sa taille.

![Un mur de six lignes de huit briques blanches séparées par de fins traits noirs](img/casse-7-mur.png)

> **Essaie** : mets `BRICK_SEPARATOR` à 10. Puis `BRICKS_COLUMNS` à 10 : pourquoi le mur dépasse-t-il de l'écran, et quelle autre constante faut-il changer pour le faire rentrer ?

## 8. Étape 8 — casser les briques

Ton mur est beau, mais la balle le traverse. Il lui manque une consistance. Pour chaque brique, on va tester si la balle la touche, et si oui, faire rebondir la balle et effacer la brique :

```cpp
    // Pour chaque brique
        // Si collision entre la brique et la balle
            // Inverser la vitesse de la balle
            // Effacer la brique
```

Comment efface-t-on une brique ? C'est ici que la classe `Brick` paie. On lui ajoute un `bool`, et la brique effacée ne se dessine plus. Dans `Brick.h` :

```cpp
    bool getDestroyed() { return isDestroyed; }
    void setDestroyed(bool destroyed) { isDestroyed = destroyed; }
```

```cpp
    bool isDestroyed{ false };
```

Et, tout en haut de `Brick::draw` :

```cpp
    if (isDestroyed) {
        return;
    }
```

Reste la boucle, dans `update()`, après la collision avec la raquette :

```cpp
    // Collision balle-brique
    for (int i = 0; i < BRICK_COUNT; i++) {
        if (bricks[i].getDestroyed()) {
            continue;
        }

        ballRect = ball.getRect();
        SDL_FRect brickRect = bricks[i].getRect();

        if (colliding(brickRect, ballRect)) {
            bricks[i].setDestroyed(true);

            // Replacer la balle du côté par lequel elle est arrivée
            if (ballRect.y < brickRect.y) {
                ball.bounceY(brickRect.y - BALL_SIZE);
            }
            else {
                ball.bounceY(brickRect.y + brickRect.h);
            }

            // Une seule brique par image
            break;
        }
    }
```

Trois choses sont à comprendre dans cette boucle.

### Pourquoi `bricks[i]` et pas `for (Brick brick : bricks)`

Parce qu'il faut **modifier** la brique. Tu connais le problème depuis le combat Pokémon : `for (Brick brick : bricks)` te donne une photocopie, et `brick.setDestroyed(true)` efface la photocopie. L'original, dans le vecteur, ne bouge pas, et la brique reste à l'écran.

`bricks[i]` ne fait pas de copie : c'est la brique du vecteur elle-même. Dès qu'on veut changer quelque chose dans une liste, on passe par l'index. (Il existe une autre écriture, avec un `&` dans le type, que tu rencontreras plus tard ; elle fait le même travail.)

### Pourquoi `continue`

Une brique effacée n'est plus dessinée, mais elle **existe encore** dans le vecteur, avec son rectangle. Sans précaution, la balle rebondirait contre le vide. `continue` veut dire « arrête ce tour de boucle ici et passe à l'élément suivant » : si la brique est déjà détruite, on ne teste même pas la collision.

### Pourquoi `break`

`break`, lui, sort complètement de la boucle. Si la balle touche deux briques dans la même image, elle inverserait sa vitesse deux fois — autant dire pas du tout — et traverserait le mur. Une brique par image, c'est plus simple et c'est suffisant.

Teste : la brique disparaît, la balle rebondit. Tu as un casse-brique jouable. Il te manque les règles du jeu.

> **Essaie** : enlève les trois lignes du `continue`. Joue, casse quelques briques, et regarde la trajectoire de la balle au-dessus des trous.

## 9. Étape 9 — trois vies

Le joueur dispose de trois vies. Il en perd une quand la balle touche le bas de l'écran.

D'abord, le mur du bas doit disparaître : supprime de `Ball::update` le `else if` du mur provisoire. La balle sort maintenant de l'écran par le bas, et il faut pouvoir la remettre en jeu. Dans `Ball.h` :

```cpp
    void reset(float newX, float newY);
```

Dans `Ball.cpp` :

```cpp
// Replace la balle et la relance vers le haut
void Ball::reset(float newX, float newY) {
    rect.x = newX;
    rect.y = newY;
    speedX = BALL_SPEED;
    speedY = -BALL_SPEED;
}
```

`speedY` reçoit **moins** `BALL_SPEED` : la balle repart vers le haut, c'est-à-dire vers les briques.

Dans `main.cpp`, une constante et une variable :

```cpp
const int STARTING_LIVES{ 3 };
```

```cpp
int lives{ STARTING_LIVES };
```

À la fin de `update()` :

```cpp
    // La balle est sortie par le bas
    if (ball.getRect().y > 600) {
        lives = lives - 1;
        ball.reset(paddleRect.x + PADDLE_WIDTH / 2 - BALL_SIZE / 2, PADDLE_Y - BALL_SIZE);
    }
```

Le calcul place la balle au milieu de la raquette : le bord gauche de la raquette, plus la moitié de sa largeur, moins la moitié de la balle.

Reste à afficher les vies. Comme pour le tableau de bord de la sonde, `SDL_RenderDebugTextFormat` écrit un texte avec un nombre dedans, et `SDL_SetRenderScale` grossit tout ce qui est dessiné — à l'échelle 2, les coordonnées sont deux fois plus petites.

```cpp
// Affiche les vies qui restent
void drawDashboard() {
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_SetRenderScale(renderer, 2, 2);
    SDL_RenderDebugTextFormat(renderer, 10, 274, "Vies : %d", lives);
    SDL_SetRenderScale(renderer, 1, 1);
}
```

N'oublie pas son prototype en haut, et son appel dans `draw()`, juste avant `SDL_RenderPresent`.

![Le mur entamé, la balle qui descend, et en bas à gauche « Vies : 1 »](img/casse-9-vies.png)

> **Essaie** : mets `STARTING_LIVES` à 1, et laisse la balle tomber deux fois. Que dit le tableau de bord ? Le jeu s'arrête-t-il ?

## 10. Étape 10 — Game Over

En l'état, les vies peuvent descendre à -1, -2… et le jeu continue. On considère que la partie est perdue dès que les vies tombent à zéro. Deux choses à faire : arrêter le jeu, et proposer de recommencer.

Arrêter le jeu tient en quatre lignes, tout en haut d'`update()` :

```cpp
void update() {
    // La partie est finie : plus rien ne bouge
    if (lives <= 0) {
        return;
    }
```

`return` dans une fonction `void` veut dire « on s'arrête là ». Plus rien ne bouge, mais `draw()` continue d'être appelée : l'image reste affichée.

Recommencer, c'est remettre le jeu dans son état de départ. Une fonction, en bas de `main.cpp` :

```cpp
// Commence une nouvelle partie
void resetGame() {
    lives = STARTING_LIVES;

    for (int i = 0; i < BRICK_COUNT; i++) {
        bricks[i].setDestroyed(false);
    }

    SDL_FRect paddleRect = paddle.getRect();
    ball.reset(paddleRect.x + PADDLE_WIDTH / 2 - BALL_SIZE / 2, PADDLE_Y - BALL_SIZE);
}
```

On ne recrée pas les briques : elles sont toujours dans le vecteur, il suffit de les rendre à nouveau visibles. Là encore, `bricks[i]` et pas une photocopie.

La touche R appelle cette fonction, dans `inputs()`, avec les autres touches :

```cpp
            if (event.key.scancode == SDL_SCANCODE_R) {
                resetGame();
            }
```

Et le message, dans `drawDashboard()`, entre l'affichage des vies et le retour à l'échelle 1 :

```cpp
    if (lives <= 0) {
        SDL_RenderDebugText(renderer, 164, 140, "GAME OVER");
        SDL_RenderDebugText(renderer, 144, 155, "R pour rejouer");
    }
```

![L'écran de fin : « GAME OVER », « R pour rejouer », et « Vies : 0 »](img/casse-10-game-over.png)

R relance la partie à tout moment, même en cours de jeu. C'est bien pratique pour tester.

> **Essaie** : enlève le `return` du début d'`update()`, et regarde le compteur de vies pendant dix secondes. C'est le bug qu'on vient de corriger.

## 11. Étape 11 — la victoire

Il manque encore une règle, et pas la moindre : gagner. Le joueur gagne quand il ne reste plus une seule brique.

On pourrait, à chaque brique détruite, parcourir tout le vecteur pour voir s'il en reste une. Ce serait correct, mais il y a plus simple et moins coûteux : compter. Une variable retient le nombre de briques encore debout, et on la diminue de 1 à chaque brique cassée.

```cpp
int remainingBricks{ BRICK_COUNT };
```

Dans la boucle de collision, juste après `setDestroyed(true)` :

```cpp
            remainingBricks = remainingBricks - 1;
```

Le jeu a maintenant **trois états** : perdu, gagné, en cours. Le test du début d'`update()` en tient compte :

```cpp
    // La partie est finie : plus rien ne bouge
    if (lives <= 0 || remainingBricks <= 0) {
        return;
    }
```

Et l'affichage choisit le bon message avec un `else if`, qui ne teste sa condition que si la première est fausse :

```cpp
    if (lives <= 0) {
        SDL_RenderDebugText(renderer, 164, 140, "GAME OVER");
        SDL_RenderDebugText(renderer, 144, 155, "R pour rejouer");
    }
    else if (remainingBricks <= 0) {
        SDL_RenderDebugText(renderer, 168, 140, "VICTOIRE");
        SDL_RenderDebugText(renderer, 144, 155, "R pour rejouer");
    }
```

Sans oublier, dans `resetGame()`, de remettre le compteur à son maximum :

```cpp
    remainingBricks = BRICK_COUNT;
```

Ton casse-brique est complet : un jouet (la balle, la raquette, les briques) et un jeu (les vies, la défaite, la victoire).

> **Essaie** : mets `BRICKS_ROWS` à 1 le temps d'une partie, pour voir l'écran de victoire sans y passer trois minutes.

## 12. Étape 12 — le découpage de l'espace

Ton jeu est fini. On va maintenant parler d'**optimisation** : améliorer un code pour qu'il demande moins de calculs à l'ordinateur.

L'optimisation a un statut ambigu. Elle est essentielle — c'est elle qui permet des décors plus beaux et des adversaires plus intelligents — et dangereuse : elle prend du temps, et donne souvent un code moins clair et plus difficile à modifier ensuite. D'où la phrase qu'on répète dans le métier : *premature optimization is the root of all evil*, l'optimisation prématurée est à l'origine du mal ici-bas. Fais d'abord marcher ton jeu. Optimise à la fin, si c'est nécessaire.

Ici, ce n'est pas nécessaire : n'importe quelle machine fait tourner 48 briques sans sourciller. Mais une des étapes que tu as écrites contient un raisonnement maladroit, qu'il serait dommage de garder comme habitude. Relis ton code : lequel ?

C'est la collision balle-briques. À **chaque image**, tu parcours toute la liste des briques et tu testes si chacune touche la balle : 48 tests par image, 2880 par seconde. Avec quelques dizaines de milliers de briques et quelques centaines de balles — ou, ce qui revient au même, des maisons et des personnages dans un monde en 3D — le temps de calcul dépasserait largement le soixantième de seconde, et le jeu deviendrait saccadé.

### Changer de point de vue

Pour l'instant, tu pars des briques et tu demandes à chacune « est-ce que la balle est sur toi ? ». Fais l'inverse : pars de la balle, et demande « sur quelle brique suis-je ? ».

Exprimer la position de la balle **en nombre de briques**, c'est diviser : sa colonne est son `x` divisé par la largeur d'une brique, sa ligne est son `y` divisé par la hauteur d'une brique. Si la balle est en (360, 60) et qu'une brique mesure 100 sur 25 :

```
colonne = 360 / 100 = 3
ligne   =  60 /  25 = 2
```

La balle est donc sur la brique de la ligne 2 et de la colonne 3.

Ce sont des **divisions entières** : celles que tu posais à l'école primaire, où l'on garde le quotient et où l'on jette le reste. En C++, une division entre deux `int` se comporte ainsi toute seule ; ici nos positions sont des `float`, il faut donc convertir le résultat avec `static_cast<int>`.

### Retrouver la brique

On a une ligne et une colonne, mais le vecteur, lui, range les briques les unes derrière les autres. Il faut traduire. Souviens-toi de l'ordre de création : ligne 0 de gauche à droite, puis ligne 1, etc. La brique tout à gauche de la ligne 2 porte donc l'index 16, parce que deux lignes complètes de 8 briques la précèdent. Et pour aller à la colonne 3 de cette ligne, on avance de 3 : index 19.

| Ligne | Index de la 1ʳᵉ brique | Calcul |
|---|---|---|
| 0 | 0 | 0 × 8 |
| 1 | 8 | 1 × 8 |
| 2 | 16 | 2 × 8 |

La formule tient en une ligne :

```cpp
// L'index dans le vecteur de la brique située à cette ligne et cette colonne
int brickIndex(int row, int column) {
    return row * BRICKS_COLUMNS + column;
}
```

### Le nouvel algorithme

```cpp
    // Traduire la position de la balle en coordonnées briques
    // Récupérer l'index de la brique située à ces coordonnées
    // Si l'index existe et si la brique n'est pas détruite
        // Inverser la vitesse de la balle
        // Détruire la brique
        // Diminuer le nombre de briques restantes
```

Remplace toute la boucle `for` de l'étape 8 par :

```cpp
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
```

Le `break` a disparu : on ne teste plus qu'une seule brique, impossible d'en casser deux. Et le `continue` aussi : il ne reste qu'une condition à vérifier.

Le test `index < BRICK_COUNT` n'est pas une précaution de confort. La balle passe l'essentiel de son temps **sous** le mur : à `y = 400`, sa ligne vaut 16, et l'index calculé dépasse largement le nombre de briques. Sans ce test, le programme irait lire une case qui n'existe pas dans le vecteur — et là, tout peut arriver.

### Un dernier détail

Tu as remarqué le `+ BALL_SIZE / 2`. Les coordonnées d'un rectangle, c'est son coin **en haut à gauche** : sans correction, la collision se calculerait à partir de ce coin, ce qui donne des comportements étranges quand la balle arrive entre deux briques. On ajoute la moitié de sa taille pour raisonner sur son **centre**. C'est plus naturel, et ça ne coûte rien.

> **Piège** : le test sur `index` suffit ici parce que la balle ne sort jamais de l'écran par les côtés — sa colonne vaut donc toujours entre 0 et 7. Si elle pouvait atteindre `x = 800`, sa colonne vaudrait 8, et `row * 8 + 8` désignerait… la première brique de la ligne suivante. Une position à droite casserait une brique à gauche. Quand on traduit des coordonnées en index, on vérifie la ligne **et** la colonne.

> **Essaie** : affiche la ligne et la colonne de la balle dans le tableau de bord, avec `SDL_RenderDebugTextFormat(renderer, 10, 285, "Brique : %d, %d", row, column);` — en pensant à rendre ces deux variables visibles depuis `drawDashboard()`. Regarde-les changer pendant que la balle traverse l'écran.

### Ce que tu viens de faire

Découper l'espace de jeu en morceaux — ici, des morceaux de la taille d'une brique — pour ne s'intéresser qu'à un seul d'entre eux, c'est une technique fondamentale du jeu vidéo. Elle porte un nom : **découpage de l'espace**, *Space Partition* en anglais. Dans des versions plus savantes, elle fait tenir de très grands mondes, aide les IA à se repérer, et gère les déplacements de centaines d'unités à la fois.

Tu l'as implémentée dans un jeu de 1976, avec huit colonnes et six lignes. C'est le même raisonnement.

## Exercices

1. **Viser** — la balle repart toujours avec le même angle. Change sa vitesse horizontale selon l'endroit touché : vers la gauche si elle tape le bord gauche de la raquette, vers la droite si elle tape le bord droit. Il te faudra une nouvelle fonction dans `Ball`, et le centre de la raquette.

2. **Un mur en couleurs** — donne une couleur par ligne de briques. Ajoute trois cases à `Brick` (`r`, `g`, `b`) et une fonction pour les remplir, puis sers-t'en dans la boucle de création. Que se passe-t-il si tu les mets publiques, comme `x` et `y` du `Sprite` ?

3. **Le score** — un point par brique cassée, affiché à côté des vies. Où faut-il le remettre à zéro ?

4. **Des briques solides** — certaines briques demandent deux coups. Une case `hits` dans `Brick`, un dessin plus sombre tant qu'elle n'a pas été touchée, et une ligne sur deux en briques solides. Attention : `remainingBricks` ne doit diminuer qu'à la destruction.

5. **Descendre le mur** — le mur colle au haut de l'écran. Décale-le de 100 pixels vers le bas avec une constante `BRICKS_TOP`. Deux endroits sont à changer : la création des briques, et le calcul de la ligne à l'étape 12. Lequel as-tu oublié ?

6. **Q et D** — remplace les flèches par les touches Q et D (`SDL_SCANCODE_Q`, `SDL_SCANCODE_D`). Essaie sur un clavier AZERTY et sur un QWERTY : que constates-tu ? Cherche `SDL_GetKeyFromScancode` dans la documentation de SDL.

7. **La balle s'emballe** — toutes les huit briques cassées, augmente la vitesse de la balle de 10 %. À partir de quelle vitesse le jeu devient-il injouable ? À partir de quelle vitesse la balle traverse-t-elle la raquette, et pourquoi ?

8. **Un deuxième niveau** *(plus costaud)* — quand toutes les briques sont cassées, au lieu de la victoire, reconstruis le mur avec une vie en plus et une balle plus rapide. Compte les niveaux et affiche-les.

## Ce qu'il faut retenir

- Un nouveau jeu, ce sont presque toujours **des algorithmes déjà connus**, assemblés autrement. Avance par étapes : afficher, faire interagir le joueur, faire interagir les éléments, poser les règles, finir — et tester à chaque fois.
- Quand tu bloques, **décompose**. Écris ce que tu veux faire sur une feuille, découpe-le en étapes plus petites, jusqu'à ce que chaque étape se traduise en une ou deux lignes.
- Les **constantes d'équilibrage** en majuscules, en haut du fichier : équilibrer un jeu, c'est changer un nombre, pas chasser un chiffre dans tout le code.
- Deux **boucles `for` imbriquées** remplissent un tableau à double entrée : la première parcourt les lignes, la seconde les colonnes.
- Un `vector` range les objets **dans l'ordre où on les crée**. Cet ordre permet de retrouver n'importe quel élément : `index = ligne * nombreDeColonnes + colonne`.
- Pour **modifier** un élément d'un vecteur, il faut y accéder par son index : `bricks[i]`. Une boucle `for (Brick brick : bricks)` n'en donne qu'une photocopie — parfait pour dessiner, inutile pour détruire.
- `continue` passe à l'élément suivant, `break` sort de la boucle.
- Effacer un objet, ce n'est pas toujours le supprimer : un `bool` suffit souvent, et évite de toucher à la liste pendant qu'on la parcourt.
- Un jeu a des **états** — en cours, perdu, gagné. Un `return` en haut d'`update()` suffit à tout figer, pendant que `draw()` continue d'afficher.
- **Découper l'espace** : plutôt que de tester tout le monde contre tout le monde, demande à un objet dans quelle case il se trouve, et ne regarde que cette case.
- L'optimisation vient **à la fin**. Un jeu qui marche lentement vaut mieux qu'un jeu rapide qui n'existe pas.

Il manque une finition à ce jeu, et c'est celle qui changerait le plus sa saveur : le **son**. Un rebond sec sur la raquette, un éclat de brique, une note descendante quand la balle est perdue. SDL sait faire tout cela, mais c'est un autre cours — et une bonne raison de continuer.
