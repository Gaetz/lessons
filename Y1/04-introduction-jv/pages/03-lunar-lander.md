---
layout: section
breadcrumb: 3 — Lunar Lander
---

# Lunar Lander

Des objets à l'écran, en douze étapes

<!--
Deux parties : d'abord les objets (étapes 1 à 7), puis le jeu (étapes 8 à 12).
Pong avait un écran sans objets, Pokémon des objets sans écran : on réunit les
deux.
-->

---
layout: split
breadcrumb: 3 — Lunar Lander
---

# Se poser, droit et en douceur

Le joueur fait pencher la sonde et allume son moteur.

<div v-click class="mt-5 text-base">

Chaque chose visible devient un **objet**, qui sait se charger, se déplacer et se dessiner.

</div>

<div v-click class="mt-5 text-base">

**Pour commencer** : un projet SDL3, comme pour Pong, et les images **à côté de `main.cpp`**.

</div>

::right::

<div>
<ZoomImage src="/ressources/cours/img/lunar-12-vol.png" alt="La sonde penche vers la base, moteur allumé, au milieu des étoiles" class="w-full object-contain" />
</div>

<p class="ndp-credit">📄 images : <a href="/ressources/lunar_images/probe.png" download>probe.png</a> · <a href="/ressources/lunar_images/probe-flame.png" download>probe-flame.png</a> · <a href="/ressources/lunar_images/probe-player2.png" download>probe-player2.png</a> · <a href="/ressources/lunar_images/star.png" download>star.png</a></p>

<!--
Jouer une partie avant de commencer (lunar_12_tableau_de_bord), et se crasher.
Demander la liste des objets : la sonde, les étoiles, la base. Lesquels se
ressemblent ?
SDL 3.4 ou plus récent est nécessaire, pour SDL_LoadPNG.
-->

---
layout: split
breadcrumb: 3 — Lunar Lander / Étape 1
---

# Étape 1 — Du fichier à l'écran

<div class="mt-4 text-base">

1. `SDL_LoadPNG` lit le fichier et crée une **surface** : l'image, en mémoire
2. On en fait une **texture** : la même image, prête à être dessinée très vite
3. La surface ne sert plus : on la rend

</div>

<div v-click class="mt-4 text-base">

`landerTexture->w` : va à l'adresse de la carte, et lis la largeur.

</div>

::right::

```cpp
SDL_Texture* landerTexture{ nullptr };
float landerX{ 370 };
float landerY{ 0 };
float landerW{ 0 };
float landerH{ 0 };
```

```cpp {2|3|4|5-6|all}
// Charger l'image de la sonde
SDL_Surface* surface = SDL_LoadPNG("probe.png");
landerTexture = SDL_CreateTextureFromSurface(renderer, surface);
SDL_DestroySurface(surface);
landerW = landerTexture->w;
landerH = landerTexture->h;
```

<!--
On commence sans classe, en variables globales, comme dans Pong.
Surface et texture sont dans le tas : deux Create, deux Destroy.
La texture est en général dans la mémoire de la carte graphique.
-->

---
layout: split
breadcrumb: 3 — Lunar Lander / Étape 1
---

# La même boucle que Pong

<div class="mt-4 text-base">

- On passe `renderer` à `draw` : c'est une copie… de la **carte de visite**
- Il n'y a toujours qu'un seul renderer

</div>

<div v-click class="mt-5 text-base">

**Piège** : si `probe.png` est introuvable, `SDL_LoadPNG` renvoie une carte vierge, et le programme plante sur `landerTexture->w`.

</div>

::right::

```cpp
int main() {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* window = SDL_CreateWindow("Lunar Lander", 800, 600, 0);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);
    SDL_SetRenderVSync(renderer, 1);
```

```cpp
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

<!--
Le chargement de la diapo précédente se place entre les deux blocs.
Si le programme plante au démarrage : vérifier d'abord où sont les images, et
l'orthographe de leur nom.
-->

---
layout: split
breadcrumb: 3 — Lunar Lander / Étape 1
---

# Poser l'image

<div class="mt-4 text-base">

- `src` : la partie de l'image à prendre. Ici, tout
- `dst` : l'endroit de la fenêtre où la poser

</div>

<div class="essai">

**Essaie** : dans `dst`, remplace `landerW` et `landerH` par 200. Puis, dans `src`, remplace `landerH` par 32. Que fait SDL dans chaque cas ?

</div>

::right::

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
```

```cpp
void draw(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    SDL_FRect src{ 0, 0, landerW, landerH };
    SDL_FRect dst{ landerX, landerY, landerW, landerH };
    SDL_RenderTexture(renderer, landerTexture, &src, &dst);

    SDL_RenderPresent(renderer);
}
```

<p class="ndp-credit">📄 <a href="/ressources/lunar_1_sonde/main.cpp" download>main.cpp de l'étape 1</a></p>

<!--
Les prototypes sont au-dessus de main(), avec bool gameOver{ false };
Essaie : l'image est agrandie ; puis seule sa moitié haute est prise, et
étirée pour remplir dst.
-->

---
layout: split
breadcrumb: 3 — Lunar Lander / Étape 2
---

# Étape 2 — Tomber, pousser

Une chose qui tombe va **de plus en plus vite** : c'est la vitesse elle-même qui change.

<div class="mt-4 text-base">

- La **gravité** ajoute un peu de vitesse vers le bas
- Le **moteur** en retire deux fois plus
- La **vitesse** change la position, comme dans Pong

</div>

<div v-click class="mt-4 text-base">

Le moteur ne fait pas monter tout de suite : il **freine** d'abord.

</div>

::right::

```cpp
const float ACCELERATION{ 0.04f };
const float THRUST{ -0.08f };

bool gameOver{ false };
bool keySpace{ false };
```

```cpp
float landerVY{ 0 };
```

```cpp {2|3-5|7|all}
void update() {
    landerVY = landerVY + ACCELERATION;
    if (keySpace) {
        landerVY = landerVY + THRUST;
    }

    landerY = landerY + landerVY;
}
```

<!--
Accélération → vitesse → position. Le faire dire avec une voiture :
l'accélérateur change la vitesse, la vitesse change l'endroit.
THRUST est négatif, car y augmente vers le bas.
-->

---
layout: split
breadcrumb: 3 — Lunar Lander / Étape 2
---

# Une touche qu'on garde enfoncée

Dans Pong, la raquette avançait par à-coups : on réagissait à l'**appui**.

<div class="mt-4 text-base">

Ici, on veut savoir si la touche est enfoncée **en ce moment** : on le retient dans un `bool`.

</div>

<div class="essai">

**Essaie** : garde la sonde immobile au milieu de l'écran. Puis change `THRUST` en `-0.05f` : pourquoi est-ce plus difficile ? Et avec `-0.03f` ?

</div>

::right::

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

<p class="ndp-credit">📄 <a href="/ressources/lunar_2_gravite/main.cpp" download>main.cpp de l'étape 2</a></p>

<!--
À la suite du if de SDL_EVENT_QUIT, dans inputs().
Essaie : à -0.05, le moteur ne gagne que 0,01 sur la gravité, le freinage est
très lent. À -0.03, il est plus faible que la gravité : on tombe toujours.
-->

---
layout: split
breadcrumb: 3 — Lunar Lander / Étape 3
---

# Étape 3 — La classe `Sprite`

<div class="mt-4 text-base">

Pour **une** sonde : cinq variables, cinq lignes de chargement, trois de dessin. Et pour dix étoiles ?

</div>

<div v-click class="mt-4 text-base">

Un **sprite** : une image qui a une position. Deux fichiers par classe :

- le `.h` : le **sommaire**
- le `.cpp` : le **contenu**

</div>

<div v-click class="mt-4 text-base">

`x` et `y` sont publics, le jeu déplace les sprites. Le reste ne regarde que lui.

</div>

::right::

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

<!--
Sprite.h. Dans Visual Studio : clic droit sur le projet, Ajouter, Nouvel
élément, une fois par fichier.
#pragma once : évite que l'en-tête soit recopié deux fois dans le même fichier.
-->

---
layout: split
breadcrumb: 3 — Lunar Lander / Étape 3
---

# `Sprite.cpp` — le même code, rangé

<div class="mt-4 text-base">

- `#include "Sprite.h"`, avec des **guillemets** : un fichier de mon projet
- `path.c_str()` donne à SDL le texte sous la forme qu'elle attend
- Tout le reste vient des étapes 1 et 2

</div>

::right::

```cpp {1|3-10|12-17|19-22|all}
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

<!--
Comparer ligne à ligne avec l'étape 1 : landerTexture devient texture,
landerX devient x...
-->

---
layout: split
breadcrumb: 3 — Lunar Lander / Étape 3
---

# Dans `main.cpp`

<div class="mt-4 text-base">

- Cinq variables deviennent **une**
- Le dessin devient `lander.draw(renderer);`
- La destruction devient `lander.clean();`

</div>

<div v-click class="mt-4 text-base">

À l'écran, **rien n'a changé**. C'est le but : ranger sans rien casser.

</div>

<div v-click class="essai">

**Essaie** : ajoute un deuxième sprite, avec l'image `star.png`, à la position de ton choix. Combien de lignes as-tu écrites ?

</div>

::right::

```cpp
Sprite lander{};
```

```cpp
lander.load(renderer, "probe.png");
lander.x = 370;
```

```cpp
lander.y = lander.y + landerVY;
```

<p class="ndp-credit">📄 étape 3 : <a href="/ressources/lunar_3_sprite/main.cpp" download>main.cpp</a> · <a href="/ressources/lunar_3_sprite/Sprite.h" download>Sprite.h</a> · <a href="/ressources/lunar_3_sprite/Sprite.cpp" download>Sprite.cpp</a></p>

<!--
Ajouter #include "Sprite.h" sous l'include de SDL. Le dernier bloc est la fin
de update().
Essaie : cinq ou six lignes, dont une par rôle : créer, charger, placer,
dessiner, nettoyer.
-->

---
layout: split
breadcrumb: 3 — Lunar Lander / Étape 4
---

# Étape 4 — Un ciel d'étoiles

<div class="mt-4 text-base">

- Une liste de `Sprite`, remplie dans un `for`
- `for (Sprite star : stars)` : « pour chaque étoile de la liste »
- `star` est une **photocopie** : pour dessiner, une copie suffit

</div>

<div class="essai">

**Essaie** : affiche 100 étoiles. Puis dessine la sonde **avant** les étoiles : que remarques-tu quand elle en croise une ?

</div>

::right::

```cpp
std::vector<Sprite> stars;
```

```cpp
for (int i = 0; i < 10; i++) {
    Sprite star{};
    star.load(renderer, "star.png");
    star.x = rand() % 800;
    star.y = rand() % 400;
    stars.push_back(star);
}
```

```cpp
for (Sprite star : stars) {
    star.draw(renderer);
}
lander.draw(renderer);
```

<p class="ndp-credit">📄 étape 4 : <a href="/ressources/lunar_4_etoiles/main.cpp" download>main.cpp</a> · <a href="/ressources/lunar_4_etoiles/Sprite.h" download>Sprite.h</a> · <a href="/ressources/lunar_4_etoiles/Sprite.cpp" download>Sprite.cpp</a></p>

<!--
Voici où la classe devient rentable. Ajouter <cstdlib>, <ctime>, <vector>, et
au début de main() : srand(static_cast<unsigned int>(time(0)));
Essaie : l'étoile passe devant la sonde. Ce qu'on dessine en dernier est
devant.
-->

---
layout: split
breadcrumb: 3 — Lunar Lander / Étape 5
---

# Étape 5 — `Lander` est un `Sprite`

Il reste un intrus dans `main.cpp` : `landerVY`.

<div class="mt-4 text-base">

<v-clicks>

- Elle appartient à la sonde…
- … mais pas à `Sprite` : une étoile ne tombe pas
- Une sonde **est un** sprite, avec une vitesse et un moteur en plus

</v-clicks>

</div>

::right::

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

<!--
Un nouveau fichier, Lander.h.
Même test que pour Pikachu : la phrase « une sonde est un sprite » est vraie.
-->

---
layout: split
breadcrumb: 3 — Lunar Lander / Étape 5
---

# Le jeu ne dit plus comment

<div class="mt-4 text-base">

- `y` n'est pas écrit dans `Lander` : il vient de `Sprite`
- Dans `main.cpp`, on retire les constantes, `keySpace` et `landerVY`
- La touche allume **directement** le moteur : `lander.engineOn = true;`
- Le jeu dit à la sonde de se mettre à jour. **Elle sait le faire.**

</div>

<div class="essai">

**Essaie** : crée une deuxième sonde, `Lander lander2{};`, avec `probe-player2.png`. Sa chute est-elle liée à celle de la première ?

</div>

::right::

```cpp
// Fait tomber la sonde, ou la pousse si le moteur est allumé
void Lander::update() {
    vy = vy + ACCELERATION;
    if (engineOn) {
        vy = vy + THRUST;
    }

    y = y + vy;
}
```

```cpp
Lander lander{};
```

```cpp
void update() {
    lander.update();
}
```

<p class="ndp-credit">📄 étape 5 : <a href="/ressources/lunar_5_lander/main.cpp" download>main.cpp</a> · <a href="/ressources/lunar_5_lander/Sprite.h" download>Sprite.h</a> · <a href="/ressources/lunar_5_lander/Sprite.cpp" download>Sprite.cpp</a> · <a href="/ressources/lunar_5_lander/Lander.h" download>Lander.h</a> · <a href="/ressources/lunar_5_lander/Lander.cpp" download>Lander.cpp</a></p>

<!--
Lander.cpp commence par #include "Lander.h" ; l'ajouter aussi dans main.cpp.
engineOn = false; au relâchement.
Essaie : non. Chaque objet a sa vitesse et son moteur. Penser à la charger, la
placer, la mettre à jour, la dessiner et la nettoyer.
-->

---
layout: split
breadcrumb: 3 — Lunar Lander / Étape 6
---

# Étape 6 — La flamme

La sonde a **deux images**, et choisit laquelle dessiner. Il faut remplacer `draw`.

<div class="mt-4 text-base">

Dans `Sprite.h`, deux mots changent :

- `virtual` : les filles peuvent remplacer `draw`
- `private:` devient `protected:`, pour que `Lander` lise `w` et `h`

</div>

<div class="mt-4">

```cpp
virtual void draw(SDL_Renderer* renderer);
```

</div>

::right::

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

<!--
Mêmes mots que dans Pokémon : virtual dans la mère, override dans la fille,
protected pour la famille. Faire deviner avant d'afficher.
-->

---
layout: split
breadcrumb: 3 — Lunar Lander / Étape 6
---

# « La version de ma mère »

<div class="mt-4 text-base">

- `Sprite::load`, `Sprite::draw` : la fille remplace une fonction, et **se sert quand même de l'ancienne**
- Dans `main.cpp`, la sonde connaît ses images : `lander.load(renderer);`
- `lander.draw(renderer);` n'a pas bougé

</div>

::right::

```cpp {3|5-7|all}
// Charge les deux images de la sonde : moteur éteint, moteur allumé
void Lander::load(SDL_Renderer* renderer) {
    Sprite::load(renderer, "probe.png");

    SDL_Surface* surface = SDL_LoadPNG("probe-flame.png");
    flameTexture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_DestroySurface(surface);
}
```

```cpp {3-7|8-10|all}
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

<!--
Dans Lander.cpp. Pas besoin de recopier le code de Sprite.
-->

---
layout: split
breadcrumb: 3 — Lunar Lander / Étape 6
---

# C'est la sonde qui choisit

<div class="mt-2 text-base">

**Piège** : ne range pas la sonde dans `stars`. La photocopie oublierait tout ce qui est propre à `Lander`, comme `premierAttaquant = pikachu`.

</div>

<div class="essai">

**Essaie** : retire `Sprite::load(renderer, "probe.png");` et lance. Que vois-tu, moteur éteint, puis allumé ? Pourquoi la flamme a-t-elle disparu elle aussi ?

</div>

::right::

<div>
<ZoomImage src="/ressources/cours/img/lunar-6-flamme.png" alt="La sonde, moteur allumé, au milieu des étoiles" class="w-full object-contain" />
</div>

<p class="ndp-credit">📄 étape 6 : <a href="/ressources/lunar_6_flamme/main.cpp" download>main.cpp</a> · <a href="/ressources/lunar_6_flamme/Sprite.h" download>Sprite.h</a> · <a href="/ressources/lunar_6_flamme/Sprite.cpp" download>Sprite.cpp</a> · <a href="/ressources/lunar_6_flamme/Lander.h" download>Lander.h</a> · <a href="/ressources/lunar_6_flamme/Lander.cpp" download>Lander.cpp</a></p>

<!--
Essaie : rien du tout. C'est Sprite::load qui remplit w et h : sans elle, ils
valent 0, et la flamme est dessinée dans un rectangle de taille nulle.
-->

---
layout: split
breadcrumb: 3 — Lunar Lander / Étape 7
---

# Étape 7 — Douze chargées, une rendue

<div class="mt-4 text-base">

La sonde, la flamme, dix étoiles : **douze** images dans le tas. On n'en rend qu'**une**.

</div>

<div v-click class="mt-4 text-base">

**Ce que tu charges, tu le rends.**

</div>

<div v-click class="mt-4 text-base">

Mais `star` est une **photocopie**. Comment peut-elle rendre la vraie image ?

</div>

::right::

```cpp
virtual void clean();
```

```cpp
void clean() override;
```

```cpp
// Rend les deux images à SDL
void Lander::clean() {
    SDL_DestroyTexture(flameTexture);
    Sprite::clean();
}
```

```cpp
lander.clean();
for (Sprite star : stars) {
    star.clean();
}
```

<!--
Dans l'ordre : Sprite.h, Lander.h, Lander.cpp, fin de main() avant
SDL_DestroyRenderer.
Honnêteté : SDL_DestroyRenderer détruit aussi ses textures, l'oubli serait ici
sans conséquence. Mais un jeu à cinquante niveaux remplirait la mémoire.
-->

---
layout: default
breadcrumb: 3 — Lunar Lander / Étape 7
clicks: 3
---

# Copier une carte de visite

<div class="mt-2 mx-auto" style="max-width: 46rem">
<SchemaCopieSprite :steps="$clicks" />
</div>

<!--
1. Un Sprite ne contient pas une image, mais la carte d'une image.
2. Photocopier le sprite, c'est photocopier la carte : deux cartes, une image.
   Voilà pourquoi dessiner avec la copie marche.
3. clean() suit la carte et détruit l'image, pour tout le monde. On nettoie
   donc une seule fois, tout à la fin, quand plus personne ne dessine.
-->

---
layout: default
breadcrumb: 3 — Lunar Lander / Étape 7
---

# Ce qui est copié, ce qui ne l'est pas

<div class="mt-4 text-base">

| Sur la copie, on… | Effet |
|---|---|
| change `x` | seule la copie bouge, l'original reste en place |
| appelle `draw` | les deux cartes mènent à la même image : elle se dessine |
| appelle `clean` | l'image est détruite **pour tout le monde** |

</div>

<div class="essai">

**Essaie** : dans `draw()`, ajoute `star.x = star.x + 1;` avant `star.draw(renderer);`. Les étoiles devraient défiler… et pourtant non. Pourquoi ? Déplace-les plutôt dans `update()`, avec un `for` à numéro et `stars[i].x`.

</div>

<p class="ndp-credit">📄 étape 7 : <a href="/ressources/lunar_7_nettoyage/main.cpp" download>main.cpp</a> · <a href="/ressources/lunar_7_nettoyage/Sprite.h" download>Sprite.h</a> · <a href="/ressources/lunar_7_nettoyage/Sprite.cpp" download>Sprite.cpp</a> · <a href="/ressources/lunar_7_nettoyage/Lander.h" download>Lander.h</a> · <a href="/ressources/lunar_7_nettoyage/Lander.cpp" download>Lander.cpp</a></p>

<!--
Essaie : on déplace la photocopie, jetée à la fin du tour. À l'image suivante,
on repart de l'original, qui n'a pas bougé.
Bonne coupure de séance : les objets sont en place, le jeu commence ensuite.
-->

---
layout: section
breadcrumb: 3 — Lunar Lander / Le jeu
---

# Maintenant, le jeu

Pencher, pousser, se poser

<!--
Les objets sont rangés : chaque ajout trouvera sa place. Poser la question à
chaque étape : dans quelle classe va cette nouveauté ?
-->

---
layout: split
breadcrumb: 3 — Lunar Lander / Étape 8
---

# Étape 8 — Tourner

N'importe quelle image peut tourner : l'angle va dans **`Sprite`**.

<div class="mt-4 text-base">

- 0 : droite ; 90 : couchée à droite ; -90 : à gauche
- `nullptr` : tourner autour du **centre** de l'image
- `SDL_FLIP_NONE` : pas d'effet miroir

</div>

<div v-click class="mt-4 text-base">

Même changement dans `Lander::draw`, avec `flameTexture`.

</div>

::right::

```cpp
float angle{ 0 };       // en degrés, dans le sens
                        // des aiguilles d'une montre
```

```cpp
SDL_RenderTextureRotated(renderer, texture, &src, &dst,
                         angle, nullptr, SDL_FLIP_NONE);
```

<!--
angle sous y, dans Sprite.h. Le deuxième bloc remplace SDL_RenderTexture dans
Sprite::draw.
-->

---
layout: split
breadcrumb: 3 — Lunar Lander / Étape 8
---

# Les commandes

<div class="mt-4 text-base">

Comme le moteur : **un `bool` par touche**. Vrai à l'appui, faux au relâchement.

</div>

::right::

```cpp
const float ROTATION_SPEED{ 2 };
```

```cpp
bool turningLeft{ false };
bool turningRight{ false };
```

```cpp
if (event.key.scancode == SDL_SCANCODE_LEFT) {
    lander.turningLeft = true;
}
if (event.key.scancode == SDL_SCANCODE_RIGHT) {
    lander.turningRight = true;
}
```

<!--
Les deux premiers blocs dans Lander.h : la constante sous THRUST, les bool
sous engineOn. Le troisième dans inputs(), côté KEY_DOWN, sous la barre
d'espace ; le même avec false côté KEY_UP.
-->

---
layout: split
breadcrumb: 3 — Lunar Lander / Étape 8
---

# Garder l'angle entre -180 et 180

<div class="mt-4 text-base">

Après un tour complet, la sonde est droite, mais son angle vaudrait **360**.

</div>

<div v-click class="mt-4 text-base">

Un tour complet ne change rien à l'image : on peut ajouter ou retirer 360.

</div>

<div v-click class="essai">

**Essaie** : fais tourner les étoiles sur elles-mêmes. Faut-il créer une classe `Star` ? Attention : il faut modifier les vraies étoiles, pas leurs copies.

</div>

::right::

```cpp {1-7|9-15|all}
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

<p class="ndp-credit">📄 étape 8 : <a href="/ressources/lunar_8_rotation/main.cpp" download>main.cpp</a> · <a href="/ressources/lunar_8_rotation/Sprite.h" download>Sprite.h</a> · <a href="/ressources/lunar_8_rotation/Sprite.cpp" download>Sprite.cpp</a> · <a href="/ressources/lunar_8_rotation/Lander.h" download>Lander.h</a> · <a href="/ressources/lunar_8_rotation/Lander.cpp" download>Lander.cpp</a></p>

<!--
Au début de Lander::update. On voudra bientôt vérifier que l'angle est « proche
de 0 » : c'est là que ça servira.
Essaie : pas besoin de classe, angle est dans Sprite.
for (int i = 0; i < stars.size(); i++) { stars[i].angle = stars[i].angle + 1; }
-->

---
layout: default
breadcrumb: 3 — Lunar Lander / Étape 9
clicks: 4
---

# Étape 9 — Pousser dans la direction de la sonde

<div class="mt-1 mx-auto" style="max-width: 46rem">
<SchemaPoussee :steps="$clicks" />
</div>

<!--
D'abord dans le jeu : pencher la sonde et pousser. Elle monte tout droit, alors
que sa flamme part de travers.
1. Droite : toute la poussée va vers le haut.
2. Couchée à 90° : tout va sur le côté, plus rien vers le haut.
3. 30° : surtout vers le haut, un peu sur le côté.
4. 60° : l'inverse. Faire prévoir avant de cliquer.
Les nombres du schéma sont calculés, pas dessinés à la main.
-->

---
layout: default
breadcrumb: 3 — Lunar Lander / Étape 9
---

# Cosinus et sinus : deux parts

<div class="mt-4 text-base">

| Angle | La sonde… | `cos` : vers le haut | `sin` : vers la droite |
|---|---|---|---|
| 0° | est droite | 1 (tout) | 0 (rien) |
| 45° | penche à droite | 0,71 | 0,71 |
| 90° | est couchée à droite | 0 (rien) | 1 (tout) |
| -90° | est couchée à gauche | 0 (rien) | -1 (tout, vers la gauche) |
| 180° | a la tête en bas | -1 (tout, vers le bas) | 0 (rien) |

</div>

<div v-click class="mt-5 text-base">

Tu n'as pas à les calculer. Retiens leur sens : **quelle part de la poussée va dans chaque direction**.

</div>

<!--
Cacher les deux dernières lignes et les faire deviner.
Question fréquente : pourquoi 0,71 et pas 0,5 ? La flèche orange garde la même
longueur dans toutes les directions : c'est la diagonale d'un carré.
-->

---
layout: split
breadcrumb: 3 — Lunar Lander / Étape 9
---

# Dans `Lander::update`

<div class="mt-4 text-base">

- `THRUST` devient une **force**, donc positive
- `std::sin` et `std::cos` comptent en **radians** : un demi-tour vaut π, pas 180
- Le **moins** de `vy` : `y` augmente vers le bas
- La gravité, elle, ne dépend pas de l'angle

</div>

::right::

```cpp
const float THRUST{ 0.08f };
```

```cpp
float vx{ 0 };
```

```cpp {3|4|5|8-9|all}
vy = vy + ACCELERATION;
if (engineOn) {
    float radians = angle * SDL_PI_F / 180;
    vx = vx + THRUST * std::sin(radians);
    vy = vy - THRUST * std::cos(radians);
}

x = x + vx;
y = y + vy;
```

<!--
#include <cmath> en haut de Lander.cpp. vx au-dessus de vy, dans Lander.h.
Ce bloc remplace la fin de Lander::update.
-->

---
layout: default
breadcrumb: 3 — Lunar Lander / Étape 9
---

# Dans l'espace, rien ne freine

<div class="mt-6 text-base">

Penche, pousse, relâche tout : la sonde **continue de glisser**. Pour s'arrêter, il faut pencher de l'autre côté, et pousser encore.

</div>

<div v-click class="mt-5 text-base">

**Piège** : sans la conversion en radians, tout compile, mais la sonde part n'importe où.

</div>

<div v-click class="essai">

**Essaie** : pars vers la droite, puis arrête-toi avant le bord de l'écran. Ensuite, échange `std::sin` et `std::cos` : que fait la sonde quand elle est droite ?

</div>

<p class="ndp-credit">📄 étape 9 : <a href="/ressources/lunar_9_cosinus/main.cpp" download>main.cpp</a> · <a href="/ressources/lunar_9_cosinus/Sprite.h" download>Sprite.h</a> · <a href="/ressources/lunar_9_cosinus/Sprite.cpp" download>Sprite.cpp</a> · <a href="/ressources/lunar_9_cosinus/Lander.h" download>Lander.h</a> · <a href="/ressources/lunar_9_cosinus/Lander.cpp" download>Lander.cpp</a></p>

<!--
Essaie : droite, elle part vers la droite et continue de tomber. sin(0) = 0,
cos(0) = 1 : toute la poussée est passée dans vx.
-->

---
layout: split
breadcrumb: 3 — Lunar Lander / Étape 10
---

# Étape 10 — La base

Un simple rectangle, comme les raquettes de Pong.

<div v-click class="mt-4 text-base">

Pourquoi `% 680` ? `base.x` est son bord **gauche** : 800 - 120 = 680.

</div>

<div v-click class="essai">

**Essaie** : déplace `base.x = rand() % 680;` au-dessus de `srand(...)`. Lance trois fois le jeu : que remarques-tu ?

</div>

::right::

```cpp
SDL_FRect base{ 0, 570, 120, 30 };
```

```cpp
base.x = rand() % 680;
```

```cpp
SDL_SetRenderDrawColor(renderer, 150, 150, 150, 255);
SDL_RenderFillRect(renderer, &base);
```

<p class="ndp-credit">📄 étape 10 : <a href="/ressources/lunar_10_base/main.cpp" download>main.cpp</a> · <a href="/ressources/lunar_10_base/Sprite.h" download>Sprite.h</a> · <a href="/ressources/lunar_10_base/Sprite.cpp" download>Sprite.cpp</a> · <a href="/ressources/lunar_10_base/Lander.h" download>Lander.h</a> · <a href="/ressources/lunar_10_base/Lander.cpp" download>Lander.cpp</a></p>

<!--
Sous stars ; après le chargement de la sonde ; dans draw(), entre les étoiles
et la sonde.
Essaie : la base est toujours au même endroit. Le hasard n'a pas encore de
graine. Remettre la ligne à sa place.
-->

---
layout: default
breadcrumb: 3 — Lunar Lander / Étape 11
clicks: 4
---

# Étape 11 — Alunir ou s'écraser

<div class="mt-4 mx-auto" style="max-width: 48rem">
<SchemaAlunissage :steps="$clicks" />
</div>

<!--
Faire énoncer les règles par la classe avant de cliquer.
Trois façons de rater, une seule de réussir : les trois conditions à la fois.
Et toucher le bas de la fenêtre à côté de la base : crash aussi.
-->

---
layout: split
breadcrumb: 3 — Lunar Lander / Étape 11
---

# Poser la question à la sonde

`vy` est privée. Plutôt que de l'ouvrir à tous, on demande : « **peux-tu te poser ?** »

<div class="mt-4 text-base">

- « Proche de 0 » : entre -10 et 10
- Sans le travail de l'étape 8, une sonde droite à 360° serait refusée

</div>

::right::

```cpp
const float MAX_LANDING_SPEED{ 1 };
const float MAX_LANDING_ANGLE{ 10 };
```

```cpp
// Vrai si la sonde est assez lente et assez droite pour se poser
bool Lander::canLand() {
    bool slow = vy < MAX_LANDING_SPEED;
    bool straight = angle > -MAX_LANDING_ANGLE
                 && angle < MAX_LANDING_ANGLE;
    return slow && straight;
}
```

```cpp
// Renvoie le rectangle occupé par le sprite
SDL_FRect Sprite::getRect() {
    SDL_FRect rect{ x, y, w, h };
    return rect;
}
```

<!--
Constantes et prototype bool canLand(); dans Lander.h. getRect va dans Sprite :
tout sprite a un rectangle. Prototype SDL_FRect getRect(); dans Sprite.h.
Elle renvoie une copie : on l'examine sans risquer de déplacer la sonde.
Le rectangle ne tourne pas avec l'image : approximation acceptable, puisqu'il
faut être presque droit.
-->

---
layout: split
breadcrumb: 3 — Lunar Lander / Étape 11
---

# Le verdict

<div class="mt-4 text-base">

- `return;` quitte la fonction : partie finie, plus rien ne bouge
- `colliding` et `nonColliding` viennent **de Pong**
- `onBase` vérifie les deux côtés

</div>

<div class="mt-4">

```cpp
bool landed{ false };
bool crashed{ false };
```

</div>

::right::

```cpp {2-5|7|9-10|11-18|20-22|all}
void update() {
    // La partie est finie : plus rien ne bouge
    if (landed || crashed) {
        return;
    }

    lander.update();

    SDL_FRect rect = lander.getRect();
    if (colliding(base, rect)) {
        bool onBase = rect.x >= base.x
                   && rect.x + rect.w <= base.x + base.w;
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

<!--
landed et crashed sous gameOver. Recopier depuis Pong les prototypes et les
définitions de nonColliding et colliding.
-->

---
layout: split
breadcrumb: 3 — Lunar Lander / Étape 11
---

# Voir le résultat

La base change de couleur.

<div class="essai">

**Essaie** : trop difficile ? Change **une seule** limite, la vitesse, l'angle ou la largeur de la base, et refais cinq essais. Laquelle aide le plus ?

</div>

::right::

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

<p class="ndp-credit">📄 étape 11 : <a href="/ressources/lunar_11_alunissage/main.cpp" download>main.cpp</a> · <a href="/ressources/lunar_11_alunissage/Sprite.h" download>Sprite.h</a> · <a href="/ressources/lunar_11_alunissage/Sprite.cpp" download>Sprite.cpp</a> · <a href="/ressources/lunar_11_alunissage/Lander.h" download>Lander.h</a> · <a href="/ressources/lunar_11_alunissage/Lander.cpp" download>Lander.cpp</a></p>

<!--
Remplace la ligne de couleur grise, dans draw().
Essaie : pas de bonne réponse, c'est de l'équilibrage, comme dans Pokémon.
Comparer les réglages entre groupes.
-->

---
layout: split
breadcrumb: 3 — Lunar Lander / Étape 12
---

# Étape 12 — Un jeu juste

Le jeu juge la vitesse et l'angle, **sans que le joueur les connaisse**.

<div v-click class="mt-4 text-base">

Un tableau de bord : **vert** si la sonde peut se poser, **rouge** sinon.

</div>

<div v-click class="mt-4 text-base">

`canLand()` sert deux fois : la couleur et le verdict suivent **la même règle**. Le tableau de bord ne peut pas mentir.

</div>

::right::

<div>
<ZoomImage src="/ressources/cours/img/lunar-12-pose.png" alt="La sonde posée sur la base verte : alunissage réussi" class="w-full object-contain" />
</div>

<!--
C'est une question de conception : un joueur accepte de perdre s'il comprend
pourquoi.
-->

---
layout: split
breadcrumb: 3 — Lunar Lander / Étape 12
---

# Le tableau de bord

<div class="mt-4 text-base">

- `getVy()` : **lire** la vitesse, sans pouvoir la changer
- `%.1f` : un chiffre après la virgule ; `%.0f` : aucun
- L'échelle 2 agrandit tout, **positions comprises**. On la remet à 1

</div>

<div class="mt-4">

```cpp
void reset();
float getVy() { return vy; }
```

</div>

::right::

```cpp {3-7|9,21|10-13|15-20|all}
// Affiche la vitesse, l'angle et le résultat
void drawDashboard(SDL_Renderer* renderer) {
    // Vert si la sonde peut se poser, rouge sinon
    if (lander.canLand()) {
        SDL_SetRenderDrawColor(renderer, 0, 200, 0, 255);
    }
    else { SDL_SetRenderDrawColor(renderer, 200, 0, 0, 255); }

    SDL_SetRenderScale(renderer, 2, 2);
    SDL_RenderDebugTextFormat(renderer, 10, 10,
                              "Vitesse : %.1f", lander.getVy());
    SDL_RenderDebugTextFormat(renderer, 10, 25,
                              "Angle   : %.0f", lander.angle);

    if (landed) {
        SDL_RenderDebugText(renderer, 110, 140, "Alunissage reussi ! (R)");
    }
    else if (crashed) {
        SDL_RenderDebugText(renderer, 160, 140, "Crash ! (R)");
    }
    SDL_SetRenderScale(renderer, 1, 1);
}
```

<!--
Prototypes dans Lander.h, sous canLand. drawDashboard dans main.cpp, appelée
dans draw() juste après lander.draw(renderer);
La petite police de SDL ne connaît pas les accents : « reussi ».
-->

---
layout: split
breadcrumb: 3 — Lunar Lander / Étape 12
---

# Rejouer, c'est tout remettre au départ

<div class="mt-4 text-base">

- La sonde s'occupe d'elle-même, le jeu s'occupe du reste
- Dans `main()`, `resetGame();` remplace les deux placements : la première partie commence **comme les suivantes**

</div>

<div class="essai">

**Essaie** : mets `vx = 0;` en commentaire. Écrase-toi en allant vite vers la droite, puis rejoue. Que se passe-t-il ?

</div>

::right::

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

```cpp
// Commence une nouvelle partie
void resetGame() {
    lander.reset();
    base.x = rand() % 680;
    landed = false;
    crashed = false;
}
```

```cpp
if (event.key.scancode == SDL_SCANCODE_R) {
    resetGame();
}
```

<p class="ndp-credit">📄 étape 12 : <a href="/ressources/lunar_12_tableau_de_bord/main.cpp" download>main.cpp</a> · <a href="/ressources/lunar_12_tableau_de_bord/Sprite.h" download>Sprite.h</a> · <a href="/ressources/lunar_12_tableau_de_bord/Sprite.cpp" download>Sprite.cpp</a> · <a href="/ressources/lunar_12_tableau_de_bord/Lander.h" download>Lander.h</a> · <a href="/ressources/lunar_12_tableau_de_bord/Lander.cpp" download>Lander.cpp</a></p>

<!--
Les deux placements remplacés : lander.x = 370; et base.x = rand() % 680;
Les images ne sont pas rechargées, elles sont déjà là.
Essaie : la nouvelle partie commence en glissant vers la droite. Bug très
courant : une seule case oubliée.
-->

---
layout: default
breadcrumb: 3 — Lunar Lander / À vous
---

# À vous (1/4) — Sans lancer le jeu

<div class="mt-6 text-base">

**1 · Lire** — la sonde part avec `vy` à 0, moteur éteint. Que vaut `vy` après une image ? Après trois ? Et `y` après trois images ?

</div>

<div class="mt-8 text-base">

**2 · Prévoir** — la sonde est couchée à 90°, moteur allumé. Que deviennent `vx` et `vy` à chaque image ? Arrête-t-elle de tomber ?

</div>

<!--
1. 0,04 puis 0,12. y = 0,04 + 0,08 + 0,12 = 0,24.
2. vx gagne 0,08, vy gagne 0,04 : le moteur ne pousse que sur le côté, la
   gravité agit toujours. Elle tombe comme si le moteur était éteint.
-->

---
layout: default
breadcrumb: 3 — Lunar Lander / À vous
---

# À vous (2/4)

<div class="mt-6 text-base">

**3 · Glisser, c'est tomber** — on peut aujourd'hui réussir en arrivant très vite **de côté**. Ajoute une limite sur `vx` dans `canLand`. Attention : `vx` peut être négative. Affiche aussi `vx` au tableau de bord.

</div>

<div class="mt-8 text-base">

**4 · Le tour de l'écran** — quand la sonde sort à gauche, elle revient à droite, et inversement. Dans quelle fonction l'écrire ?

</div>

<!--
3. bool stable = vx > -1 && vx < 1; comme pour l'angle. Et float getVx().
4. Lander::update, après x = x + vx; :
   if (x > 800) { x = -w; } et if (x < -w) { x = 800; }
-->

---
layout: default
breadcrumb: 3 — Lunar Lander / À vous
---

# À vous (3/4)

<div class="mt-6 text-base">

**5 · Le carburant** — la sonde part avec 300 unités, et chaque image de poussée en coûte une. À zéro, le moteur ne répond plus. Dans quelle classe ranger `fuel` ? Public ou privé ? Pense à `reset()` et au tableau de bord.

</div>

<div class="mt-8 text-base">

**6 · Une seule image pour toutes les étoiles** — on charge dix fois le même fichier. Charge un seul `Sprite`, et range dix **copies** dans la liste, avec des positions différentes. Pourquoi est-ce que cela marche ? Combien de fois faut-il alors appeler `clean` ?

</div>

<!--
5. Dans Lander, en privé, avec un getFuel(). Dans update : if (engineOn &&
   fuel > 0). La flamme doit s'éteindre aussi : même condition dans draw.
6. Chaque copie a la carte de la même image. Un seul clean, sur une seule
   étoile : les autres cartes seraient périmées.
-->

---
layout: default
breadcrumb: 3 — Lunar Lander / À vous
---

# À vous (4/4)

<div class="mt-6 text-base">

**7 · Des niveaux** — à chaque alunissage réussi, la partie suivante a une base un peu plus étroite. Après un crash, elle reprend sa largeur de départ. Quelle est la plus petite largeur possible ?

</div>

<div class="mt-6 text-base">

**8 · 🔥 Deux joueurs** — une course à l'alunissage, avec `probe-player2.png` pour la deuxième sonde, et d'autres touches. Comment faire pour que chaque `Lander` ait sa propre image, sans écrire deux classes ? Les variables `landed` et `crashed` sont-elles encore au bon endroit ?

</div>

<div class="mt-6 text-sm op-75">
<b>🔥</b> = exercice avancé
</div>

<p class="ndp-credit">📄 <a href="/ressources/cours/pdf/04-lunar-lander.pdf" download>cours complet (PDF)</a> · <a href="/ressources/cours/04-lunar-lander.md" download>md</a></p>

<!--
7. Dans resetGame(), avant de remettre landed à false : if (landed) on réduit
   base.w, else on remet 120. Minimum 64, la largeur de la sonde, mais c'est
   presque injouable. Adapter aussi le % 680 : 800 - base.w.
8. Un paramètre std::string path dans Lander::load, pour l'image sans flamme.
   landed et crashed appartiennent maintenant à chaque sonde : elles vont dans
   Lander.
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

</v-clicks>

</div>

<div v-click class="mt-8 text-base">

Et, du début à la fin, une seule image pour les pointeurs : la **carte de visite**.

</div>

<!--
Faire relire aux étudiants leur main.cpp de Pong et celui du Lunar Lander :
qu'est-ce qui a changé de place ?
-->

---
layout: statement
breadcrumb: Le module
---

# On ne commande pas un objet. On lui demande.

<!--
lander.update(), lander.canLand(), lander.reset() : le jeu demande, l'objet
sait faire. Les moteurs de jeu reposent sur la même idée : on la retrouvera
dans Unity, à la fin de l'Introduction à la 3D.
-->
