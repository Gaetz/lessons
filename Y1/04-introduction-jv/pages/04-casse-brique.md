---
layout: section
breadcrumb: 4 — Casse-brique
---

# Casse-brique

Tu sais déjà le programmer, en douze étapes

<!--
Chapitre d'application : presque rien de nouveau en C++. Trois classes sœurs,
aucun héritage, et une seule idée neuve à la fin — le découpage de l'espace.
Les étapes suivent le chapitre « Application : casse-brique » du Codex Ludorum.
-->

---
layout: split
breadcrumb: 4 — Casse-brique
---

# Casser un mur, sans perdre la balle

<div class="mt-4 text-base">

- Les bords **haut**, **gauche** et **droite** sont des murs
- En bas, il n'y a que la **raquette** — et trois vies
- Toutes les briques cassées : gagné

</div>

<div v-click class="mt-5 text-base">

Les règles changent, les **algorithmes** sont ceux du Pong : une position, une vitesse, un rectangle qui en touche un autre.

</div>

::right::

<div>
<ZoomImage src="/ressources/cours/img/casse-12-partie.png" alt="Une partie en cours : le mur est entamé, la balle descend vers la raquette rouge, il reste trois vies" class="w-full object-contain" />
</div>

<p class="ndp-credit">📄 <a href="/ressources/cours/05-casse-brique.md" download>le cours (md)</a> · <a href="/ressources/cours/pdf/05-casse-brique.pdf" download>PDF</a></p>

<!--
Faire jouer une partie avant de commencer (casse_12_optimisation), et perdre.
Demander ce qui existe à l'écran : une balle, une raquette, des briques.
Lesquels ressemblent à quelque chose de déjà écrit ? La balle et la raquette
sont du Pong tourné d'un quart de tour. Reste les briques.
-->

---
layout: default
breadcrumb: 4 — Casse-brique
---

# Comment on fabrique un jeu

<div class="mt-6 text-base">

<v-clicks>

1. **Afficher** les éléments de jeu
2. Les **interactions du joueur** avec ces éléments
3. Les **interactions des éléments** entre eux
4. Les **règles**
5. Les **finitions**
6. Les **tests** — à chaque étape, jamais seulement à la fin

</v-clicks>

</div>

<div v-click class="mt-8 text-sm op-75">
Bloqué ? Pas de recherche sur internet : une feuille, un crayon, et on découpe en étapes plus petites.
</div>

<!--
C'est l'ordre des douze étapes : 1 à 7 affichent et font bouger, 8 fait
interagir, 9 à 11 posent les règles, 12 est une finition.
Insister sur le point 6 : on lance le programme à chaque étape. Réparer dix
lignes est simple, réparer un jeu entier ne l'est pas.
Le blocage fait partie du travail. Décomposer est la seule technique qui
marche à tous les coups.
-->

---
layout: split
breadcrumb: 4 — Casse-brique / Étape 1
---

# Étape 1 — une base propre

<div class="mt-4 text-base">

Rien de neuf : c'est la **dernière étape du Pong**, recopiée.

</div>

<div v-click class="mt-5 text-base">

**Préparer**, **boucler**, **nettoyer** : tous les jeux ont ces trois temps.

</div>

<div v-click class="mt-5 text-base">

`update()` est vide. C'est elle qu'on remplit pendant tout le cours.

</div>

::right::

```cpp
void setup();
void inputs();
void update();
void draw();
void clean();

SDL_Window* window{ nullptr };
SDL_Renderer* renderer{ nullptr };
bool gameOver{ false };
```

```cpp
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
```

<!--
Projet Application console, SDL3 installé comme pour Pong (section 1 du
cours 01). Faire ouvrir le main.cpp du Pong côte à côte : c'est le même.
-->

---
layout: split
breadcrumb: 4 — Casse-brique / Étape 1
---

# Les cinq fonctions

<div class="mt-4 text-base">

**Piège** : dans `setup()`, n'écris pas `SDL_Window* window = ...`. Avec le type devant, tu crées une **deuxième** variable, locale ; la globale resterait vide.

</div>

<div class="essai">

**Essaie** : change le titre de la fenêtre, puis la couleur du fond. Trois des quatre nombres de `SDL_SetRenderDrawColor` t'intéressent : lesquels ?

</div>

::right::

```cpp
void setup() {
    SDL_Init(SDL_INIT_VIDEO);
    window = SDL_CreateWindow("Casse-brique", 800, 600, 0);
    renderer = SDL_CreateRenderer(window, nullptr);
    SDL_SetRenderVSync(renderer, 1);
}
```

```cpp
void draw() {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    SDL_RenderPresent(renderer);
}
```

<p class="ndp-credit">📄 <a href="/ressources/casse_1_base/main.cpp" download>main.cpp de l'étape 1</a></p>

<!--
inputs() et clean() sont ceux du Pong, avec Échap qui met gameOver à true.
Essaie : les trois premiers, rouge vert bleu. Le quatrième est l'opacité.
La synchronisation verticale cale la boucle sur l'écran : sans elle, les
vitesses des étapes suivantes ne veulent plus rien dire.
-->

---
layout: split
breadcrumb: 4 — Casse-brique / Étape 2
---

# Étape 2 — les constantes d'équilibrage

<div class="mt-4 text-base">

Les nombres qui **règlent** le jeu : taille, vitesse, nombre de vies.

</div>

<div v-click class="mt-5 text-base">

- En **majuscules**, tout en haut du fichier
- Jamais répétés ailleurs dans le code

</div>

<div v-click class="mt-5 text-base">

Équilibrer un jeu, c'est alors changer **une ligne** — pas chercher un 4 perdu au milieu de deux cents.

</div>

::right::

```cpp
const float BALL_SIZE{ 25 };
const float BALL_SPEED{ 4 };
```

```cpp
SDL_FRect ball{ 400, 340, BALL_SIZE, BALL_SIZE };
float ballSpeedX{ BALL_SPEED };
float ballSpeedY{ BALL_SPEED };
```

<!--
Prendre de l'avance sur l'étape des finitions : les constantes coûtent une
minute maintenant, et font gagner une heure d'équilibrage.
La balle part vers le bas et vers la droite : le joueur devra bouger.
-->

---
layout: split
breadcrumb: 4 — Casse-brique / Étape 2
---

# Rebondir : replacer, puis inverser

<div class="mt-4 text-base">

Deux gestes à chaque mur :

1. **replacer** la balle contre le mur
2. **inverser** la vitesse concernée

</div>

<div v-click class="mt-5 text-base">

Le mur du bas est **provisoire** : il disparaîtra à l'étape 9, quand la balle perdue coûtera une vie.

</div>

<div class="essai">

**Essaie** : mets `ballSpeedY` à 0 au départ. Que devient la trajectoire ?

</div>

::right::

```cpp {1-2|4-8|9-13|15-19|20-24|all}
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
```

<p class="ndp-credit">📄 <a href="/ressources/casse_2_balle/main.cpp" download>main.cpp de l'étape 2</a></p>

<!--
Gauche et droite sont reliées par un else : la balle ne peut pas toucher les
deux dans la même image. Haut et bas aussi.
Essaie : la balle fait des allers-retours horizontaux, sans jamais descendre.
Le dessin, dans draw() : SetRenderDrawColor en blanc, puis RenderFillRect.
-->

---
layout: split
breadcrumb: 4 — Casse-brique / Étape 3
---

# Étape 3 — la classe `Ball`

<div class="mt-4 text-base">

Trois variables pour une seule chose : la **gêne** laissée à la fin du Pong.

</div>

<div v-click class="mt-5 text-base">

Deux fichiers, comme pour `Sprite` :

- `Ball.h`, le **sommaire** : les cases et les prototypes
- `Ball.cpp`, le **contenu** : les définitions

</div>

<div v-click class="mt-5 text-base">

Les constantes déménagent aussi : elles concernent la balle.

</div>

::right::

```cpp {1-5|7-11|13-17|all}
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

<!--
Le numéro de ligne des clics saute l'en-tête : montrer d'abord ce qui est
public (ce que le jeu peut demander), puis ce qui est privé (ce que la balle
garde pour elle).
main.cpp inclut Ball.h : les constantes y restent disponibles.
-->

---
layout: split
breadcrumb: 4 — Casse-brique / Étape 3
---

# Le code déménage

<div class="mt-4 text-base">

Le `update()` de l'étape 2, mot pour mot, avec `rect` au lieu de `ball`.

</div>

<div v-click class="mt-5 text-base">

Dans `main.cpp` : trois variables globales deviennent `Ball ball{};`, et vingt lignes deviennent deux appels.

</div>

<div v-click class="mt-5 text-base">

À l'écran, **rien n'a changé**. C'est le but : on a rangé, sans rien casser.

</div>

<div class="essai">

**Essaie** : écris `ball.rect.x = 0;` dans `main.cpp`. Le compilateur refuse. Quel mot de `Ball.h` l'explique ?

</div>

::right::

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
    // ...
}
```

```cpp
Ball ball{};
```

```cpp
ball.update();
ball.draw(renderer);
```

<p class="ndp-credit">📄 étape 3 : <a href="/ressources/casse_3_classe_balle/main.cpp" download>main.cpp</a> · <a href="/ressources/casse_3_classe_balle/Ball.h" download>Ball.h</a> · <a href="/ressources/casse_3_classe_balle/Ball.cpp" download>Ball.cpp</a></p>

<!--
Essaie : private. La balle protège sa position et sa vitesse ; pour les
changer, il faudra une fonction publique — c'est l'étape 5.
Montrer la taille de main.cpp avant et après.
-->

---
layout: split
breadcrumb: 4 — Casse-brique / Étape 4
---

# Étape 4 — la raquette

<div class="mt-4 text-base">

Celle du Pong, tournée d'un quart de tour, en bas de l'écran.

</div>

<div v-click class="mt-5 text-base">

`PADDLE_Y` se **calcule** : la raquette touche le bas, quelle que soit sa hauteur. Un nombre calculé est un nombre qu'on n'aura pas à corriger.

</div>

<div v-click class="mt-5 text-base">

Les deux `bool` sont **publics**, comme le `x` d'un `Sprite` : ce sont des interrupteurs que le jeu actionne. La raquette ne lit pas le clavier.

</div>

::right::

```cpp {5-8|10-13|15-19|all}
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

<!--
Même découpage que Ball : deux fichiers, les constantes dans l'en-tête.
Demander pourquoi rect est privé alors que les deux bool sont publics :
la position est l'affaire de la raquette, l'état des touches celle du jeu.
-->

---
layout: split
breadcrumb: 4 — Casse-brique / Étape 4
---

# Une touche qu'on garde enfoncée

<div class="mt-4 text-base">

Dans le Pong, une pression déplaçait la raquette de 20 d'un coup.

</div>

<div v-click class="mt-5 text-base">

SDL n'envoie jamais « la touche est **toujours** enfoncée » : un événement à l'appui, un au relâchement. Entre les deux, c'est à nous de retenir.

</div>

<div class="essai">

**Essaie** : garde la flèche gauche enfoncée et appuie en même temps sur la droite. Que fait la raquette, et pourquoi ?

</div>

::right::

```cpp {2-5|7-12|all}
else if (event.type == SDL_EVENT_KEY_DOWN) {
    if (event.key.scancode == SDL_SCANCODE_LEFT) {
        paddle.isLeftPressed = true;
    }
    // ... et la flèche droite
}
else if (event.type == SDL_EVENT_KEY_UP) {
    if (event.key.scancode == SDL_SCANCODE_LEFT) {
        paddle.isLeftPressed = false;
    }
    // ... et la flèche droite
}
```

```cpp
void Paddle::update() {
    if (isLeftPressed) {
        rect.x = rect.x - PADDLE_SPEED;
    }
    if (isRightPressed) {
        rect.x = rect.x + PADDLE_SPEED;
    }

    // ... puis les butées : rect.x reste entre 0 et 800 - rect.w
}
```

<p class="ndp-credit">📄 étape 4 : <a href="/ressources/casse_4_raquette/main.cpp" download>main.cpp</a> · <a href="/ressources/casse_4_raquette/Paddle.h" download>Paddle.h</a> · <a href="/ressources/casse_4_raquette/Paddle.cpp" download>Paddle.cpp</a></p>

<!--
Essaie : elle ne bouge plus. Les deux bool sont vrais, les deux déplacements
s'annulent. C'est juste, et c'est ce qu'on veut.
Les butées sont deux if de plus, dans le code complet de l'étape : sans eux,
la raquette sort de l'écran.
-->

---
layout: split
breadcrumb: 4 — Casse-brique / Étape 5
---

# Étape 5 — à toi d'écrire

<div class="mt-4 text-base">

L'algorithme est celui du Pong. Écris-le avant de tourner la page.

</div>

<div v-click class="mt-5 text-base">

Il te manque deux choses : **voir** le rectangle de la balle depuis `main.cpp`, et lui **demander** de rebondir.

</div>

<div v-click class="mt-5 text-base">

`getRect()` renvoie une **copie** : on peut la lire, pas la modifier. Pour modifier, il faut une fonction de la classe.

</div>

::right::

```cpp
// Récupérer les rectangles de la balle et de la raquette
// S'il y a intersection entre les deux
    // Replacer la balle juste au-dessus de la raquette
    // Inverser la vitesse verticale de la balle
```

```cpp
SDL_FRect getRect() { return rect; }

void bounceY(float newY);
```

```cpp
// Replace la balle et inverse sa vitesse verticale
void Ball::bounceY(float newY) {
    rect.y = newY;
    speedY = -speedY;
}
```

<!--
Laisser dix minutes avant de montrer la suite. La difficulté n'est pas le
code, c'est de reconnaître un problème déjà résolu.
Ajouter la même fonction getRect() à Paddle.
-->

---
layout: split
breadcrumb: 4 — Casse-brique / Étape 5
---

# Juste au-dessus de la raquette

<div class="mt-4 text-base">

`colliding` et `nonColliding` sont **recopiées du Pong**, sans y toucher.

</div>

<div v-click class="mt-5 text-base">

`paddleRect.y - BALL_SIZE` : le haut de la raquette, moins la hauteur de la balle.

</div>

<div v-click class="mt-5 text-base">

SDL sait aussi tester une intersection, avec `SDL_HasRectIntersectionFloat`. On garde les nôtres : on sait ce qu'elles font.

</div>

<div class="essai">

**Essaie** : la balle repart toujours avec le même angle. Avec quelle variable de `Ball` la ferais-tu repartir vers la gauche si elle touche le bord gauche de la raquette ?

</div>

::right::

```cpp {1-2|4-8|all}
ball.update();
paddle.update();

SDL_FRect ballRect = ball.getRect();
SDL_FRect paddleRect = paddle.getRect();

// Collision balle-raquette
if (colliding(paddleRect, ballRect)) {
    ball.bounceY(paddleRect.y - BALL_SIZE);
}
```

<p class="ndp-credit">📄 étape 5 : <a href="/ressources/casse_5_collision/main.cpp" download>main.cpp</a> · <a href="/ressources/casse_5_collision/Ball.h" download>Ball.h</a> · <a href="/ressources/casse_5_collision/Ball.cpp" download>Ball.cpp</a></p>

<!--
Essaie : speedX. C'est l'exercice 1 ; la réponse complète y est.
Le replacement comptera surtout à l'étape 8 : sortir la balle de la brique
cassée l'empêche d'en casser une deuxième dans la foulée.
-->

---
layout: split
breadcrumb: 4 — Casse-brique / Étape 6
---

# Étape 6 — une brique

<div class="mt-4 text-base">

Un `SDL_FRect` suffirait… aujourd'hui.

</div>

<div v-click class="mt-5 text-base">

Mais une brique n'est pas qu'un rectangle : il faudra savoir si elle est **encore là**. Autant lui faire une classe tout de suite.

</div>

<div v-click class="mt-5 text-base">

Toutes les briques ont la même **taille** : elle est dans le rectangle dès sa création. Seule la **position** change.

</div>

::right::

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

<!--
« Faites-moi confiance » : le Codex demande la même chose. On y reviendra à
l'étape 8, quand il faudra effacer la brique.
100 sur 25 : huit colonnes font exactement la largeur de la fenêtre.
-->

---
layout: split
breadcrumb: 4 — Casse-brique / Étape 6
---

# Une brique à l'écran

<div class="mt-4 text-base">

Deux lignes dans `setup()`, une dans `draw()` — avant la balle, pour qu'elle passe par-dessus.

</div>

<div class="essai">

**Essaie** : ajoute une deuxième brique à côté de la première. Combien de lignes as-tu écrites ? Et pour quarante briques ?

</div>

::right::

```cpp
brick.setX(300);
brick.setY(100);
```

<div>
<ZoomImage src="/ressources/cours/img/casse-6-brique.png" alt="Une brique blanche isolée, la balle et la raquette" class="w-full object-contain" />
</div>

<p class="ndp-credit">📄 étape 6 : <a href="/ressources/casse_6_brique/main.cpp" download>main.cpp</a> · <a href="/ressources/casse_6_brique/Brick.h" download>Brick.h</a> · <a href="/ressources/casse_6_brique/Brick.cpp" download>Brick.cpp</a></p>

<!--
Essaie : quatre lignes pour la deuxième (déclaration, deux positions, dessin),
donc quatre-vingts pour quarante. C'est la réponse qui amène la boucle.
-->

---
layout: split
breadcrumb: 4 — Casse-brique / Étape 7
---

# Étape 7 — 48 briques, pas 48 variables

<div class="mt-4 text-base">

Le copier-coller n'est presque jamais une bonne idée. Ici, c'est une **boucle**.

</div>

<div v-click class="mt-5 text-base">

Les briques occupent les cases d'un tableau à **double entrée** : une ligne, une colonne, en comptant à partir de zéro.

</div>

<div v-click class="mt-5 text-base">

Les bonnes coordonnées se calculent :
`x = colonne × largeur`, `y = ligne × hauteur`.

</div>

::right::

```cpp
// Pour chaque ligne, de 0 à BRICKS_ROWS - 1
    // Pour chaque colonne, de 0 à BRICKS_COLUMNS - 1
        // Créer une brique aux bonnes coordonnées
        // Ranger la brique dans le vecteur de briques
```

```cpp
const float BRICK_SEPARATOR{ 2 };
const int BRICKS_COLUMNS{ 8 };
const int BRICKS_ROWS{ 6 };
const int BRICK_COUNT{ BRICKS_COLUMNS * BRICKS_ROWS };
```

<!--
Faire écrire l'algorithme au tableau avant le code. Le piège classique est
d'inverser ligne et colonne dans les multiplications : 100 de large, 25 de
haut, ça se voit tout de suite à l'écran.
BRICK_COUNT est calculé, comme PADDLE_Y.
-->

---
layout: default
breadcrumb: 4 — Casse-brique / Étape 7
clicks: 3
---

# Lignes, colonnes, et l'ordre de création

<div class="mt-2 mx-auto" style="max-width: 54rem">
<SchemaBriques :steps="$clicks" mode="index" />
</div>

<!--
1. La grille : 8 colonnes, 6 lignes, comptées à partir de zéro.
2. On remplit une ligne entière de gauche à droite, puis on passe à la
   suivante. C'est exactement ce que font deux for imbriqués.
3. Les briques se retrouvent dans le vecteur dans cet ordre. Retenir ce
   schéma : il resservira tel quel à l'étape 12.
-->

---
layout: split
breadcrumb: 4 — Casse-brique / Étape 7
---

# Deux `for` imbriqués

<div class="mt-4 text-base">

La brique est créée, remplie, puis **rangée** par `push_back`. Au tour suivant, `Brick brick{};` en fabrique une neuve.

</div>

<div v-click class="mt-5 text-base">

Pour dessiner, `for (Brick brick : bricks)` donne une **photocopie** de chaque brique. Sans importance : on ne fait que lire.

</div>

<div v-click class="mt-5 text-base">

Retiens-le quand même. À l'étape 8, ce détail va tout changer.

</div>

::right::

```cpp {1-2|3-6|7|all}
for (int row = 0; row < BRICKS_ROWS; row++) {
    for (int column = 0; column < BRICKS_COLUMNS; column++) {
        Brick brick{};
        brick.setX(column * BRICK_WIDTH);
        brick.setY(row * BRICK_HEIGHT);
        bricks.push_back(brick);
    }
}
```

```cpp
for (Brick brick : bricks) {
    brick.draw(renderer);
}
```

<!--
std::vector<Brick> bricks; remplace la brique unique, avec #include <vector>.
Le vecteur grandit tout seul : on ne dit jamais combien de briques il
contiendra.
-->

---
layout: split
breadcrumb: 4 — Casse-brique / Étape 7
---

# Un mur trop bien construit

<div class="mt-4 text-base">

Les briques se touchent : leur dessin occupe toute la place qui leur est allouée.

</div>

<div v-click class="mt-5 text-base">

Deux solutions : **espacer** les briques, ou **rétrécir** leur dessin. La seconde est bien plus simple.

</div>

<div v-click class="mt-5 text-base">

On rétrécit la **photocopie** du rectangle : le vrai, celui des collisions, garde sa taille.

</div>

<div class="essai">

**Essaie** : mets `BRICK_SEPARATOR` à 10. Puis `BRICKS_COLUMNS` à 10 : pourquoi le mur dépasse-t-il, et quelle autre constante faut-il changer ?

</div>

::right::

```cpp {3|4-5|7-8|all}
// Dessine la brique, un peu plus petite que sa place
void Brick::draw(SDL_Renderer* renderer) {
    SDL_FRect reducedRect = rect;
    reducedRect.w = reducedRect.w - BRICK_SEPARATOR;
    reducedRect.h = reducedRect.h - BRICK_SEPARATOR;

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &reducedRect);
}
```

<div>
<ZoomImage src="/ressources/cours/img/casse-7-mur.png" alt="Un mur de six lignes de huit briques blanches séparées par de fins traits noirs" class="w-full max-h-52 object-contain" />
</div>

<p class="ndp-credit">📄 étape 7 : <a href="/ressources/casse_7_mur/main.cpp" download>main.cpp</a> · <a href="/ressources/casse_7_mur/Brick.h" download>Brick.h</a> · <a href="/ressources/casse_7_mur/Brick.cpp" download>Brick.cpp</a></p>

<!--
Essaie : 10 colonnes font 1000 pixels pour une fenêtre de 800. Il faut aussi
BRICK_WIDTH à 80. C'est tout l'intérêt des constantes d'équilibrage.
-->

---
layout: split
breadcrumb: 4 — Casse-brique / Étape 8
---

# Étape 8 — effacer n'est pas supprimer

<div class="mt-4 text-base">

La balle traverse le mur. Il lui manque une consistance.

</div>

<div v-click class="mt-5 text-base">

Voilà pourquoi `Brick` est une classe : on lui ajoute un `bool`, et la brique effacée ne se dessine plus.

</div>

<div v-click class="mt-5 text-base">

On ne **retire** pas la brique du vecteur : on la cache. C'est plus simple, et on ne touche pas à une liste pendant qu'on la parcourt.

</div>

::right::

```cpp
bool getDestroyed() { return isDestroyed; }
void setDestroyed(bool destroyed) { isDestroyed = destroyed; }
```

```cpp
bool isDestroyed{ false };
```

```cpp
void Brick::draw(SDL_Renderer* renderer) {
    if (isDestroyed) {
        return;
    }
    // ... le dessin de l'étape 7
}
```

<!--
Le return en début de fonction : « il n'y a rien à faire, on s'arrête là ».
On l'a déjà vu dans update() du Lunar Lander.
-->

---
layout: split
breadcrumb: 4 — Casse-brique / Étape 8
---

# La photocopie, encore

<div class="mt-4 text-base">

Le code du haut **compile**, tourne, et ne détruit rien.

</div>

<div v-click class="mt-5 text-base">

`for (Brick brick : bricks)` donne une photocopie. On efface la photocopie ; l'original, dans le vecteur, ne bouge pas.

</div>

<div v-click class="mt-5 text-base">

`bricks[i]` ne copie pas : c'est **la brique du vecteur**. Dès qu'on veut modifier, on passe par l'index.

</div>

::right::

```cpp
// ✗ la brique reste à l'écran
for (Brick brick : bricks) {
    if (colliding(brick.getRect(), ballRect)) {
        brick.setDestroyed(true);
    }
}
```

```cpp
// ✓ la brique disparaît
for (int i = 0; i < BRICK_COUNT; i++) {
    if (colliding(bricks[i].getRect(), ballRect)) {
        bricks[i].setDestroyed(true);
    }
}
```

<!--
C'est le premierAttaquant = pikachu du combat Pokémon, trois mois plus tard.
Le Codex résout ce problème avec une référence, Brick& : on ne l'a pas vue,
et l'index est de toute façon l'outil de l'étape 12.
Faire chercher l'erreur aux étudiants avant de montrer la deuxième version.
-->

---
layout: split
breadcrumb: 4 — Casse-brique / Étape 8
---

# `continue` et `break`

<div class="mt-4 text-base">

**`continue`** : passe à l'élément suivant. Une brique déjà détruite existe toujours dans le vecteur — sans ce test, la balle rebondirait contre le vide.

</div>

<div v-click class="mt-5 text-base">

**`break`** : sort de la boucle. Deux briques touchées dans la même image, c'est deux inversions — autant dire aucune, et la balle traverse le mur.

</div>

<div class="essai">

**Essaie** : enlève les trois lignes du `continue`. Joue, casse quelques briques, et regarde la trajectoire de la balle au-dessus des trous.

</div>

::right::

```cpp {2-4|6-7|9-10|12-18|20-21|all}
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

<p class="ndp-credit">📄 étape 8 : <a href="/ressources/casse_8_casser/main.cpp" download>main.cpp</a> · <a href="/ressources/casse_8_casser/Brick.h" download>Brick.h</a> · <a href="/ressources/casse_8_casser/Brick.cpp" download>Brick.cpp</a></p>

<!--
Essaie : la balle rebondit sur des briques invisibles, là où il y a des trous.
Le if sur ballRect.y : si le haut de la balle est au-dessus du haut de la
brique, elle arrive par le dessus ; sinon, par le dessous.
Le jouet est fini. Il reste à en faire un jeu.
-->

---
layout: split
breadcrumb: 4 — Casse-brique / Étape 9
---

# Étape 9 — trois vies

<div class="mt-4 text-base">

Le mur du bas disparaît : supprime son `else if` de `Ball::update`.

</div>

<div v-click class="mt-5 text-base">

`speedY` reçoit **moins** `BALL_SPEED` : la balle repart vers le haut, c'est-à-dire vers les briques.

</div>

<div v-click class="mt-5 text-base">

Le calcul place la balle au milieu de la raquette : son bord gauche, plus la moitié de sa largeur, moins la moitié de la balle.

</div>

::right::

```cpp
// Replace la balle et la relance vers le haut
void Ball::reset(float newX, float newY) {
    rect.x = newX;
    rect.y = newY;
    speedX = BALL_SPEED;
    speedY = -BALL_SPEED;
}
```

```cpp {1|2|3|all}
// La balle est sortie par le bas
if (ball.getRect().y > 600) {
    lives = lives - 1;
    ball.reset(paddleRect.x + PADDLE_WIDTH / 2 - BALL_SIZE / 2, PADDLE_Y - BALL_SIZE);
}
```

<!--
const int STARTING_LIVES{ 3 }; et int lives{ STARTING_LIVES }; dans main.cpp.
Le test se fait après les collisions, à la fin d'update().
-->

---
layout: split
breadcrumb: 4 — Casse-brique / Étape 9
---

# Le tableau de bord

<div class="mt-4 text-base">

Celui de la sonde, en plus simple : `SDL_RenderDebugTextFormat` écrit un texte avec un nombre dedans.

</div>

<div v-click class="mt-5 text-base">

`SDL_SetRenderScale` grossit tout ce qui est dessiné : à l'échelle 2, les coordonnées sont **deux fois plus petites**.

</div>

<div class="essai">

**Essaie** : mets `STARTING_LIVES` à 1, et laisse la balle tomber deux fois. Que dit le tableau de bord ? Le jeu s'arrête-t-il ?

</div>

::right::

```cpp
// Affiche les vies qui restent
void drawDashboard() {
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_SetRenderScale(renderer, 2, 2);
    SDL_RenderDebugTextFormat(renderer, 10, 274, "Vies : %d", lives);
    SDL_SetRenderScale(renderer, 1, 1);
}
```

<div>
<ZoomImage src="/ressources/cours/img/casse-9-vies.png" alt="Le mur entamé, la balle qui descend, et en bas à gauche « Vies : 1 »" class="w-full max-h-52 object-contain" />
</div>

<p class="ndp-credit">📄 étape 9 : <a href="/ressources/casse_9_vies/main.cpp" download>main.cpp</a> · <a href="/ressources/casse_9_vies/Ball.h" download>Ball.h</a> · <a href="/ressources/casse_9_vies/Ball.cpp" download>Ball.cpp</a></p>

<!--
Essaie : les vies descendent à -1, et le jeu continue. C'est le bug que
l'étape 10 corrige. Ne pas le corriger tout de suite : le montrer.
Ne pas oublier le prototype de drawDashboard et son appel dans draw().
-->

---
layout: split
breadcrumb: 4 — Casse-brique / Étape 10
---

# Étape 10 — Game Over

<div class="mt-4 text-base">

La partie est perdue dès que les vies tombent à zéro.

</div>

<div v-click class="mt-5 text-base">

`return` dans une fonction `void` : « on s'arrête là ». Plus rien ne bouge, mais `draw()` continue d'être appelée — l'image reste affichée.

</div>

<div v-click class="mt-5 text-base">

Les textes du Codex et de SDL sont en ASCII : pas d'accents dans `SDL_RenderDebugText`.

</div>

::right::

```cpp
void update() {
    // La partie est finie : plus rien ne bouge
    if (lives <= 0) {
        return;
    }
    // ... le reste du jeu
```

```cpp
if (lives <= 0) {
    SDL_RenderDebugText(renderer, 164, 140, "GAME OVER");
    SDL_RenderDebugText(renderer, 144, 155, "R pour rejouer");
}
```

<!--
Le return est la première chose qu'update() fait : tout le reste du code
écrit jusqu'ici est en dessous, intact.
164 et 144 : à l'échelle 2, c'est le centrage à la main, huit pixels par
caractère.
-->

---
layout: split
breadcrumb: 4 — Casse-brique / Étape 10
---

# Rejouer

<div class="mt-4 text-base">

Recommencer, c'est remettre le jeu dans son état de départ.

</div>

<div v-click class="mt-5 text-base">

On ne **recrée pas** les briques : elles sont toujours dans le vecteur, il suffit de les rendre visibles. Et là encore, `bricks[i]`.

</div>

<div class="essai">

**Essaie** : enlève le `return` du début d'`update()`, et regarde le compteur de vies pendant dix secondes.

</div>

::right::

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

```cpp
if (event.key.scancode == SDL_SCANCODE_R) {
    resetGame();
}
```

<p class="ndp-credit">📄 étape 10 : <a href="/ressources/casse_10_game_over/main.cpp" download>main.cpp</a> · <a href="/ressources/casse_10_game_over/Ball.h" download>Ball.h</a> · <a href="/ressources/casse_10_game_over/Ball.cpp" download>Ball.cpp</a></p>

<!--
R relance la partie à tout moment, même en cours de jeu : bien pratique pour
tester. Le gating (R seulement quand la partie est finie) est laissé de côté.
Essaie : -1, -2, -3… la balle continue de tourner. C'est le bug d'avant.
-->

---
layout: split
breadcrumb: 4 — Casse-brique / Étape 11
---

# Étape 11 — la victoire

<div class="mt-4 text-base">

Gagner, c'est ne plus avoir une seule brique debout.

</div>

<div v-click class="mt-5 text-base">

On pourrait parcourir tout le vecteur à chaque brique cassée. Ce serait correct — mais il suffit de **compter**.

</div>

<div v-click class="mt-5 text-base">

Une variable, moins 1 à chaque destruction. Rien à parcourir.

</div>

::right::

```cpp
int remainingBricks{ BRICK_COUNT };
```

```cpp
bricks[i].setDestroyed(true);
remainingBricks = remainingBricks - 1;
```

```cpp
// La partie est finie : plus rien ne bouge
if (lives <= 0 || remainingBricks <= 0) {
    return;
}
```

<!--
Première apparition d'un raisonnement d'optimisation, en douceur : éviter un
parcours en retenant un nombre. L'étape 12 ira plus loin.
Ne pas oublier remainingBricks = BRICK_COUNT; dans resetGame().
-->

---
layout: split
breadcrumb: 4 — Casse-brique / Étape 11
---

# Trois états

<div class="mt-4 text-base">

Le jeu est **perdu**, **gagné**, ou **en cours**.

</div>

<div v-click class="mt-5 text-base">

`else if` ne teste sa condition que si la première est fausse. On ne peut pas afficher les deux messages.

</div>

<div class="essai">

**Essaie** : mets `BRICKS_ROWS` à 1 le temps d'une partie, pour voir l'écran de victoire sans y passer trois minutes.

</div>

::right::

```cpp {1-4|5-8|all}
if (lives <= 0) {
    SDL_RenderDebugText(renderer, 164, 140, "GAME OVER");
    SDL_RenderDebugText(renderer, 144, 155, "R pour rejouer");
}
else if (remainingBricks <= 0) {
    SDL_RenderDebugText(renderer, 168, 140, "VICTOIRE");
    SDL_RenderDebugText(renderer, 144, 155, "R pour rejouer");
}
```

<div>
<ZoomImage src="/ressources/cours/img/casse-10-game-over.png" alt="L'écran de fin : GAME OVER, R pour rejouer, et Vies : 0" class="w-full max-h-52 object-contain" />
</div>

<p class="ndp-credit">📄 étape 11 : <a href="/ressources/casse_11_victoire/main.cpp" download>main.cpp</a> · <a href="/ressources/casse_11_victoire/Brick.h" download>Brick.h</a> · <a href="/ressources/casse_11_victoire/Brick.cpp" download>Brick.cpp</a></p>

<!--
Le jouet est devenu un jeu : il y a une façon de perdre et une de gagner.
Essaie : avec 8 briques, la victoire arrive en quelques secondes. Penser à
remettre 6 après.
-->

---
layout: statement
breadcrumb: 4 — Casse-brique / Étape 12
---

# L'optimisation prématurée est à l'origine du mal ici-bas.

<!--
« Premature optimization is the root of all evil », Donald Knuth, 1974.
Optimiser prend du temps, et donne un code moins clair et plus difficile à
modifier. D'abord faire marcher le jeu. Optimiser à la fin, si nécessaire.
C'est pour cela qu'on n'en parle qu'à la douzième étape.
-->

---
layout: split
breadcrumb: 4 — Casse-brique / Étape 12
---

# Étape 12 — le coût caché

<div class="mt-4 text-base">

Relis ton code. Une des étapes contient un raisonnement maladroit : laquelle ?

</div>

<div v-click class="mt-5 text-base">

À **chaque image**, on parcourt les 48 briques. Soit 2880 tests par seconde, pour une seule balle.

</div>

<div v-click class="mt-5 text-base">

Imagine des dizaines de milliers de briques et des centaines de balles — ou, ce qui revient au même, des maisons et des personnages en 3D.

</div>

<div v-click class="mt-5 text-base">

Il suffit de **changer de point de vue** : au lieu de demander à chaque brique « la balle est-elle sur toi ? », demander à la balle « sur quelle brique es-tu ? ».

</div>

::right::

```cpp
for (int i = 0; i < BRICK_COUNT; i++) {
    if (bricks[i].getDestroyed()) {
        continue;
    }

    ballRect = ball.getRect();
    SDL_FRect brickRect = bricks[i].getRect();

    if (colliding(brickRect, ballRect)) {
        // ...
    }
}
```

<!--
Laisser chercher. L'indice : qu'est-ce qui est répété le plus souvent ?
Ici l'optimisation n'est pas nécessaire — n'importe quelle machine tient 48
briques. Mais l'habitude de code, elle, est à prendre maintenant.
-->

---
layout: default
breadcrumb: 4 — Casse-brique / Étape 12
clicks: 4
---

# Les coordonnées briques

<div class="mt-2 mx-auto" style="max-width: 54rem">
<SchemaBriques :steps="$clicks" mode="balle" />
</div>

<!--
1. La position de la balle, en pixels.
2. Sa colonne : son x divisé par la largeur d'une brique.
3. Sa ligne : son y divisé par la hauteur d'une brique. Divisions entières,
   celles de l'école primaire : on garde le quotient, on jette le reste.
   La balle est aussi haute qu'une brique : elle déborde toujours sur deux
   lignes. Celle qui compte est celle de son coin — et, trois diapos plus
   loin, celle de son centre.
4. L'index dans le vecteur, grâce à l'ordre de création de l'étape 7.
-->

---
layout: split
breadcrumb: 4 — Casse-brique / Étape 12
---

# De la ligne et la colonne à l'index

<div class="mt-4 text-base">

La première brique d'une ligne : autant de lignes complètes avant elle.

</div>

<div class="mt-4 text-sm">

| Ligne | Index de la 1<sup>re</sup> brique | Calcul |
|---|---|---|
| 0 | 0 | 0 × 8 |
| 1 | 8 | 1 × 8 |
| 2 | 16 | 2 × 8 |

</div>

<div v-click class="mt-4 text-base">

Puis on avance du numéro de colonne : 16 + 3 = **19**.

</div>

::right::

```cpp
// L'index dans le vecteur de la brique située
// à cette ligne et cette colonne
int brickIndex(int row, int column) {
    return row * BRICKS_COLUMNS + column;
}
```

```cpp
// Traduire la position de la balle en coordonnées briques
// Récupérer l'index de la brique située à ces coordonnées
// Si l'index existe et si la brique n'est pas détruite
    // Inverser la vitesse de la balle
    // Détruire la brique
    // Diminuer le nombre de briques restantes
```

<!--
Une formule mathématique très simple, et l'une des plus utiles du métier :
elle sert partout où un tableau à deux dimensions est rangé en une seule.
Faire calculer l'index de deux ou trois cases au tableau avant de coder.
-->

---
layout: split
breadcrumb: 4 — Casse-brique / Étape 12
---

# Une brique au lieu de 48

<div class="mt-4 text-base">

Le `break` et le `continue` disparaissent : il n'y a plus de boucle.

</div>

<div v-click class="mt-5 text-base">

`+ BALL_SIZE / 2` : les coordonnées d'un rectangle sont celles de son coin haut gauche. On raisonne sur son **centre**.

</div>

<div v-click class="mt-5 text-base">

**Piège** : si la balle pouvait sortir par les côtés, une colonne 8 donnerait `ligne × 8 + 8` — la première brique de la ligne **suivante**.

</div>

<div class="essai">

**Essaie** : affiche `row` et `column` au tableau de bord, et regarde-les changer.

</div>

::right::

```cpp {2-4|6|7-9|11-17|all}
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

<p class="ndp-credit">📄 étape 12 : <a href="/ressources/casse_12_optimisation/main.cpp" download>main.cpp</a> · <a href="/ressources/casse_12_optimisation/Ball.h" download>Ball.h</a> · <a href="/ressources/casse_12_optimisation/Ball.cpp" download>Ball.cpp</a> · <a href="/ressources/casse_12_optimisation/Paddle.h" download>Paddle.h</a> · <a href="/ressources/casse_12_optimisation/Paddle.cpp" download>Paddle.cpp</a> · <a href="/ressources/casse_12_optimisation/Brick.h" download>Brick.h</a> · <a href="/ressources/casse_12_optimisation/Brick.cpp" download>Brick.cpp</a></p>

<!--
static_cast : la division se fait entre float, on demande ensuite la partie
entière. Sans la conversion, le compilateur proteste.
Essaie : row et column doivent devenir des variables globales, ou être
passées à drawDashboard.
Le jeu se comporte exactement comme avant. C'est la définition d'une
optimisation réussie.
-->

---
layout: default
breadcrumb: 4 — Casse-brique / Étape 12
---

# Ce que tu viens d'apprendre sans le voir

<div class="mt-6 text-base">

<v-clicks>

- Découper l'espace de jeu en **morceaux**, et ne regarder qu'un seul
- Ici : des morceaux de la taille d'une brique, celui qui est sous la balle
- Le nom du métier : **découpage de l'espace**, *Space Partition*

</v-clicks>

</div>

<div v-click class="mt-8 text-base">

Les grandes versions font tenir des mondes entiers, aident les IA à se repérer, et déplacent des centaines d'unités à la fois. C'est le même raisonnement.

</div>

<!--
Octree, quadtree, BSP, grille uniforme : ce sont les noms qu'ils croiseront
en 3D et dans les moteurs. Ils viennent d'en écrire une version à la main,
dans un jeu de 1976.
-->

---
layout: default
breadcrumb: 4 — Casse-brique / À vous
---

# À vous (1/4)

<div class="mt-6 text-base">

**1 · Viser** — la balle repart toujours avec le même angle. Change sa vitesse horizontale selon l'endroit touché : vers la gauche si elle tape le bord gauche de la raquette, vers la droite si elle tape le bord droit. Il te faudra une nouvelle fonction dans `Ball`, et le centre de la raquette.

</div>

<div class="mt-8 text-base">

**2 · Un mur en couleurs** — donne une couleur par ligne de briques. Ajoute trois cases à `Brick` (`r`, `g`, `b`) et une fonction pour les remplir, puis sers-t'en dans la boucle de création. Que se passe-t-il si tu les mets publiques, comme `x` et `y` du `Sprite` ?

</div>

<!--
1. void setSpeedX(float s); dans Ball. Dans main : float centre =
   paddleRect.x + PADDLE_WIDTH / 2; puis ball.setSpeedX((ballCentre - centre)
   / (PADDLE_WIDTH / 2) * BALL_SPEED);
2. Trois Uint8 et setColor(r, g, b), utilisés dans Brick::draw. Publiques,
   ça marche aussi — mais la couleur n'est plus l'affaire de personne, et
   rien n'empêche d'écrire 300.
-->

---
layout: default
breadcrumb: 4 — Casse-brique / À vous
---

# À vous (2/4)

<div class="mt-6 text-base">

**3 · Le score** — un point par brique cassée, affiché à côté des vies. Où faut-il le remettre à zéro ?

</div>

<div class="mt-8 text-base">

**4 · Des briques solides** — certaines briques demandent deux coups. Une case `hits` dans `Brick`, un dessin plus sombre tant qu'elle n'a pas été touchée, et une ligne sur deux en briques solides. Attention : `remainingBricks` ne doit diminuer qu'à la destruction.

</div>

<!--
3. int score{ 0 }; incrémenté là où remainingBricks diminue, remis à zéro
   dans resetGame(). Même ligne que les vies, plus à droite.
4. hits{ 1 } ou 2 selon la ligne ; setDestroyed quand hits tombe à 0.
   Le dessin gris tant que hits > 1. Le compteur ne bouge qu'au dernier coup.
-->

---
layout: default
breadcrumb: 4 — Casse-brique / À vous
---

# À vous (3/4)

<div class="mt-6 text-base">

**5 · Descendre le mur** — le mur colle au haut de l'écran. Décale-le de 100 pixels vers le bas avec une constante `BRICKS_TOP`. Deux endroits sont à changer : la création des briques, et le calcul de la ligne à l'étape 12. Lequel as-tu oublié ?

</div>

<div class="mt-8 text-base">

**6 · Q et D** — remplace les flèches par les touches Q et D (`SDL_SCANCODE_Q`, `SDL_SCANCODE_D`). Essaie sur un clavier AZERTY et sur un QWERTY : que constates-tu ? Cherche `SDL_GetKeyFromScancode` dans la documentation de SDL.

</div>

<!--
5. brick.setY(BRICKS_TOP + row * BRICK_HEIGHT), et surtout
   row = (ballRect.y + BALL_SIZE / 2 - BRICKS_TOP) / BRICK_HEIGHT.
   Sans le second, la balle casse des briques en plein vide.
6. Un scancode est une touche physique, repérée sur un clavier QWERTY :
   SDL_SCANCODE_Q est la touche marquée A sur un AZERTY. Pour suivre
   l'étiquette, il faut passer par les keycodes.
-->

---
layout: default
breadcrumb: 4 — Casse-brique / À vous
---

# À vous (4/4)

<div class="mt-6 text-base">

**7 · La balle s'emballe** — toutes les huit briques cassées, augmente la vitesse de la balle de 10 %. À partir de quelle vitesse le jeu devient-il injouable ? À partir de quelle vitesse la balle traverse-t-elle la raquette, et pourquoi ?

</div>

<div class="mt-6 text-base">

**8 · 🔥 Un deuxième niveau** — quand toutes les briques sont cassées, au lieu de la victoire, reconstruis le mur avec une vie en plus et une balle plus rapide. Compte les niveaux et affiche-les.

</div>

<div class="mt-6 text-sm op-75">
<b>🔥</b> = exercice avancé
</div>

<p class="ndp-credit">📄 <a href="/ressources/cours/pdf/05-casse-brique.pdf" download>cours complet (PDF)</a> · <a href="/ressources/cours/05-casse-brique.md" download>md</a></p>

<!--
7. void speedUp(float f) dans Ball : speedX et speedY multipliés. Au-delà de
   25 par image, la balle saute par-dessus la raquette (25 de haut) : elle
   passe d'au-dessus à en dessous sans jamais la toucher. C'est la limite de
   toute collision testée image par image.
8. Un int level, et une fonction nextLevel() appelée quand remainingBricks
   tombe à 0 : briques remises, vie en plus, speedUp. La victoire disparaît,
   ou devient « plus de vies, niveau atteint ».
-->

---
layout: default
breadcrumb: Le module
---

# Le chemin parcouru

<div class="mt-6 text-base">

<v-clicks>

- **Pong** : la boucle de jeu, rangée en **fonctions**
- **Pokémon** : des fiches, puis des **objets** qui protègent leurs règles
- **Lunar Lander** : des objets à l'écran, qui **se débrouillent seuls**
- **Casse-brique** : plus rien de neuf — et c'est la bonne nouvelle

</v-clicks>

</div>

<div v-click class="mt-8 text-base">

Et, du début à la fin, une seule image pour les pointeurs : la **carte de visite**.

</div>

<!--
Faire relire aux étudiants leur main.cpp de Pong et celui du casse-brique :
qu'est-ce qui a changé de place ?
Le quatrième jeu est le premier qu'ils ont écrit sans qu'on leur montre le
code en premier. C'est la compétence visée par le module.
-->

---
layout: statement
breadcrumb: Le module
---

# On ne commande pas un objet. On lui demande.

<!--
ball.update(), ball.bounceY(), paddle.getRect() : le jeu demande, l'objet
sait faire. Les moteurs de jeu reposent sur la même idée : on la retrouvera
dans Unity, à la fin de l'Introduction à la 3D.
-->
