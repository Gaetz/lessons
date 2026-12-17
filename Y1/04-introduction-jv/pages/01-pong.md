---
layout: section
breadcrumb: 1 — Pong
---

# Pong

Écrire sa première boucle de jeu, en sept étapes

<!--
Avec openFrameworks, on remplissait setup, update et draw, et quelqu'un
d'autre les appelait. Ici, c'est nous qui écrivons ce quelqu'un d'autre.
-->

---
layout: split
breadcrumb: 1 — Pong
---

# Deux raquettes, une balle, un adversaire

Avec openFrameworks, tu remplissais `setup()`, `update()` et `draw()`.
Quelqu'un d'autre les appelait au bon moment.

<div v-click class="mt-6 text-base">

Cette fois, **ce quelqu'un, c'est toi**.

</div>

<div v-click class="mt-6 text-base">

**SDL3** sait ouvrir une fenêtre, lire le clavier et dessiner.
Elle n'organise rien à ta place.

</div>

::right::

<div>
<ZoomImage src="/ressources/cours/img/pong-7-partie.png" alt="Deux raquettes blanches et une balle rouge sur fond bleu nuit" class="w-full object-contain" />
</div>

<!--
Montrer le jeu fini et y jouer une minute (dossier pong_7_fonctions).
Demander ce qu'il faut pour le fabriquer : la classe trouve vite les
rectangles, le clavier, le rebond. La boucle, rarement : c'est le sujet.
-->

---
layout: default
breadcrumb: 1 — Pong / Installation
---

# Installer SDL3 dans le projet

<div class="mt-4 text-base">

1. Copier le dossier `SDL3` **à côté du fichier de solution**
2. Copier `SDL3/lib/x64/SDL3.dll` **à côté de `main.cpp`**
3. Choisir `Debug` et `x64`, puis clic droit sur le projet, *Propriétés* :

</div>

<div class="mt-4 text-base">

| Où | Quoi ajouter |
|---|---|
| Répertoires VC++ → Répertoires Include | `$(SolutionDir)SDL3\include` |
| Répertoires VC++ → Répertoires de bibliothèques | `$(SolutionDir)SDL3\lib\x64` |
| Éditeur de liens → Entrée → Dépendances supplémentaires | `SDL3.lib` |

</div>

<!--
Projet « Application console », tout dans main.cpp. Le dossier SDL3 est dans
le dépôt CoursBTS : le distribuer avant la séance.
Faire l'installation tous ensemble, réglage par réglage.
TODO : confirmer les intitulés de menus sur le Visual Studio de la salle.
-->

---
layout: default
breadcrumb: 1 — Pong / Installation
---

# Ça ne compile pas ? Lis le message

<div class="mt-8 text-base">

| Message | Ce qui manque |
|---|---|
| impossible d'ouvrir `SDL3/SDL.h` | le répertoire Include |
| impossible d'ouvrir `SDL3.lib` | le répertoire de bibliothèques |
| symbole externe non résolu `SDL_Init` | `SDL3.lib` dans les dépendances |
| `SDL3.dll` est introuvable, au lancement | la DLL à côté de `main.cpp` |

</div>

<!--
Laisser cette diapo affichée pendant l'installation. L'erreur la plus
fréquente : des réglages faits pour une autre configuration que Debug x64.
TODO : confirmer le texte exact des messages.
-->

---
layout: split
breadcrumb: 1 — Pong / Étape 1
---

# Étape 1 — La pile, automatique

Avant d'ouvrir une fenêtre : **où un programme range-t-il ses données ?**

<div class="mt-4 text-base">

- Les variables d'une fonction sont rangées dans **la pile** (*stack*)
- Leur place est réservée à leur création
- Elle est libérée **toute seule**, quand on sort du bloc : à l'**accolade fermante**

</div>

::right::

```cpp {5-7|9|2,11|all}
int main() {
    int score{ 0 };

    if (score == 0) {
        int bonus{ 10 };
        score = score + bonus;
    }                           // bonus disparaît ici

    score = score + bonus;      // erreur : bonus n'existe plus
    return 0;
}                               // score disparaît ici
```

<!--
Faire prévoir l'erreur avant de la montrer : à quelle ligne bonus
n'existe-t-elle plus ? C'est la portée, vue avec les fonctions ; on y ajoute
la raison : la mémoire est libérée.
Conclure : c'est pour cela qu'on n'a jamais détruit un int.
-->

---
layout: default
breadcrumb: 1 — Pong / Étape 1
---

# Le tas, manuel

Ce qu'on range dans **le tas** (*heap*) y reste **jusqu'à ce qu'on le libère soi-même**.

<div class="mt-6 text-base">

<v-clicks>

- C'est là que SDL range la fenêtre
- `SDL_CreateWindow` lui **réserve** une place, `SDL_DestroyWindow` la **libère**
- Mais un objet du tas n'a **pas de nom de variable**

</v-clicks>

</div>

<div v-click class="mt-8 text-xl">

Alors, comment le retrouver ?

</div>

<!--
C'est SDL qui réserve dans le tas pour nous. En C++, on peut le faire soi-même
avec new et delete : seulement si on pose la question, le module n'en a pas
besoin.
Laisser répondre : il faut savoir où il est rangé. C'est la diapo suivante.
-->

---
layout: default
breadcrumb: 1 — Pong / Étape 1
clicks: 3
---

# L'étoile : une adresse mémoire

```cpp
SDL_Window* window = SDL_CreateWindow("Pong", 800, 600, 0);
```

<div class="mt-4 mx-auto" style="max-width: 44rem">
<SchemaCarteVisite :steps="$clicks" />
</div>

<div v-click="3" class="mt-3 text-base">

Une **carte de visite** n'est pas l'objet entier : elle porte son **adresse mémoire**. Une variable qui contient une adresse s'appelle un **pointeur** : l'étoile l'annonce.

</div>

<!--
1. La fenêtre est un gros objet, que SDL fabrique et garde dans le tas.
2. Elle nous en donne l'adresse mémoire, pas la fenêtre entière. La carte de
   visite est une image, pour ne pas confondre les deux.
Le point délicat : la variable window est dans la pile, la fenêtre dans le tas.
L'image resservira dans Pokémon et Lunar Lander : toujours la même.
-->

---
layout: default
breadcrumb: 1 — Pong / Étape 1
---

# Pile et tas, côte à côte

<div class="mt-4 text-base">

| | La pile | Le tas |
|---|---|---|
| Réservée | à la création de la variable | sur demande : `SDL_CreateWindow` |
| Libérée | toute seule, à l'accolade | par toi : `SDL_DestroyWindow` |
| On y accède | par le nom de la variable | par un **pointeur** |
| Exemples | `score`, et la carte `window` | la fenêtre |

</div>

<div v-click class="mt-6 text-base">

**Le tas a besoin des pointeurs** : sans l'adresse, l'objet est introuvable.

</div>

<!--
Cacher la colonne de droite et la faire remplir par la classe.
-->

---
layout: default
breadcrumb: 1 — Pong / Étape 1
clicks: 4
---

# Et si on oublie de nettoyer ?

<div class="mt-4 mx-auto" style="max-width: 48rem">
<SchemaPileTas :steps="$clicks" />
</div>

<div v-click="4" class="mt-4 text-base">

La fenêtre est toujours là, mais plus personne n'a sa carte : c'est une **fuite mémoire**.

</div>

<!--
1. Pendant le jeu : la carte dans la pile, la fenêtre dans le tas.
2. Fin de main() sans SDL_DestroyWindow : la pile se vide, la carte disparaît.
   La fenêtre reste, et on ne peut plus ni l'utiliser, ni la libérer.
3. Avec SDL_DestroyWindow avant l'accolade : tout est rendu.
Honnêteté : à la fin du programme, le système récupère tout, donc ici l'oubli
ne se verrait pas. Le problème, c'est un jeu qui tourne des heures et oublie
un peu de mémoire à chaque niveau.
-->

---
layout: split
breadcrumb: 1 — Pong / Étape 1
---

# Préparer

<div class="mt-4 text-base">

- `SDL_Init` réveille SDL, ici sa partie vidéo
- `SDL_CreateWindow` : le titre, la largeur, la hauteur, et 0 pour « aucune option »
- `SDL_CreateRenderer` crée le **renderer**, l'outil qui dessine dans la fenêtre
- `gameover` : la partie est-elle finie ?

</div>

<div class="mt-6 text-base">

`window` et `renderer` : **deux adresses**, deux objets dans le tas.

</div>

::right::

```cpp {4-5|6|7|9|all}
#include <SDL3/SDL.h>

int main() {
    // Préparer
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* window = SDL_CreateWindow("Pong", 800, 600, 0);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);

    bool gameover{ false };
```

<!--
Ne pas lancer tout de suite : le programme n'est pas complet.
nullptr dans SDL_CreateRenderer : « choisis toi-même la meilleure façon de
dessiner ».
Les trois temps de tous les jeux : préparer, boucler, nettoyer.
-->

---
layout: split
breadcrumb: 1 — Pong / Étape 1
---

# Boucler, et écouter le joueur

<div class="mt-4 text-base">

- `while (!gameover)` : **tant que** la partie n'est pas finie
- Chaque action du joueur est un **événement**, rangé dans une file d'attente
- `SDL_PollEvent` range l'événement suivant dans notre boîte, et répond `true` s'il y en avait un
- `SDL_EVENT_QUIT` : on a cliqué sur la croix

</div>

::right::

```cpp {2,10|4|5,9|6-8|all}
// La boucle de jeu
while (!gameover) {
    // Les événements
    SDL_Event event{};
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) {
            gameover = true;
        }
    }
}
```

<!--
Deux while imbriqués : celui du jeu tourne pendant toute la partie ; celui
des événements vide la file, à chaque tour. Sans la boucle de jeu, la fenêtre
se fermerait aussitôt ouverte.
event est dans la pile : elle disparaît à la fin de chaque tour, et une
nouvelle est créée au tour suivant.
Le & est expliqué sur la diapo suivante.
-->

---
layout: default
breadcrumb: 1 — Pong / Étape 1
clicks: 2
---

# `&event` : l'adresse de notre boîte

<div class="mt-1 mx-auto" style="max-width: 42rem">
<SchemaCarteVisite :steps="$clicks" event />
</div>

<div v-click="2" class="mt-3 text-base">

`&` se lit « **l'adresse de** ». SDL doit écrire dans **notre** boîte, pas dans une copie : on lui dit où elle est.

</div>

<!--
Avant le clic : pour la fenêtre, SDL nous a donné une adresse.
1. Cette fois, c'est nous qui en donnons une.
& marche devant n'importe quelle variable. On le retrouve à l'étape 2, avec
les rectangles.
-->

---
layout: split
breadcrumb: 1 — Pong / Étape 1
---

# Nettoyer

Ce qu'on a demandé à SDL, on le lui **rend**, dans l'ordre inverse, avant de perdre les cartes.

**À chaque `Create`, son `Destroy`.**

<div class="essai">

**Essaie** : mets `gameover = true;` en commentaire, et clique sur la croix. Que se passe-t-il, et pourquoi ?

</div>

::right::

```cpp
    // Nettoyer
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
```

<p class="ndp-credit">📄 <a href="/ressources/pong_1_fenetre/main.cpp" download>main.cpp de l'étape 1</a></p>

<!--
Lancer maintenant : une fenêtre vide, qui se ferme avec la croix. C'est
normal qu'elle soit vide, on ne dessine rien.
Essaie : la croix ne répond plus. Elle ne ferme rien d'elle-même, elle envoie
un événement ; c'est notre code qui décide. Arrêter avec le carré rouge.
-->

---
layout: split
breadcrumb: 1 — Pong / Étape 2
---

# Étape 2 — Trois rectangles

`SDL_FRect` : un rectangle, une boîte à **quatre cases**.

<div class="mt-4 text-base">

| Case | Contenu | `leftPaddle` |
|---|---|---|
| `x` | bord gauche | 0 |
| `y` | bord **haut** | 300 |
| `w` | largeur | 25 |
| `h` | hauteur | 100 |

</div>

<div v-click class="mt-4 text-base">

On ouvre une case avec un **point** : `ball.x`, `leftPaddle.h`.

</div>

::right::

```cpp
bool gameover{ false };
SDL_FRect leftPaddle{ 0, 300, 25, 100 };
SDL_FRect rightPaddle{ 775, 100, 25, 100 };
SDL_FRect ball{ 400, 300, 25, 25 };
```

<!--
F pour float : des nombres à virgule. (0, 0) est en haut à gauche, et y
augmente vers le bas, comme dans openFrameworks.
Question : pourquoi 775 pour la raquette droite ? 800 - 25.
Ne pas parler de struct ici : on dit « boîte ». Le bloc 2 apprendra à en
fabriquer.
-->

---
layout: split
breadcrumb: 1 — Pong / Étape 2
---

# Effacer, dessiner, présenter

<div class="mt-4 text-base">

1. **Effacer** : remplir toute la fenêtre avec une couleur
2. **Dessiner** : choisir une couleur, remplir un rectangle. SDL demande son adresse, d'où le `&`
3. **Présenter** : montrer le résultat. Avant, SDL dessine sur une feuille cachée

</div>

<div class="essai">

**Essaie** : dessine le filet. Puis déplace `SDL_RenderClear` juste avant `SDL_RenderPresent` : que reste-t-il ?

</div>

::right::

```cpp {1-3|5-10|12|all}
// Dessiner
SDL_SetRenderDrawColor(renderer, 0, 0, 50, 255);
SDL_RenderClear(renderer);

SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
SDL_RenderFillRect(renderer, &leftPaddle);
SDL_RenderFillRect(renderer, &rightPaddle);

SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
SDL_RenderFillRect(renderer, &ball);

SDL_RenderPresent(renderer);
```

<!--
Ce bloc va dans la boucle de jeu, après le while des événements.
Quatre nombres par couleur : rouge, vert, bleu, opacité, de 0 à 255.
Essaie : tout l'écran devient rouge. On efface avec la dernière couleur
choisie, celle de la balle, et on recouvre tout ce qu'on venait de dessiner.
-->

---
layout: default
breadcrumb: 1 — Pong / Étape 2
---

# Quand faut-il un `&` ?

C'est la fonction qui décide de ce qu'elle reçoit. Son prototype le dit :

```cpp
bool SDL_RenderFillRect(SDL_Renderer* renderer, const SDL_FRect* rect);
```

<div class="mt-4 text-base">

| La fonction demande | On a | On écrit |
|---|---|---|
| `SDL_Event* event` | `event`, une variable ordinaire | `&event` |
| `const SDL_FRect* rect` | `ball`, une variable ordinaire | `&ball` |
| `SDL_Renderer* renderer` | `renderer`, déjà une adresse | `renderer` |

</div>

<div v-click class="mt-4 text-base">

**Elle demande une étoile, et tu as une variable ordinaire ? Mets un `&`.**

</div>

<div v-click class="essai">

**Essaie** : retire le `&` devant `ball`, et lis l'erreur.

</div>

<p class="ndp-credit">📄 <a href="/ressources/pong_2_terrain/main.cpp" download>main.cpp de l'étape 2</a></p>

<!--
Pour event, SDL avait besoin de l'adresse pour écrire. Pour le rectangle, elle
ne fait que lire : une copie aurait pu suffire, mais la fonction demande une
adresse. const est une promesse : « je ne le modifie pas ».
renderer est déjà une adresse, celle que SDL_CreateRenderer nous a donnée.
-->

---
layout: split
breadcrumb: 1 — Pong / Étape 3
---

# Étape 3 — Bouger la raquette

<div class="mt-4 text-base">

- `SDL_EVENT_KEY_DOWN` : une touche vient d'être enfoncée
- `event.key.scancode` dit **laquelle**
- Monter, c'est **enlever** à `y`

</div>

<div v-click class="mt-5 text-base">

On ne déplace pas un dessin : **on change des nombres, puis on redessine tout**.

</div>

<div v-click class="essai">

**Essaie** : Échap (`SDL_SCANCODE_ESCAPE`) quitte le jeu. Puis empêche la raquette de sortir de la fenêtre.

</div>

::right::

```cpp
if (event.type == SDL_EVENT_KEY_DOWN) {
    if (event.key.scancode == SDL_SCANCODE_UP) {
        leftPaddle.y = leftPaddle.y - 20;
    }
    else if (event.key.scancode == SDL_SCANCODE_DOWN) {
        leftPaddle.y = leftPaddle.y + 20;
    }
}
```

<p class="ndp-credit">📄 <a href="/ressources/pong_3_clavier/main.cpp" download>main.cpp de l'étape 3</a></p>

<!--
Ce bloc va dans le while des événements, sous le if de SDL_EVENT_QUIT.
Faire garder la flèche enfoncée : la raquette avance par à-coups, après un
petit délai. C'est la répétition automatique du clavier. On fera mieux dans
Lunar Lander.
Essaie : if (leftPaddle.y < 0) leftPaddle.y = 0; et de même avec 500
(600 - 100).
-->

---
layout: split
breadcrumb: 1 — Pong / Étape 4
---

# Étape 4 — Lancer la balle

<div class="mt-4 text-base">

- Une **vitesse**, c'est ce qu'on ajoute à la position à chaque tour
- Ici : 4 pixels vers la gauche, 2 vers le bas
- Rebondir, c'est changer le **signe** de la vitesse
- `ball.y` est le **haut** de la balle ; son bas est à `ball.y + ball.h`

</div>

::right::

```cpp
float ballSpeedX{ -4 };
float ballSpeedY{ 2 };
```

```cpp {1-3|5-8|9-11|all}
// Mettre à jour : la balle
ball.x = ball.x + ballSpeedX;
ball.y = ball.y + ballSpeedY;

// Rebond en haut et en bas
if (ball.y <= 0) {
    ballSpeedY = -ballSpeedY;
}
if (ball.y + ball.h >= 600) {
    ballSpeedY = -ballSpeedY;
}
```

<!--
Les vitesses sous ball, la mise à jour entre les événements et le dessin.
Faire lancer AVANT de passer à la diapo suivante : la balle disparaît presque
aussitôt. Demander pourquoi.
-->

---
layout: default
breadcrumb: 1 — Pong / Étape 4
---

# La balle a disparu !

<div class="mt-4 text-base">

<v-clicks>

- La boucle tourne **aussi vite que l'ordinateur le peut**
- Sur une machine plus rapide, la balle irait encore plus vite
- Il faut donner un **rythme** à la boucle : celui de l'écran

</v-clicks>

</div>

<div v-click class="mt-6">

```cpp
SDL_SetRenderVSync(renderer, 1);
```

</div>

<div v-click class="mt-4 text-base">

`SDL_RenderPresent` attend maintenant l'écran. À 60 Hz : 4 × 60 = **240 pixels par seconde**.

</div>

<div v-click class="essai">

**Essaie** : mets `ballSpeedY` à 10, puis à 0. Que devient la trajectoire ?

</div>

<p class="ndp-credit">📄 <a href="/ressources/pong_4_balle/main.cpp" download>main.cpp de l'étape 4</a></p>

<!--
La ligne va juste après la création du renderer. C'est la synchronisation
verticale.
Pour les curieux : sur un écran à 144 Hz, le jeu va plus vite. La vraie
solution est de mesurer le temps écoulé ; pas dans ce module.
La balle traverse la raquette gauche : c'est l'étape suivante.
-->

---
layout: default
breadcrumb: 1 — Pong / Étape 5
clicks: 5
---

# Étape 5 — Se touchent-ils ?

La question est difficile. La question **inverse** est facile : quand ne se touchent-ils **pas** ?

<div class="mt-4 mx-auto" style="max-width: 50rem">
<SchemaPasTouche :steps="$clicks" />
</div>

<!--
Commencer par la question directe, au tableau : par un coin, par un côté,
l'un dans l'autre... on n'en finit pas.
Puis un clic par cas. Faire dire la condition avant de la lire : a.x est le
bord gauche de a, a.x + a.w son bord droit.
Dernier clic : si aucun des quatre n'est vrai, ils se touchent forcément.
-->

---
layout: split
breadcrumb: 1 — Pong / Étape 5
---

# Quatre cas, quatre `if`

<div class="mt-4 text-base">

- `nonColliding` répond `true` dès qu'un des quatre cas est vrai
- `colliding` répond **le contraire**, avec `!`

</div>

<div class="mt-6">

```cpp
bool nonColliding(SDL_FRect a, SDL_FRect b);
bool colliding(SDL_FRect a, SDL_FRect b);
```

```cpp
// Vrai si les deux rectangles se touchent
bool colliding(SDL_FRect a, SDL_FRect b) {
    return !nonColliding(a, b);
}
```

</div>

::right::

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
```

<!--
Les prototypes au-dessus de main(), les définitions après.
Pas d'étoile dans ces prototypes : on donne les rectangles eux-mêmes, sans &,
et les fonctions en reçoivent une copie. Faire la comparaison avec
SDL_RenderFillRect.
-->

---
layout: split
breadcrumb: 1 — Pong / Étape 5
---

# Renvoyer la balle

<div class="mt-4 text-base">

- `-ballSpeedX` : la balle repart dans l'autre sens
- `* 1.1f` : 10 % plus vite à chaque renvoi
- La dernière ligne replace la balle **contre** la raquette, pour qu'elle n'y reste pas coincée

</div>

<div class="essai">

**Essaie** : remplace `1.1f` par `1.5f`. Combien de renvois tiens-tu ?

</div>

::right::

```cpp {3|4|2-5|6-9|all}
// Rebond sur les raquettes
if (colliding(leftPaddle, ball)) {
    ballSpeedX = -ballSpeedX * 1.1f;
    ball.x = leftPaddle.x + leftPaddle.w;
}
if (colliding(rightPaddle, ball)) {
    ballSpeedX = -ballSpeedX * 1.1f;
    ball.x = rightPaddle.x - ball.w;
}
```

<p class="ndp-credit">📄 <a href="/ressources/pong_5_collision/main.cpp" download>main.cpp de l'étape 5</a></p>

<!--
Après les rebonds en haut et en bas.
Pourquoi replacer la balle ? Si elle était encore dans la raquette au tour
suivant, il y aurait une deuxième collision, et elle repartirait dans le
mauvais sens.
-->

---
layout: split
breadcrumb: 1 — Pong / Étape 6
---

# Étape 6 — L'adversaire

« Si la balle est plus bas que moi, je descends. Si elle est plus haut, je monte. »

<div v-click class="mt-5 text-base">

C'est une **intelligence artificielle** de jeu vidéo : quelques règles simples, et l'adversaire semble réfléchir.

</div>

<div v-click class="mt-4 text-base">

La balle descend de 2 par tour, lui de 1,5 : il prend du retard, donc **on peut le battre**.

</div>

<div v-click class="essai">

**Essaie** : donne-lui une vitesse de `3.0f`, puis de `0.5f`. Trouve une partie difficile, mais que tu peux gagner.

</div>

::right::

```cpp
// L'adversaire suit la balle
if (rightPaddle.y < ball.y) {
    rightPaddle.y = rightPaddle.y + 1.5f;
}
else if (rightPaddle.y > ball.y) {
    rightPaddle.y = rightPaddle.y - 1.5f;
}
```

<p class="ndp-credit">📄 <a href="/ressources/pong_6_adversaire/main.cpp" download>main.cpp de l'étape 6</a></p>

<!--
Juste après le déplacement de la balle.
Un adversaire parfait est facile à programmer, et pas amusant : l'équilibrage
reviendra dans Pokémon.
Quand la balle sort, il faut relancer le programme : c'est le premier
exercice.
-->

---
layout: default
breadcrumb: 1 — Pong / Étape 7
clicks: 6
---

# Étape 7 — Ranger

Nos commentaires annonçaient déjà les fonctions.

<div class="mt-6 mx-auto" style="max-width: 50rem">
<SchemaBoucle :steps="$clicks" fonctions />
</div>

<!--
Faire relire le code de l'étape 6 : Préparer, Les événements, Mettre à jour,
Dessiner, Nettoyer. Chaque commentaire annonce un morceau qui a un seul
rôle : c'est une fonction toute trouvée.
Dernier clic : la boucle. Les trois temps du milieu se répètent à chaque
image, dans tous les jeux.
-->

---
layout: split
breadcrumb: 1 — Pong / Étape 7
---

# Partager les variables

<div class="mt-4 text-base">

- Une variable créée dans `main()` n'existe **que dans `main()`**
- Or `update()` déplace la balle, et `draw()` la dessine
- On sort donc les variables partagées **au-dessus** de `main()`
- `nullptr` : une carte de visite **vierge**, que `setup()` remplira

</div>

::right::

```cpp
void setup();
void handleInputs();
void update();
void draw();
void clean();
```

```cpp
SDL_Window* window{ nullptr };
SDL_Renderer* renderer{ nullptr };
bool gameover{ false };
SDL_FRect leftPaddle{ 0, 300, 25, 100 };
SDL_FRect rightPaddle{ 775, 100, 25, 100 };
SDL_FRect ball{ 400, 300, 25, 25 };
float ballSpeedX{ -4 };
float ballSpeedY{ 2 };
```

<!--
On avait dit d'user le moins possible des variables globales. Ici elles sont
commodes, et on les accepte. Hors de tout bloc, elles existent pendant tout
le programme. Les classes donneront une meilleure réponse dans
Lunar Lander.
Garder aussi les prototypes de nonColliding et colliding.
-->

---
layout: split
breadcrumb: 1 — Pong / Étape 7
---

# `setup()`, et son piège

<div class="mt-4 text-base">

`window = ...`, **sans** `SDL_Window*` devant.

</div>

<div v-click class="mt-5 text-base">

Avec le type, on crée une **nouvelle** variable dans la pile, qui disparaît à l'accolade. La fenêtre reste dans le tas, sa carte est perdue, la globale reste vierge : rien ne se dessine.

</div>

::right::

```cpp
// Prépare SDL, la fenêtre et le renderer
void setup() {
    SDL_Init(SDL_INIT_VIDEO);
    window = SDL_CreateWindow("Pong", 800, 600, 0);
    renderer = SDL_CreateRenderer(window, nullptr);
    SDL_SetRenderVSync(renderer, 1);
}
```

```cpp
// Rend à SDL tout ce qu'on lui a demandé
void clean() {
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}
```

<!--
Erreur presque garantie : on copie-colle depuis main(), et le type vient avec.
Le compilateur ne dit rien. C'est la portée des variables, vue avec les
fonctions.
-->

---
layout: split
breadcrumb: 1 — Pong / Étape 7
---

# Tout le jeu en trois lignes

<div class="mt-2 text-base">

Les autres morceaux déménagent **sans changer une ligne** :

| Fonction | Reçoit |
|---|---|
| `handleInputs()` | *Les événements* |
| `update()` | *Mettre à jour*, et les rebonds |
| `draw()` | *Dessiner* |

</div>

<div class="essai">

**Essaie** : mets `update();` en commentaire. Que peux-tu encore faire ? Puis essaie avec `handleInputs();`, et avec `draw();`.

</div>

::right::

```cpp {4-8|all}
int main() {
    setup();

    while (!gameover) {
        handleInputs();
        update();
        draw();
    }

    clean();
    return 0;
}
```

<p class="ndp-credit">📄 <a href="/ressources/pong_7_fonctions/main.cpp" download>main.cpp de l'étape 7</a></p>

<!--
setup, update, draw : c'est ce qu'openFrameworks faisait depuis le début.
Essaie : sans update, la raquette bouge encore, la balle non. Sans
handleInputs, la croix ne répond plus (arrêter depuis Visual Studio). Sans
draw, rien ne s'affiche, et la boucle perd son rythme, puisque c'est
SDL_RenderPresent qui attend l'écran.
-->

---
layout: default
breadcrumb: 1 — Pong / À vous
---

# À vous (1/3)

<div class="mt-6 text-base">

**1 · La balle perdue** — quand la balle sort à gauche ou à droite, remets-la au centre, avec sa vitesse de départ. Écris une fonction `resetBall()`.

</div>

<div class="mt-8 text-base">

**2 · Le score** — compte les points de chaque joueur, et affiche-les dans la console avec `cout` à chaque point marqué. À quel endroit de `update()` faut-il les compter ?

</div>

<!--
1. resetBall : ball.x = 400; ball.y = 300; ballSpeedX = -4; ballSpeedY = 2;
   Appel dans update() : if (ball.x + ball.w < 0 || ball.x > 800).
   Oubli classique : la vitesse, qui a augmenté pendant l'échange.
2. Juste avant resetBall(), en séparant les deux cas : la balle sort à gauche,
   l'adversaire marque ; à droite, c'est le joueur. Compté après resetBall(),
   on ne sait plus de quel côté elle est sortie. Il faut #include <iostream>.
-->

---
layout: default
breadcrumb: 1 — Pong / À vous
---

# À vous (2/3)

<div class="mt-6 text-base">

**3 · Lire avant de lancer** — que répond `colliding(a, b)` ? Fais un dessin avant de vérifier. Et si `b.x` vaut 140 ? Et s'il vaut exactement 150 ?

```cpp
SDL_FRect a{ 100, 100, 50, 50 };
SDL_FRect b{ 160, 120, 50, 50 };
```

</div>

<div class="mt-8 text-base">

**4 · La pause** — la barre d'espace (`SDL_SCANCODE_SPACE`) met le jeu en pause, puis le relance. Une variable `bool paused` suffit. Quelle fonction de la boucle ne faut-il plus appeler pendant la pause ?

</div>

<!--
3. Le bord droit de a est à 150. b.x = 160 : 160 > 150, donc false, ils ne se
   touchent pas. 140 : true. 150 : 150 > 150 est faux, donc true, bord à bord
   compte comme un contact.
4. paused = !paused; à l'appui, et if (!paused) { update(); } dans main().
   Il faut garder handleInputs(), sinon on ne peut plus sortir de la pause.
-->

---
layout: default
breadcrumb: 1 — Pong / À vous
---

# À vous (3/3)

<div class="mt-6 text-base">

**5 · Viser** — la balle repart toujours avec le même angle. Change `ballSpeedY` selon l'endroit touché : vers le haut si la balle tape le haut de la raquette, vers le bas si elle tape le bas.

</div>

<div class="mt-6 text-base">

**6 · 🔥 À deux** — remplace l'adversaire par un deuxième joueur, avec deux autres touches. Appuyez tous les deux en même temps, sans relâcher : qu'est-ce qui ne va pas ? Cherche une solution avec un `bool` par touche, et l'événement `SDL_EVENT_KEY_UP`, envoyé quand une touche est relâchée.

</div>

<div class="mt-6 text-sm op-75">
<b>🔥</b> = exercice avancé
</div>

<p class="ndp-credit">📄 <a href="/ressources/cours/pdf/01-pong.pdf" download>cours complet (PDF)</a> · <a href="/ressources/cours/01-pong.md" download>md</a></p>

<!--
5. Comparer les centres : float ecart = (ball.y + ball.h / 2) -
   (leftPaddle.y + leftPaddle.h / 2); puis ballSpeedY = ecart * 0.08f;
   Au centre, la balle part tout droit ; au bord, elle part en biais.
6. La répétition du clavier ne marche que pour la dernière touche enfoncée :
   l'un des deux joueurs s'arrête. Un bool par touche, vrai à KEY_DOWN, faux à
   KEY_UP, et le déplacement dans update(). C'est la technique de Lunar
   Lander.
-->

---
layout: statement
breadcrumb: 1 — Pong
---

# Lire, mettre à jour, dessiner. Et recommencer.

<!--
La phrase à retenir du bloc. Transition : la position de la balle est dans
ball, mais sa vitesse est à côté, dans deux variables séparées. On aimerait
une boîte Ball qui contienne tout. Le bloc 2 apprend à fabriquer ses propres
boîtes.
-->
