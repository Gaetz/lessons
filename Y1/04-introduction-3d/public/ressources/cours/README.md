# Introduction à la 3D — cours

Un document par étape, pour des débutants qui ont fait **Code et pixels** (C++ et openFrameworks) et passent de l'image à la 3D. Chaque étape est un programme complet qui tourne ; il part du programme de l'étape précédente. Le dossier de l'étape (`cube_0b_monde/`, `vaisseau_4_ennemis/`…) contient `ofApp.h` / `ofApp.cpp` : la référence téléchargeable de l'état final. Le `main.cpp` commun est à la racine du dossier ressources (sauf pour 1F, qui a le sien).

## 1 — Le pipeline à la main

On calcule nous-mêmes, avec glm, ce que la caméra et le GPU feront ensuite : un sommet passe de l'objet au monde, à la vue, à la projection, puis aux pixels.

| # | Cours | Dossier | Ce qu'on apprend |
|---|---|---|---|
| 0A | [L'espace objet](0a-espace-objet.md) | cube_0a_objet | sommets, arêtes, affichage naïf |
| 0B | [Le monde : la matrice MODEL](0b-monde.md) | cube_0b_monde | matrice model, translate / rotate / scale, ordre des transformations |
| 0C | [La vue : la matrice VIEW](0c-vue.md) | cube_0c_vue | matrice view, `glm::lookAt`, la caméra n'existe pas |
| 0D | [La projection : de la vue aux pixels](0d-projection.md) | cube_0d_projection | perspective, division par w, viewport, orthographique, une `struct` en retour |
| 0E | [Le trajet d'un sommet](0e-trajet.md) | cube_0e_trajet | les coordonnées d'un sommet dans chaque repère, le rôle de w |

## 2 — Le cube avec le GPU

Les mêmes calculs, confiés à openFrameworks puis à un shader.

| # | Cours | Dossier | Ce qu'on apprend |
|---|---|---|---|
| 1A | [La fenêtre et la caméra](1a-fenetre-camera.md) | cube_1a_fenetre | `ofCamera`, repère 3D, test de profondeur |
| 1B | [Les arêtes : `ofMesh`](1b-aretes.md) | cube_1b_aretes | `ofMesh`, sommets et indices, lignes |
| 1C | [Les faces : des triangles](1c-faces.md) | cube_1c_faces | triangles, sens anti-horaire, sommets dupliqués |
| 1D | [L'éclairage](1d-eclairage.md) | cube_1d_eclairage | normales, `ofLight` |
| 1F | [MVP dans un shader](1f-shader.md) | cube_1f_shader | vertex et fragment shader, uniforms, OpenGL 3.3 |

## 3 — Le vaisseau

Un petit jeu 3D, de l'espace vide aux particules.

| # | Cours | Dossier | Ce qu'on apprend |
|---|---|---|---|
| V1 | [L'espace vide](v1-espace.md) | vaisseau_1_espace | champ d'étoiles, défilement |
| V2 | [Le vaisseau](v2-vaisseau.md) | vaisseau_2_vaisseau | mesh en triangles, `glm::mix`, `ofPushMatrix` |
| V3 | [Les tirs](v3-tirs.md) | vaisseau_3_tirs | mettre à jour puis nettoyer, `ofRemove` |
| V4 | [Ennemis et collisions](v4-ennemis.md) | vaisseau_4_ennemis | apparition, collision par distance, score |
| V5 | [Le jeu complet](v5-jeu-complet.md) | vaisseau_5_jeu_complet | état du jeu dans une `struct`, vies, game over |
| V6 | [Les particules](v6-particules.md) | vaisseau_6_particules | explosions, durée de vie, transparence |

## 4 — Introduction à Unity : coder une horloge 3D

Les mêmes idées, rangées dans un moteur : objets, composants, hiérarchie, script C#.

| # | Cours | Dossier | Ce qu'on apprend |
|---|---|---|---|
| U | [Introduction à Unity : coder une horloge 3D](u-horloge-unity.md) | unity_u6_composant … unity_u10_continu | éditeur, Transform, hiérarchie et pivots, matériaux, `MonoBehaviour`, `Awake` / `Update`, `DateTime` |

Adapté du tutoriel [Game Objects and Scripts](https://catlikecoding.com/unity/tutorials/basics/game-objects-and-scripts/) de Jasper Flick, Catlike Coding (code sous licence MIT-0).

## Illustrations

Les images de `../img/` sont des rendus reconstitués : `img/rendu.py` refait en Python le calcul des programmes (mêmes matrices, même fenêtre), et un script par bloc les produit (`generer_bloc1.py`, `generer_bloc2.py`, `generer_bloc3.py`, `generer_unity.py`). Il faut Pillow et numpy :

```
python -m pip install pillow numpy
cd img
python generer_bloc1.py
```

Des captures d'écran des vrais programmes peuvent les remplacer en gardant les mêmes noms de fichiers.

## PDF

Les PDF de `pdf/` se régénèrent depuis la racine du dépôt :

```
node scripts/docs-pdf.mjs Y1/04-introduction-3d
```
