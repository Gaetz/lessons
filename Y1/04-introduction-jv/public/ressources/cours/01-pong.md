# Cours 01 — Pong : écrire sa première boucle de jeu avec SDL3

> **Avant** : les variables, `if`, `while`, les fonctions et les variables globales ; `setup()`, `update()` et `draw()` d'openFrameworks.
>
> **Comment travailler** : un projet *Application console* dans Visual Studio, tout dans `main.cpp`. Le programme tourne à la fin de chaque étape. Les dossiers `pong_1_fenetre` à `pong_7_fonctions` contiennent le `main.cpp` complet de chaque étape, pour comparer.

Deux raquettes, une balle, un adversaire : on va programmer un Pong.

![La partie terminée : deux raquettes blanches et une balle rouge sur fond bleu nuit](img/pong-7-partie.png)

Avec openFrameworks, tu remplissais `setup()`, `update()` et `draw()`, et quelqu'un d'autre les appelait au bon moment. Cette fois, ce quelqu'un, c'est toi. On utilise **SDL3**, une bibliothèque qui sait ouvrir une fenêtre, lire le clavier et dessiner. Elle n'organise rien à ta place : la boucle de jeu, c'est toi qui l'écris.

## 1. Installer SDL3 dans le projet

Crée un projet *Application console* nommé `Pong`, puis :

1. **Le dossier** : copie le dossier `SDL3` fourni avec le cours à côté du fichier de solution. Il contient `include` (ce que le compilateur doit lire) et `lib` (SDL déjà compilée).
2. **La DLL** : copie `SDL3/lib/x64/SDL3.dll` à côté de ton `main.cpp`. Ton programme en a besoin pour se lancer.
3. **Les réglages** : choisis `Debug` et `x64` en haut de Visual Studio. Puis clic droit sur le projet, *Propriétés* :

| Où | Quoi ajouter |
|---|---|
| Répertoires VC++ → Répertoires Include | `$(SolutionDir)SDL3\include` |
| Répertoires VC++ → Répertoires de bibliothèques | `$(SolutionDir)SDL3\lib\x64` |
| Éditeur de liens → Entrée → Dépendances supplémentaires | `SDL3.lib` |

Si quelque chose manque, le message te dit quoi :

| Message | Ce qui manque |
|---|---|
| impossible d'ouvrir le fichier `SDL3/SDL.h` | le répertoire Include |
| impossible d'ouvrir le fichier `SDL3.lib` | le répertoire de bibliothèques |
| symbole externe non résolu `SDL_Init` | `SDL3.lib` dans les dépendances |
| `SDL3.dll` est introuvable, au lancement | la DLL à côté de `main.cpp` |

## 2. Étape 1 — une fenêtre qui reste ouverte

```cpp
#include <SDL3/SDL.h>

int main() {
    // Préparer
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* window = SDL_CreateWindow("Pong", 800, 600, 0);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);

    bool gameover{ false };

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

    // Nettoyer
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
```

Lance : une fenêtre s'ouvre, et se ferme quand tu cliques sur la croix. Elle est vide, c'est normal.

Deux choses sont nouvelles dans ce programme : l'**étoile** de `SDL_Window*`, et les lignes `Destroy` à la fin, alors qu'on n'a jamais détruit un `int`. Pour les comprendre, il faut d'abord savoir où un programme range ses données. On lira ensuite le code ligne par ligne.

### La pile : la mémoire automatique

Toutes les variables que tu crées dans une fonction sont rangées dans **la pile** (*stack*). Leur place est réservée à leur création, et libérée toute seule quand on sort du **bloc**, c'est-à-dire à l'accolade fermante :

```cpp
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

Tu n'as rien à faire : c'est pour cela qu'on n'a jamais détruit un `int`.

### Le tas : la mémoire manuelle

Ce qu'on range dans **le tas** (*heap*) y reste, même après l'accolade, **jusqu'à ce qu'on le libère soi-même**. C'est là que SDL range la fenêtre : `SDL_CreateWindow` lui réserve une place dans le tas, et `SDL_DestroyWindow` la libère.

Mais un objet du tas n'a pas de nom de variable. Comment le retrouver ?

### L'étoile : une adresse mémoire

SDL ne nous donne pas la fenêtre entière : elle nous donne son **adresse mémoire**, c'est-à-dire l'endroit où elle est rangée.

Pour ne pas confondre les deux, pense à une **carte de visite**. La carte n'est pas la personne : elle porte seulement son adresse. Elle est toute petite, même si elle mène à quelque chose de très grand.

```cpp
    SDL_Window* window = SDL_CreateWindow("Pong", 800, 600, 0);
```

`window` est une carte de visite : elle contient l'adresse de la fenêtre. Une variable qui contient une adresse mémoire s'appelle un **pointeur**, et l'étoile après le type l'annonce. Voilà pourquoi **le tas a besoin des pointeurs** : sans l'adresse, l'objet est introuvable.

Attention à ne pas tout mélanger : la variable `window` est dans la **pile**, mais ce n'est que la carte. La fenêtre, elle, est dans le **tas**.

| | La pile | Le tas |
|---|---|---|
| Réservée | à la création de la variable | sur demande : `SDL_CreateWindow` |
| Libérée | toute seule, à l'accolade fermante | par toi : `SDL_DestroyWindow` |
| On y accède | par le nom de la variable | par son adresse, dans un pointeur |
| Exemples | `gameover`, `event`, et la carte `window` | la fenêtre, le renderer |

Que se passe-t-il si on oublie de libérer ? À l'accolade, la carte `window` disparaît, comme toute variable de la pile. Mais la fenêtre reste dans le tas, et plus personne ne sait où elle est : on ne peut plus ni l'utiliser, ni la libérer. C'est une **fuite mémoire**.

![Pendant le jeu, la carte est dans la pile et la fenêtre dans le tas ; sans nettoyage, la carte disparaît et la fenêtre est perdue ; avec nettoyage, tout est rendu](img/pong-pile-tas.svg)

Quand le programme se termine, le système récupère toute sa mémoire : ici, l'oubli ne se verrait pas. Mais un jeu qui tourne pendant des heures, et qui oublie un peu de mémoire à chaque niveau, finit par en manquer.

### Le programme, en trois temps

Tu as maintenant tout ce qu'il faut pour lire le code. Tous les jeux ont ces trois temps : **préparer**, **boucler**, **nettoyer**.

**Préparer**

- `SDL_Init` réveille SDL. On lui demande la partie vidéo.
- `SDL_CreateWindow` crée une fenêtre : son titre, sa largeur, sa hauteur, et 0 pour « aucune option ».
- `SDL_CreateRenderer` crée le **renderer**, l'outil qui dessine dans cette fenêtre. `nullptr` veut dire ici « choisis toi-même la meilleure façon de dessiner ».

**Boucler**

`while (!gameover)` se lit « tant que la partie n'est pas finie ». Sans cette boucle, le programme arriverait tout de suite à la fin, et la fenêtre se fermerait aussitôt.

Pendant ce temps, le joueur agit : il clique, il appuie sur une touche. Chaque action est un **événement**, que SDL range dans une file d'attente.

- `SDL_Event event{};` prépare une boîte vide pour recevoir un événement. Elle est dans la pile : elle disparaît à la fin de chaque tour, et une nouvelle est créée au tour suivant.
- `SDL_PollEvent(&event)` prend l'événement suivant dans la file et le range dans notre boîte. Elle répond `true` tant qu'il y en avait un : le `while` vide donc toute la file.
- `&event` est **l'adresse mémoire de notre boîte**. Le signe `&` se lit « l'adresse de » : devant n'importe quelle variable, il dit où elle est rangée. SDL doit écrire dans notre boîte à nous, pas dans une copie : il lui faut donc son adresse.
- `SDL_EVENT_QUIT` est l'événement « on a cliqué sur la croix ».

**Nettoyer**

Ce qu'on a demandé à SDL, on le lui rend avec `SDL_DestroyWindow(window)` : « la fenêtre qui se trouve à cette adresse, détruis-la ». Il faut le faire **avant** que les cartes de visite disparaissent. On procède dans l'ordre inverse : le renderer, la fenêtre, puis SDL elle-même. La règle est simple : **à chaque `Create`, son `Destroy`**.

> **Essaie** : change le titre et la taille de la fenêtre. Puis mets la ligne `gameover = true;` en commentaire, et clique sur la croix. Que se passe-t-il, et pourquoi ? (Pour arrêter le programme : le carré rouge de Visual Studio.)

## 3. Étape 2 — dessiner le terrain

Deux raquettes et une balle : ce sont trois rectangles. Sous `gameover` :

```cpp
    SDL_FRect leftPaddle{ 0, 300, 25, 100 };
    SDL_FRect rightPaddle{ 775, 100, 25, 100 };
    SDL_FRect ball{ 400, 300, 25, 25 };
```

`SDL_FRect` est un type fourni par SDL : un rectangle, en nombres à virgule (`F` pour *float*). C'est une boîte à quatre cases :

| Case | Contenu | Pour `leftPaddle` |
|---|---|---|
| `x` | la position du bord gauche | 0 |
| `y` | la position du bord **haut** | 300 |
| `w` | la largeur (*width*) | 25 |
| `h` | la hauteur (*height*) | 100 |

On ouvre une case avec un point : `ball.x`, `leftPaddle.h`. Comme dans openFrameworks, le point (0, 0) est en haut à gauche, et `y` augmente **vers le bas**. La fenêtre fait 800 de large : la raquette droite, large de 25, commence à 775 pour toucher le bord.

Puis, dans la boucle de jeu, **après** le `while` des événements :

```cpp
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

![Le terrain : deux raquettes blanches, une balle rouge au centre](img/pong-2-terrain.png)

Dessiner une image se fait toujours dans cet ordre :

1. **Effacer** : `SDL_RenderClear` remplit toute la fenêtre avec la couleur choisie.
2. **Dessiner** : `SDL_SetRenderDrawColor` choisit une couleur (rouge, vert, bleu, opacité, de 0 à 255), et `SDL_RenderFillRect` remplit un rectangle. SDL demande l'adresse du rectangle, d'où le `&`.
3. **Présenter** : `SDL_RenderPresent` montre le résultat. Jusque-là, SDL dessinait sur une feuille cachée. Le joueur ne voit donc jamais une image à moitié faite.

### Quand faut-il un `&` ?

Pour `event`, SDL avait besoin de l'adresse pour **écrire** dans notre boîte. Ici, elle ne fait que **lire** le rectangle : une copie aurait pu suffire. Mais c'est la fonction qui décide de ce qu'elle veut recevoir, et elle le dit dans son prototype :

```cpp
bool SDL_RenderFillRect(SDL_Renderer* renderer, const SDL_FRect* rect);
```

`SDL_FRect*`, avec une étoile : elle veut l'**adresse** d'un rectangle, pas le rectangle. Le mot `const` est une promesse : « je le lis, je ne le modifie pas ».

| La fonction demande | On a | On écrit |
|---|---|---|
| `SDL_Event* event` | `event`, une variable ordinaire | `&event` |
| `const SDL_FRect* rect` | `ball`, une variable ordinaire | `&ball` |
| `SDL_Renderer* renderer` | `renderer`, déjà une adresse | `renderer` |

La règle : **si la fonction demande une étoile et que tu as une variable ordinaire, mets un `&`**. `renderer` n'en a pas besoin, car c'est déjà une adresse : celle que `SDL_CreateRenderer` nous a donnée.

> **Essaie** : retire le `&` devant `ball`, et lis l'erreur : le compilateur attendait une adresse, et tu lui donnes un rectangle. Remets-le. Ensuite, dessine le filet, un rectangle fin au milieu du terrain. Puis déplace `SDL_RenderClear` juste avant `SDL_RenderPresent` : que reste-t-il à l'écran ?

## 4. Étape 3 — bouger la raquette

Dans le `while` des événements, sous le `if` de `SDL_EVENT_QUIT` :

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

- `SDL_EVENT_KEY_DOWN` : une touche vient d'être enfoncée.
- `event.key.scancode` dit **laquelle**. `SDL_SCANCODE_UP` et `SDL_SCANCODE_DOWN` sont les flèches haut et bas.
- Pour monter, on **enlève** 20 à `y`, puisque `y` augmente vers le bas.

On ne redessine pas la raquette ici. On change seulement un nombre. Au tour de boucle suivant, tout est effacé puis redessiné au nouvel endroit. C'est ainsi que bougent tous les jeux : **on change des nombres, puis on redessine tout**.

Garde la flèche enfoncée : la raquette bouge une fois, attend un peu, puis avance par à-coups. C'est la répétition automatique du clavier, la même que dans un traitement de texte. On fera mieux dans le *Lunar Lander*.

> **Essaie** : la touche Échap (`SDL_SCANCODE_ESCAPE`) doit quitter le jeu. Puis empêche la raquette de sortir de la fenêtre, en haut et en bas.

## 5. Étape 4 — lancer la balle

Une balle qui avance, c'est une position qui change à chaque tour. Il faut donc une **vitesse**. Sous `ball` :

```cpp
    float ballSpeedX{ -4 };
    float ballSpeedY{ 2 };
```

À chaque tour, la balle avance de 4 pixels vers la gauche et de 2 vers le bas. Entre les événements et le dessin, ajoute :

```cpp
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

Lance… et la balle disparaît presque aussitôt. La boucle tourne aussi vite que l'ordinateur le peut, donc sans doute des centaines de fois par seconde ou plus. Et sur une machine plus rapide, la balle irait encore plus vite !

Il faut donner un **rythme** à la boucle. Juste après la création du renderer :

```cpp
    SDL_SetRenderVSync(renderer, 1);
```

C'est la **synchronisation verticale** : `SDL_RenderPresent` attend maintenant que l'écran soit prêt à afficher une nouvelle image. Sur un écran à 60 Hz, la boucle fait 60 tours par seconde, et la balle avance de 4 × 60 = 240 pixels par seconde.

Pour le rebond, changer de direction veut dire changer le **signe** de la vitesse : 2 devient -2, et la balle remonte. En bas, on compare `ball.y + ball.h`, car `ball.y` est le **haut** de la balle : pour avoir son bas, on ajoute sa hauteur.

La balle traverse la raquette et sort à gauche : c'est l'étape suivante.

> **Essaie** : mets `ballSpeedY` à 10, puis à 0. Que devient la trajectoire ? Puis fais rebondir la balle sur les bords gauche et droit, pour t'entraîner. Retire ce rebond avant de continuer.

## 6. Étape 5 — la collision

Comment savoir si la balle touche une raquette ? La question directe est difficile : elles peuvent se toucher par un coin, par un côté, ou l'une être dans l'autre. La question **inverse** est facile. Deux rectangles **ne se touchent pas** dans quatre cas seulement : l'un est entièrement à droite, à gauche, en dessous ou au-dessus de l'autre.

Les prototypes, au-dessus de `main()` :

```cpp
bool nonColliding(SDL_FRect a, SDL_FRect b);
bool colliding(SDL_FRect a, SDL_FRect b);
```

Les définitions, après `main()` :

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

Pour chaque cas, fais un dessin. `a.x` est le bord gauche de `a`, et `a.x + a.w` son bord droit. « `b` est à droite de `a` » veut donc dire : le bord gauche de `b` est plus loin que le bord droit de `a`.

Ensuite, `colliding` n'a plus qu'à répondre le contraire, avec `!`.

Nos deux fonctions demandent un `SDL_FRect`, **sans étoile**. On leur donnera donc les rectangles eux-mêmes, sans `&`, et elles en recevront une copie. Pour comparer des positions, c'est suffisant.

Dans la boucle, après les rebonds en haut et en bas :

```cpp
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

- `-ballSpeedX` renvoie la balle dans l'autre sens, et `* 1.1f` l'accélère de 10 % à chaque renvoi : l'échange devient de plus en plus difficile.
- La dernière ligne replace la balle **contre** la raquette. Sans elle, la balle pourrait rester à l'intérieur : au tour suivant, il y aurait encore collision, et elle repartirait dans le mauvais sens.

> **Essaie** : renvoie la balle avec la raquette gauche. Puis remplace `1.1f` par `1.5f`. Combien de renvois tiens-tu ?

## 7. Étape 6 — l'adversaire

La raquette droite doit jouer seule. Son raisonnement tient en une phrase : « si la balle est plus bas que moi, je descends ; si elle est plus haut, je monte ». Juste après le déplacement de la balle :

```cpp
        // L'adversaire suit la balle
        if (rightPaddle.y < ball.y) {
            rightPaddle.y = rightPaddle.y + 1.5f;
        }
        else if (rightPaddle.y > ball.y) {
            rightPaddle.y = rightPaddle.y - 1.5f;
        }
```

C'est ta première **intelligence artificielle** de jeu vidéo : quelques règles simples qui donnent l'impression que l'adversaire réfléchit.

Remarque les vitesses : la balle monte et descend de 2 pixels par tour, l'adversaire de 1,5 seulement. Il prend donc du retard, et on peut le battre. Un adversaire parfait serait facile à programmer, mais pas amusant.

Quand la balle sort, la partie s'arrête là, et il faut relancer le programme. Ce sera le premier exercice.

> **Essaie** : donne à l'adversaire une vitesse de `3.0f`, puis de `0.5f`. Trouve une valeur qui te donne une partie difficile, mais que tu peux gagner.

## 8. Étape 7 — ranger

Le jeu marche, mais tout est dans `main()`. Regarde les commentaires qu'on a laissés en chemin : *Préparer*, *Les événements*, *Mettre à jour*, *Dessiner*, *Nettoyer*. Chacun annonce un morceau qui a un seul rôle : ce sont des fonctions toutes trouvées.

```cpp
void setup();
void handleInputs();
void update();
void draw();
void clean();
```

Il y a un obstacle : une variable créée dans `main()` n'existe que dans `main()`. Or `update()` déplace la balle, et `draw()` la dessine. On sort donc les variables partagées **au-dessus** de `main()`, en variables globales. Elles ne sont dans aucun bloc : elles existent donc pendant tout le programme.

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

`window` et `renderer` commencent à `nullptr` : des cartes de visite **vierges** : elles ne contiennent encore aucune adresse. C'est `setup()` qui les remplit :

```cpp
// Prépare SDL, la fenêtre et le renderer
void setup() {
    SDL_Init(SDL_INIT_VIDEO);
    window = SDL_CreateWindow("Pong", 800, 600, 0);
    renderer = SDL_CreateRenderer(window, nullptr);
    SDL_SetRenderVSync(renderer, 1);
}
```

> **Piège** : dans `setup()`, n'écris pas `SDL_Window* window = ...`. Avec le type devant, tu créerais une **nouvelle** variable, dans la pile, qui disparaît à l'accolade de `setup()`. La fenêtre resterait dans le tas, mais sa carte serait perdue. La variable globale, elle, resterait vierge, et rien ne se dessinerait.

Déplace ensuite chaque morceau dans sa fonction, sans en changer une ligne :

| Fonction | Le morceau qu'elle reçoit |
|---|---|
| `handleInputs()` | *Les événements* : la boîte `event` et son `while` |
| `update()` | *Mettre à jour* : la balle, l'adversaire, les rebonds |
| `draw()` | *Dessiner* : de la première couleur à `SDL_RenderPresent` |
| `clean()` | *Nettoyer* : les deux `Destroy` et `SDL_Quit` |

Et voici tout ce qui reste dans `main()` :

```cpp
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

Tu reconnais ces noms : `setup`, `update`, `draw`. C'est ce qu'openFrameworks faisait pour toi depuis le début. La **boucle de jeu** tient en trois temps, répétés à chaque image : **lire** les actions du joueur, **mettre à jour** le monde, **dessiner**.

> **Essaie** : mets l'appel à `update();` en commentaire. Que peux-tu encore faire dans le jeu ? Remets-le, et essaie avec `handleInputs();`, puis avec `draw();`. (Sans `handleInputs()`, la croix ne répond plus : arrête le programme depuis Visual Studio.)

## Exercices

1. **La balle perdue** — quand la balle sort à gauche ou à droite, remets-la au centre, avec sa vitesse de départ. Écris une fonction `resetBall()`.

2. **Le score** — compte les points de chaque joueur, et affiche-les dans la console avec `cout` à chaque point marqué. À quel endroit de `update()` faut-il les compter ?

3. **Lire avant de lancer** — que répond `colliding(a, b)` ? Fais un dessin avant de vérifier.

   ```cpp
   SDL_FRect a{ 100, 100, 50, 50 };
   SDL_FRect b{ 160, 120, 50, 50 };
   ```

   Et si `b.x` vaut 140 ? Et s'il vaut exactement 150 ?

4. **La pause** — la barre d'espace (`SDL_SCANCODE_SPACE`) met le jeu en pause, puis le relance. Une variable `bool paused` suffit. Quelle fonction de la boucle ne faut-il plus appeler pendant la pause ?

5. **Viser** — la balle repart toujours avec le même angle. Change `ballSpeedY` selon l'endroit touché : vers le haut si la balle tape le haut de la raquette, vers le bas si elle tape le bas.

6. **À deux** *(plus costaud)* — remplace l'adversaire par un deuxième joueur, avec deux autres touches. Appuyez tous les deux en même temps, sans relâcher : qu'est-ce qui ne va pas ? Cherche une solution avec un `bool` par touche, et l'événement `SDL_EVENT_KEY_UP`, envoyé quand une touche est relâchée.

## Ce qu'il faut retenir

- Un jeu **prépare**, **boucle**, puis **nettoie**.
- La **boucle de jeu** répète trois temps à chaque image : lire les actions, mettre à jour, dessiner.
- Les actions du joueur sont des **événements**, rangés dans une file que `SDL_PollEvent` vide.
- Dessiner : **effacer**, **dessiner**, **présenter**. On ne déplace pas un dessin : on change des nombres, puis on redessine tout.
- Une **vitesse** est ce qu'on ajoute à la position à chaque tour. Rebondir, c'est changer son signe.
- La **synchronisation verticale** donne à la boucle le rythme de l'écran.
- Pour tester une collision, on cherche les cas où les rectangles **ne se touchent pas**, et on inverse.
- Un **pointeur** contient une **adresse mémoire** : l'endroit où un objet est rangé, pas l'objet entier. C'est une carte de visite.
- `&` devant une variable donne son adresse. Si une fonction demande une étoile, on lui donne une adresse : `&event`, `&ball`.
- La **pile** se libère toute seule, à l'accolade fermante. Le **tas** garde tout jusqu'à ce qu'on le libère soi-même, et on n'y accède que par un pointeur. À chaque `Create`, son `Destroy`.

Il reste une gêne : la position de la balle est dans `ball`, mais sa vitesse est à côté, dans deux variables séparées. On aimerait une boîte `Ball` qui contienne tout. Dans le prochain cours, tu apprendras à fabriquer **tes propres boîtes**.
