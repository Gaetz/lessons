# Y1/04-introduction-jv — introduction au jeu vidéo

État : **documents et code des trois blocs écrits** (`01-pong.md`,
`02-pokemon-struct.md`, `03-pokemon-classes.md`, `04-lunar-lander.md`,
`05-casse-brique.md`, un dossier par étape). **Diapos des quatre blocs écrites**
(160 diapos en tout, PDF exporté sans erreur).

## Cadre

Module entre **Code et pixels** (Y1/01) et **Introduction à la 3D** (Y1/06).
On quitte openFrameworks pour SDL3 : la boucle de jeu qu'`ofApp` cachait,
on l'écrit soi-même. Puis on range le code : `struct`, classes, héritage.

Prérequis réutilisés de Y1/01 : conditions, boucles et hasard (06 bis),
`string` et `vector` (06 ter), fonctions (06 quater). **Les `struct` ne sont
pas un prérequis** : le bloc 2 les enseigne comme si on les voyait pour la
première fois, sans renvoi au cours 08 de Y1/01. De même pour les fonctions
membres (2B) et le découpage `.h` / `.cpp` (L3).

Fil rouge : **ranger ce qui va ensemble**. Des rectangles et des fonctions
(Pong), des fiches puis des objets (Pokémon), une famille d'objets
(Lunar Lander).

Code de référence : dépôt `CoursBTS`, dossiers `00_IntroSDL`, `01_Pokemon`,
`01_Pokemon++`, `02_LunarLander`, `03_CasseBrique`. C'est l'état final de chaque
partie ; les étapes ci-dessous y mènent.

## Règles pédagogiques

- **Copier d'abord.** Affectation, paramètre, `for (Sprite star : stars)` :
  on copie chaque fois que c'est possible. « La fonction renvoie, l'appelant
  range le résultat » est la règle.
- **Pas de références (`&` dans un type).** Elles n'ont pas été introduites.
- **Le moins de pointeurs possible** : ceux que SDL impose, et une seule
  étape dédiée (P6).
- **Le terme exact est « adresse mémoire », l'image est la carte de visite.**
  Un pointeur contient l'adresse mémoire d'un objet. La carte de visite sert à
  distinguer l'adresse de l'objet entier ; copier la carte ne copie pas
  l'objet. Pas d'autre image.
- **Le `&`** se lit « l'adresse de ». Si une fonction demande une étoile et
  qu'on a une variable ordinaire, on met un `&` (Pong, étape 2).

| Écriture | Avec la carte de visite |
|---|---|
| `SDL_Window* window` | une carte qui mène à la fenêtre, rangée chez SDL |
| `nullptr` | une carte vierge |
| `&event`, `&ball` | l'adresse mémoire de `event`, de `ball` |
| `carte->hp` | aller à l'adresse de la carte, ouvrir `hp` |
| une variable de la **pile** | libérée toute seule à l'accolade fermante ; la carte elle-même y est rangée |
| un objet du **tas** | reste jusqu'à ce qu'on le libère ; on ne le retrouve que par sa carte |
| `SDL_DestroyTexture(texture)` | l'endroit est vidé ; toutes les cartes qui y menaient sont périmées |

## Bloc 1 — Pong : la boucle de jeu (`00_IntroSDL`)

| # | Étape | Ce qu'on apprend |
|---|---|---|
| S1 | Une fenêtre qui reste ouverte | projet SDL3, `while (!gameover)`, événements, **la carte de visite** (`window`, `renderer`, `&event`), **la pile et le tas** |
| S2 | Dessiner le terrain | effacer / dessiner / présenter ; `SDL_FRect`, une boîte à quatre cases fournie par SDL (on fabriquera les nôtres au bloc 2) |
| S3 | Bouger la raquette | `SDL_EVENT_KEY_DOWN`, modifier `leftPaddle.y` |
| S4 | Lancer la balle | vitesse, rebond en haut et en bas, synchronisation verticale |
| S5 | La collision | `nonColliding` puis `colliding` : lister les cas où ça ne touche pas, et inverser |
| S6 | L'adversaire | la raquette droite suit la balle : deux `if` suffisent pour une IA |
| S7 | Ranger | `setup`, `handleInputs`, `update`, `draw`, `clean` : on retrouve `ofApp` |

Ordre de S1 : d'abord la mémoire (pile, tas, adresse, oubli), puis le code lu
d'une traite (préparer, boucler, nettoyer).

Écarts avec `00_IntroSDL` : synchronisation verticale ajoutée en S4, après
avoir montré le problème ; vitesses recalées pour 60 images par seconde (balle
-4 et 2, adversaire 1.5) ; `nullptr` au lieu de `""` pour le renderer. La fonction
de nettoyage s'appelle `clean` et non `cleanup`, comme `Sprite::clean`. La balle
part vers le joueur : vers la droite, l'adversaire ratait toujours le premier
échange. Un joueur parfait le bat après 7 renvois, en 16 s (simulé).

La balle perdue n'est pas remise en jeu : c'est le premier exercice.

La vitesse dépend de la fréquence de l'écran (plus rapide à 144 Hz). Le temps
écoulé (*delta time*) n'est pas abordé.

TODO : confirmer sur le Visual Studio de la salle les intitulés de menus et de
messages d'erreur de la section « Installer SDL3 ».

Images `cours/img/pong-*.png` : captures des vrais programmes.

## Bloc 2 — Pokémon : de la `struct` à la classe

### 2A — D'abord les `struct` (`01_Pokemon`)

| # | Étape | Ce qu'on apprend |
|---|---|---|
| P1 | La fiche | le problème des dix-huit variables, `struct Pokemon`, le point |
| P2 | Les attaques | `struct Move`, `vector<Move>`, remplissage par accolades |
| P3 | Le premier coup | `premierAttaquant = pikachu` photocopie la fiche ; l'original reste intact |
| P4 | Le combat complet | `while`, K.O., équilibrage des valeurs |
| P5 | Des fonctions | recevoir et renvoyer une `struct` : `cible = attack(attaquant, cible)` |
| P6 | Blesser l'original | `Pokemon*`, `&`, `->`, `*` : la carte de visite au lieu de la photocopie |

P6 est une **parenthèse** : on compare les PV des originaux après le combat
(P5 contre P6), puis on revient aux copies pour la suite.

Valeurs changées en P4 par rapport à `CoursBTS` : Lance-Flammes 90 → 15,
Dracogriffe 70 → 10, PV de Pikachu 35 → 80. Avec les valeurs d'origine,
Pikachu tombe toujours au premier coup reçu. Avec les nouvelles, Dracaufeu
gagne environ deux fois sur trois (274 combats sur 400 simulés) : c'est la
réponse de l'« Essaie » de l'étape 4.

Les PV négatifs en fin de combat sont laissés exprès : ils motivent `setHp`.

### 2B — Ensuite les classes (`01_Pokemon++`)

| # | Étape | Ce qu'on apprend |
|---|---|---|
| P7 | `struct` → `class` | tout devient privé, le compilateur refuse ; `public:` répare ; classe et objet |
| P8 | Une fonction dans la classe | `displayState()`, `Pokemon::` ; elle travaille sur l'objet, pas sur une photocopie |
| P9 | Protéger les PV | les PV négatifs de 2A, puis `private`, `getHp` / `setHp` |
| P10 | Les stats se calculent | `computeStats()` ; même niveau = mêmes stats, ce qui motive P11 |
| P11 | `Pikachu` et `Dracaufeu` | héritage, `virtual` / `override`, `protected` |

P7 part de **P5** (les copies), pas de P6 (le pointeur).

Le combat reste sur des copies de type `Pokemon`. C'est correct tant que
`computeStats()` est appelée **avant** la copie ; un « Piège » de P11 le dit.

Écarts avec `01_Pokemon++` : `setHp` avec des `if` au lieu de `std::min` /
`std::max`, `displayState` ajoutée, attaques de Dracaufeu à 30 et 20 en P11.
Équilibre simulé sur 400 combats : P10, Pikachu gagne toujours au tour 2 ;
P11, 197 victoires de Dracaufeu, 203 de Pikachu.

Exercices : voir le document.

## Bloc 3 — Lunar Lander : des objets à l'écran (`02_LunarLander`)

| # | Étape | Ce qu'on apprend |
|---|---|---|
| L1 | Afficher la sonde | `SDL_LoadPNG`, surface puis texture, `SDL_RenderTexture` ; tout en variables globales |
| L2 | Tomber, pousser | vitesse, gravité, poussée ; touche maintenue = un `bool` (contraste avec S3) |
| L3 | La classe `Sprite` | texture, position et taille ensemble ; `load`, `draw`, `clean` ; `.h` / `.cpp` |
| L4 | Un ciel d'étoiles | `vector<Sprite>` : la classe resservie dix fois |
| L5 | `Lander` est un `Sprite` | héritage, la vitesse et le moteur rangés dans `Lander` |
| L6 | La flamme | `draw` redéfini, `private` → `protected`, `Sprite::load` / `Sprite::draw` |
| L7 | Tout nettoyer | `clean()` ; copier un `Sprite` copie la **carte** de la texture, pas l'image |
| L8 | Tourner | `angle` dans `Sprite`, `SDL_RenderTextureRotated`, angle gardé entre -180 et 180 |
| L9 | Pousser en biais | `vx`, sinus et cosinus, radians ; `THRUST` devient positive |
| L10 | La base | un `SDL_FRect` à une position horizontale aléatoire |
| L11 | Alunir ou s'écraser | `getRect()`, `colliding` repris de Pong, `canLand()` |
| L12 | Tableau de bord, rejouer | texte à l'écran, `getVy()`, `resetGame()` |

L8 à L12 vont au-delà de `02_LunarLander`, à la demande de l'auteur. Réussite :
sonde entièrement sur la base, `vy` < 1, angle entre -10 et 10. La limite sur
`vx` est un exercice. Vérifié par un pilote automatique : 60 alunissages sur 60,
en 460 images en moyenne (environ 8 s à 60 Hz). Le sinus et le cosinus sont
expliqués sans renvoi au cours 13 de Y1/01.

L7 boucle l'image de la carte de visite : `for (Sprite star : stars)` copie
le sprite, donc sa carte. Deux cartes, une seule image : dessiner marche.
Mais `clean()` sur la copie viderait l'endroit pour tout le monde. On nettoie
donc une seule fois, à la fin.

Écarts avec `02_LunarLander` : `flameDisplayed` s'appelle `engineOn` (elle
commande la poussée dès L5, la flamme n'arrive qu'en L6) ; `vx`, inutilisée,
n'arrive qu'en L9 ; `Lander::clean()` ajoutée. `SDL_DestroyRenderer` libère
aussi les textures : l'oubli est sans conséquence en fin de programme, le
document le dit.

`SDL_LoadPNG` demande **SDL 3.4** (la version de `CoursBTS` convient).
`Sprite` a des fonctions `virtual` sans destructeur virtuel : sans danger ici,
aucun objet n'est détruit à travers un pointeur ; clang avertit avec `-Wall`.

Images `cours/img/lunar-*.png` : captures des vrais programmes.
`lunar-9-poussee.svg` : schéma dessiné à la main.

Exercices : voir le document.

## Bloc 4 — Casse-brique : l'application (`03_CasseBrique`)

Chapitre d'**application** : plus rien de nouveau en C++, sauf le découpage de
l'espace. **Pas d'héritage** (demande de l'auteur) — trois classes sœurs,
`Ball`, `Paddle`, `Brick`, chacune en `.h` / `.cpp`.

Suit les étapes du chapitre VI du *Codex Ludorum* (« Application : casse-brique »),
qui donne les étapes et les algorithmes mais jamais le code. Ici le code est
donné, mais **après** l'algorithme en commentaires : l'encadré d'ouverture
demande d'essayer d'abord.

| # | Étape | Ce qu'on apprend | Codex |
|---|---|---|---|
| C1 | Une base propre | le squelette de Pong 7 : `setup`, `inputs`, `update`, `draw`, `clean` | 00 |
| C2 | La balle rebondit | constantes d'équilibrage en majuscules ; rebond = replacer + inverser | 01 |
| C3 | La classe `Ball` | la boîte promise à la fin de Pong ; `.h` / `.cpp`, `private` | — |
| C4 | La raquette | `Paddle`, touche maintenue (`KEY_DOWN` / `KEY_UP`), butées d'écran | 02 |
| C5 | Collision balle-raquette | `getRect()` renvoie une copie ; `bounceY` ; `colliding` repris de Pong | 03 |
| C6 | Une brique | pourquoi une classe et pas un `SDL_FRect` : il faudra l'effacer | 04 |
| C7 | Le mur | deux `for` imbriqués, `vector` + `push_back`, `BRICK_SEPARATOR` | 05, 06 |
| C8 | Casser les briques | `isDestroyed` ; `bricks[i]` contre la photocopie ; `continue`, `break` | 07, 08 |
| C9 | Trois vies | le mur du bas disparaît, `reset`, `SDL_RenderDebugTextFormat` | 09, 10 |
| C10 | Game Over | `return` en tête d'`update`, `resetGame()`, touche R | 11 |
| C11 | La victoire | `remainingBricks` compté, les trois états du jeu | 12 |
| C12 | Découpage de l'espace | coordonnées briques, `index = ligne * colonnes + colonne`, centre de la balle | optimisation |

Écarts avec `03_CasseBrique` :

- vitesses recalées pour 60 images par seconde et synchronisation verticale,
  comme dans Pong : balle 4, raquette 8 (au lieu de 0.1 et 0.2 sans vsync) ;
- `colliding` / `nonColliding` de Pong au lieu de `SDL_HasRectIntersectionFloat`,
  cité en passant ;
- un seul `bounceY(float)` au lieu des deux surcharges `inverseSpeedY` ;
  le côté du rebond est choisi dans `main.cpp` — la référence replace toujours
  la balle **sous** la brique, ce qui la téléporte quand elle arrive par-dessus ;
- `break` après la brique cassée : sans lui, deux briques touchées dans la même
  image inversent deux fois la vitesse et la balle traverse le mur (vu une fois
  sur une partie complète simulée) ;
- `paddle.isLeftPressed` rempli directement dans `inputs()`, comme `lander.engineOn`
  (la référence passe par deux globales `keyLeftPressed`) ;
- `setX` / `setY` prennent des `float` ; fonctions `init` / `close` renommées
  `setup` / `clean`, comme dans Pong ;
- vies, Game Over, victoire et optimisation ne sont pas dans `03_CasseBrique` :
  ils viennent du Codex.

Pas de **références** (`Brick&`), conformément aux règles du module : la
modification passe par l'index, qui est aussi l'outil de C12. Une parenthèse
d'une phrase signale leur existence, parce que le Codex et `03_CasseBrique`
les emploient.

Mur : 6 lignes de 8 briques de 100 × 25, collées au haut de l'écran. Le Codex
propose 5 × 8 en 100 × 32 ; les 6 lignes viennent de `03_CasseBrique`. L'origine
en (0, 0) est ce qui rend le calcul d'index de C12 aussi simple ; le décalage
du mur est l'exercice 5.

Équilibre vérifié par un pilote automatique (simulation de la logique d'`update`) :
un joueur parfait casse les 48 briques sans perdre une vie, en 10 158 images avec
la boucle de C8 (environ 170 s à 60 Hz) et 9 973 avec le découpage de l'espace.
Une raquette plus lente que la balle perd ses trois vies en 500 images.

L'étape 13 du Codex (les sons) n'est pas traitée : l'audio SDL n'est vu nulle
part dans le module. La dernière phrase du document le dit.

Images `cours/img/casse-*.png` : captures des vrais programmes (`casse-12-partie.png`
vient du pilote automatique).

Les douze dossiers `casse_1_base` … `casse_12_optimisation` compilent sans
avertissement (`cl /W3 /std:c++17`, SDL3 de `CoursBTS`).

Exercices : voir le document, repris en entier dans les quatre diapos « À vous ».

Diapos : `pages/04-casse-brique.md`, 40 diapos (pages 121 à 160 du deck complet).
Deux diapos par étape — trois pour C8, quatre pour C7, cinq pour C12, dont un
`statement` « L'optimisation prématurée est à l'origine du mal ici-bas. ». Les
**deux diapos de clôture du module** (« Le chemin parcouru » et le statement final)
ont été **déplacées depuis `pages/03-lunar-lander.md`** vers la fin de ce bloc,
qui est désormais le dernier : une quatrième puce y a été ajoutée.

## Structure

    slides.md                      couverture + src des pages
    pages/00-module.md             ouverture, carte du module
    pages/01-pong.md               bloc 1
    pages/02-pokemon.md            bloc 2
    pages/03-lunar-lander.md       bloc 3
    pages/04-casse-brique.md       bloc 4 + clôture du module
    public/ressources/             un dossier complet par étape (pong_1_fenetre, …)
    public/ressources/cours/       les documents + README.md, img/, pdf/
    components/                    les schémas (Schema*.vue)

**Ne pas renommer** les dossiers d'étape : les diapos les lient pour le
téléchargement (ligne `ndp-credit`).

## Diapos

Gabarit de Y1/01 et Y1/06 (voir leurs CLAUDE.md), avec ces choix :

- le code est celui des étapes, **désindenté** pour gagner de la largeur ;
- les surlignages par clic finissent par `|all`, pour que le PDF montre tout
  le code ;
- chaque étape finit par un « Essaie » (classe `.essai`, bleu NDP), sa réponse
  est dans les notes ;
- les exercices du document sont repris **en entier** dans les diapos « À
  vous », corrigés dans les notes ;
- `style.css` vient de Y1/06 ; il rend en plus les puces et les numéros de
  listes, que le thème n'affiche pas.

| Composant | Diapo | Clics |
|---|---|---|
| `SchemaCarteVisite` | Pong 1, la fenêtre et sa carte `window` | 2 (+ 1 pour la phrase) |
| `SchemaCarteVisite event` | Pong 1, après la boucle : `&event` | 1 (+ 1 pour la phrase) |
| `SchemaPileTas` | Pong 1, la pile se vide seule, le tas non | 3 (+ 1 pour la phrase) |
| `SchemaPasTouche` | Pong 5, les quatre cas sans contact | 5 |
| `SchemaBoucle` | Pong 7, la boucle de jeu (`fonctions` affiche les noms) | 6 |
| `SchemaPhotocopie` | Pokémon 3 (`mode="copie"`) et 6 (`mode="carte"`) | 3 |
| `SchemaHeritage` | Pokémon 11, la mère et ses deux filles | 3 |
| `SchemaCopieSprite` | Lunar 7, deux cartes, une seule image | 3 |
| `SchemaPoussee` | Lunar 9, cosinus et sinus calculés : 0°, 90°, 30°, 60° | 4 |
| `SchemaAlunissage` | Lunar 11, trois façons de rater, une de réussir | 4 |
| `SchemaBriques index` | Casse-brique 7, lignes, colonnes et ordre de création | 3 |
| `SchemaBriques balle` | Casse-brique 12, la brique sous la balle | 4 |

Diapos, document et PDF avancent ensemble : toute modification de l'un se
reporte dans les autres.

Noms en anglais comme dans `CoursBTS`, commentaires en français.
