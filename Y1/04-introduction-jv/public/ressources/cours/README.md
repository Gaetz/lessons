# Introduction au jeu vidéo — cours

Chaque étape est un programme complet qui tourne, et part de l'étape précédente. Son dossier contient l'état final, pour comparer.

## 1 — Pong

| Cours | Dossiers | Ce qu'on apprend |
|---|---|---|
| [Écrire sa première boucle de jeu avec SDL3](01-pong.md) | pong_1_fenetre … pong_7_fonctions | fenêtre, événements, dessin, vitesse, collision, adversaire, boucle de jeu |

## 2 — Pokémon

| Cours | Dossiers | Ce qu'on apprend |
|---|---|---|
| [Un combat avec des `struct`](02-pokemon-struct.md) | pokemon_1_fiche … pokemon_6_carte_de_visite | `struct`, `vector` de `struct`, copies, fonctions qui reçoivent et renvoient une `struct`, pointeur |
| [De la `struct` à la classe](03-pokemon-classes.md) | pokemon_7_classe … pokemon_11_heritage | `public` / `private` / `protected`, fonctions membres, encapsulation, héritage, `virtual` / `override` |

## 3 — Lunar Lander

| Cours | Dossiers | Ce qu'on apprend |
|---|---|---|
| [Des objets à l'écran](04-lunar-lander.md) | lunar_1_sonde … lunar_12_tableau_de_bord, lunar_images | images, accélération, touche maintenue, `.h` / `.cpp`, classe `Sprite`, héritage, nettoyage, rotation, sinus et cosinus, alunissage |

## 4 — Casse-brique

| Cours | Dossiers | Ce qu'on apprend |
|---|---|---|
| [Une impression de déjà-vu](05-casse-brique.md) | casse_1_base … casse_12_optimisation | constantes d'équilibrage, classes sans héritage, boucles imbriquées, `vector` modifié par index, `continue` et `break`, états du jeu, découpage de l'espace |

## PDF

Les PDF de `pdf/` se régénèrent depuis la racine du dépôt :

```
node scripts/docs-pdf.mjs Y1/04-introduction-jv
```
