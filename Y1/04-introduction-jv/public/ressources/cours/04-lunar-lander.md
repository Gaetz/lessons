# Cours 04 — Lunar Lander : des objets à l'écran

> **Avant** : [Pong](01-pong.md) pour SDL3 et la boucle de jeu ; [De la `struct` à la classe](03-pokemon-classes.md) pour les classes et l'héritage.
>
> **Comment travailler** : un nouveau projet *Application console*, avec SDL3 installé comme pour Pong (section 1 du cours). Copie les images du dossier `lunar_images` **à côté de ton `main.cpp`**. Les dossiers `lunar_1_sonde` à `lunar_12_tableau_de_bord` contiennent le code complet de chaque étape, pour comparer.

Une sonde tombe vers la Lune. Le joueur peut la faire pencher et allumer son moteur. Il doit la poser sur la base, bien droite et en douceur.

![La sonde penche vers la base, moteur allumé, au milieu des étoiles](img/lunar-12-vol.png)

Dans *Pong*, on dessinait des rectangles, et tout était en variables globales. Dans *Pokémon*, on avait des classes, mais rien à l'écran. Ici, on réunit les deux : chaque chose visible devient un **objet**, qui sait se charger, se déplacer et se dessiner.

## 1. Étape 1 — afficher une image

On commence sans classe, comme dans *Pong* :

```cpp
#include <SDL3/SDL.h>

void inputs();
void update();
void draw(SDL_Renderer* renderer);

bool gameOver{ false };

SDL_Texture* landerTexture{ nullptr };
float landerX{ 370 };
float landerY{ 0 };
float landerW{ 0 };
float landerH{ 0 };

int main() {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* window = SDL_CreateWindow("Lunar Lander", 800, 600, 0);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);
    SDL_SetRenderVSync(renderer, 1);

    // Charger l'image de la sonde
    SDL_Surface* surface = SDL_LoadPNG("probe.png");
    landerTexture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_DestroySurface(surface);
    landerW = landerTexture->w;
    landerH = landerTexture->h;

    while (!gameOver) {
        inputs();
        update();
        draw(renderer);
    }

    SDL_DestroyTexture(landerTexture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
```

Et les trois fonctions de la boucle de jeu, après `main()` :

```cpp
void inputs() {
    SDL_Event event{};
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) {
            gameOver = true;
        }
    }
}

void update() {
}

void draw(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    SDL_FRect src{ 0, 0, landerW, landerH };
    SDL_FRect dst{ landerX, landerY, landerW, landerH };
    SDL_RenderTexture(renderer, landerTexture, &src, &dst);

    SDL_RenderPresent(renderer);
}
```

### Du fichier à l'écran

Charger une image se fait en trois lignes :

1. `SDL_LoadPNG` lit le fichier et crée une **surface** : l'image, rangée dans la mémoire de l'ordinateur.
2. `SDL_CreateTextureFromSurface` en fait une **texture** : la même image, prête à être dessinée très vite, en général par la carte graphique.
3. `SDL_DestroySurface` rend la surface, qui ne sert plus.

`surface` et `landerTexture` ont une étoile : ce sont des **cartes de visite**. Les images sont rangées chez SDL, et nous n'avons que leur adresse mémoire. La flèche suit la carte : `landerTexture->w` se lit « va à l'adresse de la carte, et lis la largeur ».

Pour dessiner, SDL demande deux rectangles : `src`, la partie de l'image à prendre (ici, toute l'image), et `dst`, l'endroit de la fenêtre où la poser.

`draw` reçoit `renderer` en paramètre. C'est une copie… de la **carte de visite**. Il n'y a toujours qu'un seul renderer, et la copie de la carte mène au même endroit.

> **Piège** : si `probe.png` n'est pas à côté de `main.cpp`, `SDL_LoadPNG` renvoie une carte vierge, `nullptr`. Le programme plante alors sur `landerTexture->w`, car la carte ne mène nulle part. Si ton programme plante au démarrage, vérifie d'abord où sont tes images, et l'orthographe de leur nom.

> **Essaie** : dans `dst`, remplace `landerW` et `landerH` par 200. Puis, dans `src`, remplace `landerH` par 32. Que fait SDL dans chaque cas ?

## 2. Étape 2 — tomber, pousser

Dans *Pong*, la balle avançait toujours à la même vitesse. Une chose qui tombe va **de plus en plus vite** : c'est sa vitesse elle-même qui change à chaque image. En haut du fichier, avant `gameOver` :

```cpp
const float ACCELERATION{ 0.04f };
const float THRUST{ -0.08f };

bool gameOver{ false };
bool keySpace{ false };
```

Sous `landerH` :

```cpp
float landerVY{ 0 };
```

Et dans `update()` :

```cpp
void update() {
    landerVY = landerVY + ACCELERATION;
    if (keySpace) {
        landerVY = landerVY + THRUST;
    }

    landerY = landerY + landerVY;
}
```

À chaque image, la gravité (`ACCELERATION`) ajoute un peu de vitesse vers le bas. Si le moteur est allumé, la poussée (`THRUST`) en retire deux fois plus. Puis la vitesse change la position, comme dans *Pong*.

Le moteur ne fait donc pas monter la sonde tout de suite : il **freine** d'abord la chute. C'est toute la difficulté du jeu.

### Une touche qu'on garde enfoncée

Dans *Pong*, la raquette avançait par à-coups, car on réagissait à l'appui. Ici, on veut savoir si la touche est enfoncée **en ce moment**. On retient cette information dans `keySpace`. Dans `inputs()`, à la suite du `if` de `SDL_EVENT_QUIT` :

```cpp
        else if (event.type == SDL_EVENT_KEY_DOWN) {
            if (event.key.scancode == SDL_SCANCODE_SPACE) {
                keySpace = true;
            }
        }
        else if (event.type == SDL_EVENT_KEY_UP) {
            if (event.key.scancode == SDL_SCANCODE_SPACE) {
                keySpace = false;
            }
        }
```

La touche s'enfonce : `true`. Elle se relâche : `false`. Entre les deux, `keySpace` reste vraie, et `update()` pousse la sonde à chaque image, sans à-coups.

> **Essaie** : essaie de garder la sonde immobile au milieu de l'écran. Puis change `THRUST` en `-0.05f` : pourquoi est-ce plus difficile ? Et avec `-0.03f` ?

## 3. Étape 3 — la classe `Sprite`

Pour afficher une seule sonde, il a fallu cinq variables (`landerTexture`, `landerX`, `landerY`, `landerW`, `landerH`), cinq lignes de chargement et trois lignes de dessin. Pour ajouter une étoile, il faudrait tout recopier.

Tu connais ce problème, et sa solution : une classe. Dans un jeu, une image qui a une position s'appelle un **sprite**.

### Deux fichiers par classe

Jusqu'ici, tout tenait dans `main.cpp`. Quand un programme grandit, on donne à chaque classe ses propres fichiers :

- `Sprite.h`, l'**en-tête** : la classe, avec ses cases et les prototypes de ses fonctions. C'est le sommaire.
- `Sprite.cpp` : les définitions des fonctions. C'est le contenu.

Dans Visual Studio : clic droit sur le projet, *Ajouter*, *Nouvel élément*, une fois pour chaque fichier. Voici `Sprite.h` :

```cpp
#pragma once

#include <SDL3/SDL.h>
#include <string>

class Sprite {
public:
    float x{ 0 };
    float y{ 0 };

    void load(SDL_Renderer* renderer, std::string path);
    void draw(SDL_Renderer* renderer);
    void clean();

private:
    SDL_Texture* texture{ nullptr };
    float w{ 0 };
    float h{ 0 };
};
```

Et `Sprite.cpp` :

```cpp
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
    SDL_RenderTexture(renderer, texture, &src, &dst);
}

// Rend l'image à SDL
void Sprite::clean() {
    SDL_DestroyTexture(texture);
}
```

Tu reconnais le code des étapes précédentes : il a seulement changé de place.

- `#include "Sprite.h"` recopie l'en-tête à cet endroit. Les **guillemets** veulent dire « un fichier de mon projet ».
- `#pragma once` évite que l'en-tête soit recopié deux fois dans le même fichier, ce que le compilateur refuserait.
- `path.c_str()` donne à SDL le texte sous la forme qu'elle attend.
- `x` et `y` sont publics : le jeu déplace les sprites. `texture`, `w` et `h` sont privés : seul le sprite s'en occupe.

### Dans `main.cpp`

Ajoute `#include "Sprite.h"` sous l'`#include` de SDL. Les cinq variables deviennent une seule :

```cpp
Sprite lander{};
```

Le chargement :

```cpp
    lander.load(renderer, "probe.png");
    lander.x = 370;
```

À la fin de `update()`, `landerY` devient `lander.y` :

```cpp
    lander.y = lander.y + landerVY;
```

Les trois lignes de dessin deviennent `lander.draw(renderer);`, et `SDL_DestroyTexture(landerTexture);` devient `lander.clean();`. Lance : rien n'a changé à l'écran. C'est le but : on a rangé, sans rien casser.

> **Essaie** : ajoute un deuxième sprite, avec l'image `star.png`, à la position de ton choix. Combien de lignes as-tu écrites ?

## 4. Étape 4 — un ciel d'étoiles

Voici où la classe devient rentable. Il faut `<cstdlib>`, `<ctime>` et `<vector>` en haut de `main.cpp`, puis, sous `lander` :

```cpp
std::vector<Sprite> stars;
```

Au tout début de `main()` :

```cpp
    srand(static_cast<unsigned int>(time(0)));
```

Après le chargement de la sonde :

```cpp
    for (int i = 0; i < 10; i++) {
        Sprite star{};
        star.load(renderer, "star.png");
        star.x = rand() % 800;
        star.y = rand() % 400;
        stars.push_back(star);
    }
```

Et dans `draw()`, **avant** la sonde, pour que les étoiles soient derrière :

```cpp
    for (Sprite star : stars) {
        star.draw(renderer);
    }
    lander.draw(renderer);
```

![La sonde et dix étoiles jaunes](img/lunar-4-etoiles.png)

`for (Sprite star : stars)` se lit « pour chaque étoile de la liste `stars` ». À chaque tour, `star` est une **photocopie** de l'étoile suivante. C'est plus court qu'un `for` avec un numéro, et pour dessiner, une copie suffit.

> **Essaie** : affiche 100 étoiles. Puis dessine la sonde avant les étoiles : que remarques-tu quand elle en croise une ?

## 5. Étape 5 — `Lander` est un `Sprite`

Il reste un intrus dans `main.cpp` : `landerVY`. Cette vitesse appartient à la sonde, mais on ne peut pas la ranger dans `Sprite`, car une étoile ne tombe pas.

On veut dire : « une sonde **est un** sprite, avec une vitesse et un moteur en plus ». C'est l'**héritage**. Dans un nouveau fichier `Lander.h` :

```cpp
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
```

Et dans `Lander.cpp` :

```cpp
#include "Lander.h"

// Fait tomber la sonde, ou la pousse si le moteur est allumé
void Lander::update() {
    vy = vy + ACCELERATION;
    if (engineOn) {
        vy = vy + THRUST;
    }

    y = y + vy;
}
```

`y` n'est pas écrit dans `Lander` : il vient de `Sprite`, avec `x`, `load`, `draw` et `clean`. On n'ajoute que ce qui est propre à la sonde.

Dans `main.cpp`, ajoute `#include "Lander.h"`, et retire ce qui a déménagé : les deux constantes, `keySpace` et `landerVY`. La sonde change de classe :

```cpp
Lander lander{};
```

Dans `inputs()`, la touche allume et éteint directement le moteur : `keySpace = true;` devient `lander.engineOn = true;`, et de même avec `false`. Quant à `update()`, il ne lui reste qu'une ligne :

```cpp
void update() {
    lander.update();
}
```

Le jeu ne dit plus **comment** la sonde tombe. Il lui dit de se mettre à jour, et elle sait le faire.

> **Essaie** : crée une deuxième sonde, `Lander lander2{};`, avec l'image `probe-player2.png`, à un autre endroit. Pense à la charger, la mettre à jour, la dessiner et la nettoyer. Sa chute est-elle liée à celle de la première ?

## 6. Étape 6 — la flamme

Quand le moteur est allumé, on veut voir une flamme. La sonde a donc deux images, et doit choisir laquelle dessiner. Elle ne se dessine plus comme un sprite ordinaire : il faut **remplacer** `draw`.

Dans `Sprite.h`, deux mots changent. `virtual` permet aux classes filles de remplacer `draw` :

```cpp
    virtual void draw(SDL_Renderer* renderer);
```

Et `private:` devient `protected:`, pour que `Lander` puisse lire `w` et `h`. La classe `Lander` devient :

```cpp
class Lander : public Sprite {
public:
    bool engineOn{ false };

    void load(SDL_Renderer* renderer);
    void update();
    void draw(SDL_Renderer* renderer) override;

private:
    float vy{ 0 };
    SDL_Texture* flameTexture{ nullptr };
};
```

Dans `Lander.cpp`, d'abord le chargement :

```cpp
// Charge les deux images de la sonde : moteur éteint, moteur allumé
void Lander::load(SDL_Renderer* renderer) {
    Sprite::load(renderer, "probe.png");

    SDL_Surface* surface = SDL_LoadPNG("probe-flame.png");
    flameTexture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_DestroySurface(surface);
}
```

Puis le dessin :

```cpp
// Dessine la sonde, avec la flamme si le moteur est allumé
void Lander::draw(SDL_Renderer* renderer) {
    if (engineOn) {
        SDL_FRect src{ 0, 0, w, h };
        SDL_FRect dst{ x, y, w, h };
        SDL_RenderTexture(renderer, flameTexture, &src, &dst);
    }
    else {
        Sprite::draw(renderer);
    }
}
```

`Sprite::load(...)` et `Sprite::draw(...)` veulent dire « la version de ma mère ». La fille peut remplacer une fonction, et se servir quand même de l'ancienne : pas besoin de recopier son code.

Dans `main.cpp`, une seule ligne change. La sonde connaît ses propres images, on ne lui donne plus de nom de fichier :

```cpp
    lander.load(renderer);
```

Et `lander.draw(renderer);` n'a pas bougé : c'est la sonde qui choisit son image.

![La sonde, moteur allumé](img/lunar-6-flamme.png)

> **Piège** : ne range pas la sonde dans la liste `stars`. C'est une liste de `Sprite` : la photocopie oublierait tout ce qui est propre à `Lander`, et la flamme ne s'afficherait jamais. C'est le même piège que `premierAttaquant = pikachu`.

> **Essaie** : retire `Sprite::load(renderer, "probe.png");` et lance. Que vois-tu, moteur éteint, puis allumé ? Pourquoi la flamme a-t-elle disparu elle aussi ?

## 7. Étape 7 — nettoyer

Compte les images qu'on a demandées à SDL : une pour la sonde, une pour la flamme, dix pour les étoiles. Cela fait **douze**. Combien en rend-on ? **Une seule**, dans `lander.clean()`.

Ici, ce n'est pas grave : en détruisant le renderer, SDL détruit aussi ses textures. Mais imagine un jeu avec cinquante niveaux, qui charge de nouvelles images à chaque fois sans jamais rendre les anciennes : la mémoire finirait par se remplir. Prends donc l'habitude : **ce que tu charges, tu le rends**.

La sonde a deux images à rendre. Dans `Sprite.h` :

```cpp
    virtual void clean();
```

Dans la classe `Lander`, sous `draw` :

```cpp
    void clean() override;
```

Dans `Lander.cpp` :

```cpp
// Rend les deux images à SDL
void Lander::clean() {
    SDL_DestroyTexture(flameTexture);
    Sprite::clean();
}
```

Et à la fin de `main()`, avant `SDL_DestroyRenderer` :

```cpp
    lander.clean();
    for (Sprite star : stars) {
        star.clean();
    }
```

### Copier une carte de visite

Quelque chose devrait te surprendre. `star` est une **photocopie** de l'étoile. Comment nettoyer une copie peut-il rendre la vraie image ?

Regarde ce que contient un `Sprite` : `x`, `y`, `w`, `h`, et `texture`, qui n'est pas une image, mais une **carte de visite** vers une image, créée par SDL et gardée chez elle jusqu'à ce qu'on la rende, comme la fenêtre de *Pong*. Photocopier le sprite, c'est donc photocopier la carte. On a alors deux cartes, mais **toujours une seule image**.

| Sur la copie, on… | Effet |
|---|---|
| change `x` | seule la copie bouge, l'original reste en place |
| appelle `draw` | les deux cartes mènent à la même image : elle se dessine |
| appelle `clean` | l'image est détruite **pour tout le monde** |

Après `clean`, toutes les cartes qui menaient à cette image sont **périmées** : l'endroit est vide. C'est pourquoi on nettoie une seule fois, tout à la fin, quand plus personne ne dessine.

> **Essaie** : dans `draw()`, ajoute `star.x = star.x + 1;` avant `star.draw(renderer);`. Les étoiles devraient défiler… et pourtant non. Pourquoi ? Déplace-les plutôt dans `update()`, avec un `for` à numéro et `stars[i].x`.

## 8. Étape 8 — tourner

Pour l'instant, la sonde monte et descend, c'est tout. Pour se diriger, elle doit d'abord pouvoir **pencher**.

N'importe quelle image peut être tournée, pas seulement celle de la sonde : l'angle va donc dans `Sprite`. Sous `y`, dans `Sprite.h` :

```cpp
    float angle{ 0 };       // en degrés, dans le sens des aiguilles d'une montre
```

À 0, la sonde est droite. À 90, elle est couchée vers la droite ; à -90, vers la gauche. Dans `Sprite::draw`, une autre fonction de SDL sait dessiner une image tournée :

```cpp
    SDL_RenderTextureRotated(renderer, texture, &src, &dst,
                             angle, nullptr, SDL_FLIP_NONE);
```

Il y a trois informations de plus : l'angle, le point autour duquel tourner (`nullptr` : le centre de l'image), et un effet miroir (`SDL_FLIP_NONE` : aucun). Fais le même changement dans `Lander::draw`, avec `flameTexture`.

### Les commandes

Tourner marche comme le moteur : un `bool` par touche. Dans `Lander.h`, une constante sous `THRUST` :

```cpp
const float ROTATION_SPEED{ 2 };
```

Et deux cases publiques sous `engineOn` :

```cpp
    bool turningLeft{ false };
    bool turningRight{ false };
```

Dans `inputs()`, sous le `if` de la barre d'espace, côté `SDL_EVENT_KEY_DOWN` :

```cpp
            if (event.key.scancode == SDL_SCANCODE_LEFT) {
                lander.turningLeft = true;
            }
            if (event.key.scancode == SDL_SCANCODE_RIGHT) {
                lander.turningRight = true;
            }
```

Et la même chose avec `false`, côté `SDL_EVENT_KEY_UP`. Enfin, au début de `Lander::update` :

```cpp
    // Tourner
    if (turningLeft) {
        angle = angle - ROTATION_SPEED;
    }
    if (turningRight) {
        angle = angle + ROTATION_SPEED;
    }

    // Garder l'angle entre -180 et 180
    if (angle > 180) {
        angle = angle - 360;
    }
    if (angle < -180) {
        angle = angle + 360;
    }
```

À quoi servent les deux derniers `if` ? Après un tour complet, la sonde est de nouveau droite, mais son angle vaudrait 360. Or on voudra bientôt vérifier qu'il est « proche de 0 ». Un tour complet ne change rien à l'image : on peut donc ajouter ou retirer 360 quand on veut.

> **Essaie** : fais tourner les étoiles sur elles-mêmes. Faut-il créer une classe `Star` ? Attention : il faut modifier les vraies étoiles, pas leurs copies.

## 9. Étape 9 — pousser dans la direction de la sonde

Penche la sonde et allume le moteur : elle monte **tout droit**, alors que sa flamme part de travers. Le moteur doit pousser dans la direction où la sonde pointe.

Cette poussée se partage en deux : une partie vers le **haut**, et une partie vers le **côté**. Plus la sonde penche, plus la part du côté grandit, et plus celle du haut diminue.

![La poussée, en orange, se partage en une part vers le haut, avec le cosinus, et une part vers la droite, avec le sinus](img/lunar-9-poussee.svg)

Deux fonctions donnent ces parts : le **cosinus** et le **sinus**.

| Angle | La sonde… | `cos` : part vers le haut | `sin` : part vers la droite |
|---|---|---|---|
| 0° | est droite | 1 (tout) | 0 (rien) |
| 45° | penche à droite | 0,71 | 0,71 |
| 90° | est couchée à droite | 0 (rien) | 1 (tout) |
| -90° | est couchée à gauche | 0 (rien) | -1 (tout, vers la gauche) |
| 180° | a la tête en bas | -1 (tout, vers le bas) | 0 (rien) |

Tu n'as pas à calculer ces nombres : l'ordinateur le fait. Retiens ce qu'ils veulent dire : **quelle part de la poussée va dans chaque direction**.

La sonde a maintenant besoin d'une vitesse horizontale. Dans `Lander.h`, au-dessus de `vy` :

```cpp
    float vx{ 0 };
```

`THRUST` devient la **force** du moteur, donc un nombre positif. C'est le calcul qui donnera la direction :

```cpp
const float THRUST{ 0.08f };
```

Ajoute `#include <cmath>` en haut de `Lander.cpp`, et change la fin de `Lander::update` :

```cpp
    vy = vy + ACCELERATION;
    if (engineOn) {
        float radians = angle * SDL_PI_F / 180;
        vx = vx + THRUST * std::sin(radians);
        vy = vy - THRUST * std::cos(radians);
    }

    x = x + vx;
    y = y + vy;
```

- **Les radians** : `std::sin` et `std::cos` ne comptent pas en degrés, mais en **radians**, où un demi-tour vaut π (environ 3,14) au lieu de 180. La première ligne fait la conversion.
- **Le signe moins** de `vy` : `y` augmente vers le bas, donc pousser vers le haut, c'est **enlever** de la vitesse.
- **La gravité** ne dépend pas de l'angle : elle tire toujours vers le bas.

Lance, penche un peu à droite, pousse. La sonde part en biais. Relâche tout : elle continue de glisser. Dans l'espace, rien ne la freine. Pour s'arrêter, il faut pencher de l'autre côté, et pousser encore.

> **Piège** : si tu oublies la conversion, le programme compile, mais la sonde part dans des directions absurdes. Quand un sinus ou un cosinus donne n'importe quoi, vérifie d'abord les radians.

> **Essaie** : pars vers la droite, puis arrête-toi avant le bord de l'écran. Ensuite, échange `std::sin` et `std::cos` dans le code : que fait la sonde quand elle est droite ?

## 10. Étape 10 — la base

Il faut un endroit où se poser. La base est un simple rectangle, comme les raquettes de *Pong*. Dans `main.cpp`, sous `stars` :

```cpp
SDL_FRect base{ 0, 570, 120, 30 };
```

Elle fait 120 de large et 30 de haut, et elle est posée en bas de la fenêtre : 570 + 30 = 600. Sa position horizontale est tirée au hasard. Après le chargement de la sonde :

```cpp
    base.x = rand() % 680;
```

Pourquoi 680 ? `base.x` est son bord **gauche**. Avec une largeur de 120, elle dépasserait à droite au-delà de 800 - 120 = 680.

Dans `draw()`, entre les étoiles et la sonde :

```cpp
    SDL_SetRenderDrawColor(renderer, 150, 150, 150, 255);
    SDL_RenderFillRect(renderer, &base);
```

> **Essaie** : déplace `base.x = rand() % 680;` au-dessus de `srand(...)`. Lance trois fois le jeu : que remarques-tu ? Remets la ligne à sa place.

## 11. Étape 11 — alunir ou s'écraser

Quand la sonde touche la base, l'alunissage est réussi si :

1. elle est **entièrement sur la base** ;
2. elle descend **doucement** ;
3. elle est **presque droite**.

Sinon, c'est un crash. C'est aussi un crash si elle touche le bas de la fenêtre à côté de la base.

### Interroger la sonde

Les conditions 2 et 3 concernent la sonde, et `vy` est privée. Plutôt que de l'ouvrir à tout le monde, on pose la question à la sonde : « peux-tu te poser ? ». Dans `Lander.h`, les limites, sous les autres constantes :

```cpp
const float MAX_LANDING_SPEED{ 1 };
const float MAX_LANDING_ANGLE{ 10 };
```

Puis, sous `clean`, le prototype `bool canLand();`, et sa définition dans `Lander.cpp` :

```cpp
// Vrai si la sonde est assez lente et assez droite pour se poser
bool Lander::canLand() {
    bool slow = vy < MAX_LANDING_SPEED;
    bool straight = angle > -MAX_LANDING_ANGLE && angle < MAX_LANDING_ANGLE;
    return slow && straight;
}
```

« Proche de 0 » veut dire entre -10 et 10. C'est ici que sert le travail de l'étape 8 : sans lui, une sonde droite après un tour complet aurait un angle de 360, et serait refusée.

### Toucher la base

Pour la collision, on reprend `nonColliding` et `colliding` de *Pong* : copie leurs prototypes et leurs définitions dans `main.cpp`. Elles comparent deux `SDL_FRect`. Il faut donc demander à la sonde son rectangle. Comme tout sprite en a un, la fonction va dans `Sprite` : le prototype `SDL_FRect getRect();` dans `Sprite.h`, et dans `Sprite.cpp` :

```cpp
// Renvoie le rectangle occupé par le sprite
SDL_FRect Sprite::getRect() {
    SDL_FRect rect{ x, y, w, h };
    return rect;
}
```

Elle renvoie une **copie** : on peut l'examiner sans risquer de déplacer la sonde. Ce rectangle ne tourne pas avec l'image. C'est une approximation, suffisante ici, puisqu'il faut être presque droit pour réussir.

### Le verdict

Dans `main.cpp`, deux variables sous `gameOver` :

```cpp
bool landed{ false };
bool crashed{ false };
```

Et `update()` devient l'arbitre du jeu :

```cpp
void update() {
    // La partie est finie : plus rien ne bouge
    if (landed || crashed) {
        return;
    }

    lander.update();

    SDL_FRect rect = lander.getRect();
    if (colliding(base, rect)) {
        bool onBase = rect.x >= base.x && rect.x + rect.w <= base.x + base.w;
        if (onBase && lander.canLand()) {
            landed = true;
        }
        else {
            crashed = true;
        }
    }
    else if (rect.y + rect.h > 600) {
        crashed = true;
    }
}
```

- `return;` quitte la fonction tout de suite : une fois la partie finie, la sonde reste figée.
- `onBase` vérifie les deux côtés : le bord gauche de la sonde n'est pas avant celui de la base, et son bord droit n'est pas après.

Pour voir le résultat, la base change de couleur. Dans `draw()`, la ligne de couleur grise devient :

```cpp
    if (landed) {
        SDL_SetRenderDrawColor(renderer, 0, 200, 0, 255);
    }
    else if (crashed) {
        SDL_SetRenderDrawColor(renderer, 200, 0, 0, 255);
    }
    else {
        SDL_SetRenderDrawColor(renderer, 150, 150, 150, 255);
    }
```

> **Essaie** : trop difficile ? Change **une seule** limite, la vitesse, l'angle ou la largeur de la base, et refais cinq essais. Laquelle aide le plus ?

## 12. Étape 12 — le tableau de bord, et rejouer

Le jeu est complet, mais injuste : il juge la vitesse et l'angle, sans que le joueur les connaisse. Et pour retenter sa chance, il faut relancer le programme.

### Le tableau de bord

Le jeu doit lire la vitesse, sans pouvoir la changer : c'est un `get`, comme pour les PV. Dans `Lander.h`, sous `canLand` :

```cpp
    void reset();
    float getVy() { return vy; }
```

Dans `main.cpp`, ajoute les prototypes `drawDashboard` et `resetGame`, puis :

```cpp
// Affiche la vitesse, l'angle et le résultat
void drawDashboard(SDL_Renderer* renderer) {
    // Vert si la sonde peut se poser, rouge sinon
    if (lander.canLand()) {
        SDL_SetRenderDrawColor(renderer, 0, 200, 0, 255);
    }
    else {
        SDL_SetRenderDrawColor(renderer, 200, 0, 0, 255);
    }

    SDL_SetRenderScale(renderer, 2, 2);
    SDL_RenderDebugTextFormat(renderer, 10, 10, "Vitesse : %.1f", lander.getVy());
    SDL_RenderDebugTextFormat(renderer, 10, 25, "Angle   : %.0f", lander.angle);

    if (landed) {
        SDL_RenderDebugText(renderer, 110, 140, "Alunissage reussi ! (R)");
    }
    else if (crashed) {
        SDL_RenderDebugText(renderer, 160, 140, "Crash ! (R)");
    }
    SDL_SetRenderScale(renderer, 1, 1);
}
```

Appelle-la dans `draw()`, juste après `lander.draw(renderer);`.

![En vol, la sonde penche à gauche vers la base ; le tableau de bord est rouge](img/lunar-12-vol.png)

- `SDL_RenderDebugText` écrit un texte avec une petite police fournie par SDL. Elle ne connaît pas les accents.
- `SDL_RenderDebugTextFormat` y ajoute un nombre : `%.1f` est remplacé par la vitesse, avec un chiffre après la virgule, et `%.0f` par l'angle, sans virgule.
- `SDL_SetRenderScale(renderer, 2, 2)` agrandit deux fois tout ce qu'on dessine ensuite, **positions comprises** : 10 devient 20. On remet l'échelle à 1 à la fin, sinon l'image suivante serait agrandie aussi.
- `canLand()` sert une deuxième fois. La couleur et le verdict suivent la même règle, écrite à un seul endroit : le tableau de bord ne peut pas mentir.

### Rejouer

Rejouer, c'est tout remettre au départ. La sonde s'occupe d'elle-même, dans `Lander.cpp` :

```cpp
// Remet la sonde à son point de départ
void Lander::reset() {
    x = 370;
    y = 0;
    vx = 0;
    vy = 0;
    angle = 0;
}
```

Et le jeu s'occupe du reste, dans `main.cpp` :

```cpp
// Commence une nouvelle partie
void resetGame() {
    lander.reset();
    base.x = rand() % 680;
    landed = false;
    crashed = false;
}
```

Dans `inputs()`, avec les autres touches enfoncées :

```cpp
            if (event.key.scancode == SDL_SCANCODE_R) {
                resetGame();
            }
```

Enfin, dans `main()`, remplace les lignes `lander.x = 370;` et `base.x = rand() % 680;` par un appel à `resetGame();`. La première partie commence ainsi exactement comme les suivantes. Les images, elles, ne sont pas rechargées : elles sont déjà là.

![La sonde posée sur la base verte : alunissage réussi](img/lunar-12-pose.png)

> **Essaie** : mets `vx = 0;` en commentaire dans `reset()`. Écrase-toi en allant vite vers la droite, puis rejoue. Que se passe-t-il ? C'est un bug très courant : une seule case oubliée.

## Exercices

1. **Lire avant de lancer** — la sonde part avec `vy` à 0, moteur éteint. Que vaut `vy` après une image ? Après trois ? Et `y` après trois images ?

2. **Prévoir** — sans lancer le jeu : la sonde est couchée à 90°, moteur allumé. Que deviennent `vx` et `vy` à chaque image ? Arrête-t-elle de tomber ?

3. **Glisser, c'est tomber** — on peut aujourd'hui réussir en arrivant très vite **de côté**. Ajoute une limite sur `vx` dans `canLand`. Attention : `vx` peut être négative. Affiche aussi `vx` au tableau de bord.

4. **Le tour de l'écran** — quand la sonde sort à gauche, elle revient à droite, et inversement. Dans quelle fonction l'écrire ?

5. **Le carburant** — la sonde part avec 300 unités, et chaque image de poussée en coûte une. À zéro, le moteur ne répond plus. Dans quelle classe ranger `fuel` ? Public ou privé ? Pense à `reset()` et au tableau de bord.

6. **Une seule image pour toutes les étoiles** — on charge dix fois le même fichier. Charge un seul `Sprite`, et range dix **copies** dans la liste, avec des positions différentes. Pourquoi est-ce que cela marche ? Combien de fois faut-il alors appeler `clean` ?

7. **Des niveaux** — à chaque alunissage réussi, la partie suivante a une base un peu plus étroite. Après un crash, elle reprend sa largeur de départ. Quelle est la plus petite largeur possible ?

8. **Deux joueurs** *(plus costaud)* — une course à l'alunissage, avec `probe-player2.png` pour la deuxième sonde, et d'autres touches. Comment faire pour que chaque `Lander` ait sa propre image, sans écrire deux classes ? Les variables `landed` et `crashed` sont-elles encore au bon endroit ?

## Ce qu'il faut retenir

- Une image passe du fichier à la **surface**, puis à la **texture**, que l'on dessine.
- L'**accélération** change la vitesse, et la vitesse change la position.
- Pour une touche maintenue, on retient son état dans un `bool` : vrai à l'appui, faux au relâchement.
- Un **sprite** est une image avec une position et un angle. La classe sait se charger, se dessiner et se nettoyer ; le jeu n'a plus qu'à le lui demander.
- Une classe, deux fichiers : le `.h` pour le sommaire, le `.cpp` pour le contenu.
- `Lander` **est un** `Sprite` : il hérite de tout, ajoute sa vitesse et remplace `draw`. `Sprite::draw` appelle la version de la mère.
- Copier un objet qui contient une **carte de visite** copie la carte, pas ce qu'il y a au bout.
- Ce qu'on charge, on le rend, **une seule fois**.
- Le **cosinus** et le **sinus** partagent une poussée entre le haut et le côté. Ils comptent en **radians**.
- On **pose une question** à l'objet (`canLand()`) au lieu d'aller fouiller dans ses cases. La règle reste à un seul endroit.
- Pour rejouer, il faut remettre **toutes** les cases au départ.

En trois cours, tu es passé de rectangles et de variables globales à un vrai jeu, avec des objets qui se débrouillent seuls. Les moteurs de jeu reposent sur la même idée : tu la retrouveras dans Unity, dans l'*Introduction à la 3D*.
