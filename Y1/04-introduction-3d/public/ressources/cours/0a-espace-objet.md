# Cours 0A — L'espace objet

> **Avant** : *Code et pixels*, cours 00 (le repère de l'écran, `y` vers le bas), 02 (la boucle `for`), 06 ter (les tableaux à la C), 06 quater (fonctions, constantes globales), 07 (`glm::vec2`), 08 (`struct`), 16 (l'opérateur `? :`).
> **Comment travailler** : un projet neuf, créé avec le Project Generator ; on écrit dans `main.cpp`, `ofApp.h` et `ofApp.cpp`, par versions successives. `cube_0a_objet/ofApp.h` / `cube_0a_objet/ofApp.cpp`, et le `main.cpp` commun : la référence téléchargeable de l'état final.

Ce document ouvre le module **Introduction à la 3D**. Son idée : une image 3D n'est qu'une suite de calculs, des données jusqu'aux pixels. Son fil rouge : **rien n'est magique**. Avant d'utiliser la caméra d'openFrameworks ou la carte graphique, on calcule nous-mêmes ce qu'elles font ; quand elles prennent le relais, on sait exactement ce qu'on leur confie. Le module compte quatre blocs :

1. **Le pipeline à la main** (0A à 0E) : objet, monde, vue, projection, un sommet suivi jusqu'au pixel ;
2. **Le cube avec le GPU** (1A à 1F) : caméra, arêtes, faces, lumière, shader ;
3. **Le vaisseau** (V1 à V6) : un petit jeu 3D, de l'espace vide aux particules ;
4. **Introduction à Unity** : coder une horloge 3D, avec des objets, des composants, une hiérarchie et un script C#.

Chaque étape est un programme complet qui tourne, et chacune a son document. Celui-ci est le premier.

Dans *Code et pixels*, une image était un tableau de pixels. En 3D, un objet est d'abord une **liste de sommets**. Pendant cinq étapes (0A à 0E), on va suivre nous-mêmes le trajet d'un sommet jusqu'à l'écran, sans caméra et sans carte graphique : tous les calculs sont faits à la main avec glm, et le dessin reste en 2D, avec `ofDrawLine`. Première étape : le cube tel qu'il est défini, autour de **son propre centre**, et une première façon, naïve, de l'afficher. On attend un cube… on obtient un carré.

![Un carré blanc, huit sommets jaunes numérotés deux par deux au même endroit, axes rouge et vert](../img/0a-objet.png)

## 1. Étape 1 — le projet et la fenêtre

Remplace le contenu de `main.cpp` par le point d'entrée commun à toutes les étapes du module :

```cpp
#include "ofMain.h"
#include "ofApp.h"

// Point d'entree commun a toutes les etapes (cube et vaisseau).
//
// On garde le renderer OpenGL par defaut d'openFrameworks
// (OpenGL 2.1, pipeline fixe). Ca permet d'utiliser ofLight
// et les couleurs de sommets sans ecrire de shader,
// exactement comme dans la version pygame + PyOpenGL.
int main() {
	ofGLWindowSettings settings;
	settings.setSize(800, 600);
	settings.windowMode = OF_WINDOW;

	auto window = ofCreateWindow(settings);
	ofRunApp(window, std::make_shared<ofApp>());
	ofRunMainLoop();
}
```

Une fenêtre de **800 × 600**, la même pour tout le module : toutes les images de ce cours sont calculées pour cette taille. Le reste de `main()` crée la fenêtre et lance ton `ofApp` ; tu n'y toucheras plus. (Le commentaire parle d'une première version du cours écrite en Python, avec pygame : ne t'en occupe pas.)

Vide `ofApp.h` de tout ce qui n'est pas `setup()` et `draw()` :

```cpp
#pragma once
#include "ofMain.h"

// Etape 0A — L'espace objet
// Les 8 sommets du cube, definis autour de son propre centre.
// Affichage "naif" : on ignore z.

class ofApp : public ofBaseApp {
public:
	void setup() override;
	void draw() override;
};
```

Pas d'`update()` : dans cette étape, rien ne bouge. Dans `ofApp.cpp`, garde l'`#include` et écris `setup()` :

```cpp
#include "ofApp.h"
```

```cpp
void ofApp::setup() {
	ofSetFrameRate(60);
	ofBackground(26, 26, 31);
}
```

Sous `setup()`, laisse pour l'instant une fonction `void ofApp::draw()` vide (deux accolades) : on la remplit aux étapes 3 à 5. `ofBackground(26, 26, 31)`, posé une fois dans `setup()` comme au cours 01, donne le gris très sombre de tout le bloc.

> **Essaie** : lance. Une fenêtre vide, gris très sombre. Change la taille dans `settings.setSize`, relance, puis remets 800 × 600.

## 2. Étape 2 — le cube en données

Dans `ofApp.cpp`, **au-dessus** de `setup()`, les données du cube :

```cpp
static const glm::vec3 SOMMETS[8] = {
	{-1, -1,  1},  // 0 : avant bas gauche
	{ 1, -1,  1},  // 1 : avant bas droit
	{-1,  1,  1},  // 2 : avant haut gauche
	{ 1,  1,  1},  // 3 : avant haut droit
	{-1, -1, -1},  // 4 : arriere bas gauche
	{ 1, -1, -1},  // 5 : arriere bas droit
	{-1,  1, -1},  // 6 : arriere haut gauche
	{ 1,  1, -1},  // 7 : arriere haut droit
};

static const int ARETES[12][2] = {
	{0, 1}, {1, 3}, {3, 2}, {2, 0},  // face avant
	{4, 5}, {5, 7}, {7, 6}, {6, 4},  // face arriere
	{0, 4}, {1, 5}, {2, 6}, {3, 7},  // liens avant-arriere
};
```

Rien de nouveau à l'écran : ce sont des **données**. Le cube qu'elles décrivent, avec le repère (le schéma du fichier de référence) :

```
    6--------7        Y
   /|       /|        |
  2--------3 |        |
  | |      | |        +--- X
  | 4------|-5       /
  |/       |/       Z (vers nous)
  0--------1
```

- `glm::vec3` est une `struct` de trois `float`, `x`, `y`, `z` : le `glm::vec2` du cours 07 avec une coordonnée de plus. Chaque ligne `{-1, -1, 1}` en remplit une.
- Le repère 3D : **X** vers la droite, **Y vers le haut** (comme en maths, l'inverse de l'écran), **Z vers nous**. Le cube va de −1 à 1 sur chaque axe : un côté de 2, centré sur `(0, 0, 0)`. Ce sont des **unités**, pas des pixels : la conversion viendra à l'étape 3.
- Ces coordonnées disent la **forme** du cube, pas l'endroit où il se trouve dans une scène. C'est l'**espace objet** (ou espace local) : chaque objet a le sien, centré sur lui-même.
- Le **numéro** d'un sommet, c'est son **indice** dans le tableau `SOMMETS` : le sommet 3 est `SOMMETS[3]`, `(1, 1, 1)`.
- Une **arête** ne recopie pas de coordonnées : c'est une **paire d'indices**. `ARETES` est un tableau à deux dimensions (le plateau de morpion du cours 06 ter) : 12 arêtes de 2 sommets. Quatre devant, quatre derrière, quatre qui relient l'avant à l'arrière.

Un sommet est partagé par trois arêtes, mais n'est écrit qu'**une fois** : si on le déplace, les trois arêtes suivent. Cette idée, des sommets d'un côté et des indices qui les relient de l'autre, reviendra telle quelle avec `ofMesh` (étape 1B).

Les tableaux sont à la C (cours 06 ter) : leur taille est fixe, et c'est voulu, un cube a toujours huit sommets. `const` : ils ne changeront pas ; ce sont des constantes globales (cours 06 quater), visibles dans tout le fichier. `static` les réserve à ce fichier.

> **Essaie** : sur papier, avec le schéma. Quelles arêtes touchent le sommet 3 ? Quels quatre sommets forment la face du **haut** ? Retrouve dans `ARETES` les quatre arêtes de cette face.

## 3. Étape 3 — de la 3D aux pixels

Sous les tableaux, toujours au-dessus de `setup()` :

```cpp
constexpr float ECHELLE = 80.0f;  // pixels par unite

// Conversion naive : coordonnees 3D -> pixels, en ignorant z.
// Attention : a l'ecran, Y va vers le BAS. On inverse donc y.
static glm::vec2 versEcranNaif(glm::vec3 p) {
	return glm::vec2(
		ofGetWidth() / 2.0f + p.x * ECHELLE,
		ofGetHeight() / 2.0f - p.y * ECHELLE
	);
}
```

Et dans `draw()`, les axes :

```cpp
	// --- Axes ---
	glm::vec2 origine = versEcranNaif(glm::vec3(0, 0, 0));
	glm::vec2 axeX = versEcranNaif(glm::vec3(3, 0, 0));
	glm::vec2 axeY = versEcranNaif(glm::vec3(0, 3, 0));

	ofSetLineWidth(2);
	ofSetColor(255, 0, 0);
	ofDrawLine(origine.x, origine.y, axeX.x, axeX.y);
	ofSetColor(0, 255, 0);
	ofDrawLine(origine.x, origine.y, axeY.x, axeY.y);
	// L'axe Z pointe vers nous : on ne le voit que comme un point
	ofSetColor(0, 0, 255);
	ofDrawCircle(origine.x, origine.y, 4);
```

Deux traits partent du centre de la fenêtre, un rouge vers la droite, un vert vers le haut, et un point bleu au milieu.

**`versEcranNaif` transforme un point 3D en pixel.** Elle reçoit un `glm::vec3` et renvoie un `glm::vec2` :

- **1 unité = 80 pixels** : c'est `ECHELLE`. `constexpr` déclare une constante dont la valeur est connue dès la compilation, comme `const`.
- `ofGetWidth() / 2.0f` : le point `(0, 0, 0)` tombe au **centre** de la fenêtre, et non dans le coin.
- `- p.y` : à l'écran, `y` grandit vers le **bas** (cours 00) ; dans le repère 3D, vers le **haut**. On inverse, le même retournement que le `- sin` du cours 13.
- Et `p.z` ? Il n'apparaît **nulle part**. C'est tout l'affichage naïf : on **oublie z**.

`glm::vec3 p` : un paramètre comme ceux de *Code et pixels* : la fonction reçoit une **copie** du point (cours 07). Un `glm::vec3`, ce n'est que trois `float` : la copie ne coûte rien. Tout le bloc fait de même, matrices comprises.

Les axes : un axe est un segment entre deux points 3D, convertis comme les autres — de l'origine à `(3, 0, 0)` pour X, à `(0, 3, 0)` pour Y. X rouge, Y vert, Z bleu : c'est la convention des logiciels 3D (Blender, Maya, Unreal), RGB = XYZ. L'axe Z pointe **vers nous** ; vu de face, il se réduit à un point, d'où le petit cercle bleu.

> **Essaie** : avant de lancer, calcule où tombe le bout de l'axe X, `(3, 0, 0)`, dans la fenêtre de 800 × 600. Vérifie. Puis passe `ECHELLE` à 40 : tout se resserre vers le centre.

## 4. Étape 4 — les arêtes

À la suite, dans `draw()` :

```cpp
	// --- Convertir les 8 sommets en pixels ---
	glm::vec2 ecran[8];
	for (int i = 0; i < 8; i++) {
		ecran[i] = versEcranNaif(SOMMETS[i]);
	}

	// --- Aretes ---
	ofSetColor(255);
	for (int i = 0; i < 12; i++) {
		glm::vec2 a = ecran[ARETES[i][0]];
		glm::vec2 b = ecran[ARETES[i][1]];
		ofDrawLine(a.x, a.y, b.x, b.y);
	}
```

Un carré blanc. Douze arêtes dessinées… et un carré.

- La première boucle convertit les 8 sommets **une fois**, dans un tableau de pixels `ecran`, rangé dans le même ordre que `SOMMETS` : `ecran[3]` est le pixel du sommet 3.
- La seconde parcourt les 12 arêtes. `ecran[ARETES[i][0]]` se lit de l'intérieur vers l'extérieur : l'arête `i`, son premier sommet, la position à l'écran de ce sommet.
- `ofSetLineWidth(2)`, posé pour les axes, est toujours actif : les arêtes sont épaisses aussi.

Pourquoi un carré ? Puisque `z` est oublié, le sommet 0 `(-1, -1, 1)` et le sommet 4 `(-1, -1, -1)` tombent **au même pixel**. Pareil pour 1 et 5, 2 et 6, 3 et 7. Les quatre arêtes de derrière se superposent à celles de devant, et les quatre qui relient l'avant à l'arrière n'ont plus de longueur.

> **Essaie** : dans `SOMMETS`, remplace le sommet 7 par `{ 1,  1, -3}`. Rien ne change : seul son `z` a bougé. Puis par `{ 2,  2, -1}` : cette fois le carré se déforme. Remets `{ 1,  1, -1}`.

## 5. Étape 5 — numéroter les sommets

À la suite, et cette fois on ferme `draw()` :

```cpp
	// --- Sommets et leurs coordonnees ---
	for (int i = 0; i < 8; i++) {
		ofSetColor(255, 200, 0);
		ofDrawCircle(ecran[i].x, ecran[i].y, 4);

		std::string texte = ofToString(i) + " ("
			+ ofToString(SOMMETS[i].x, 0) + ", "
			+ ofToString(SOMMETS[i].y, 0) + ", "
			+ ofToString(SOMMETS[i].z, 0) + ")";

		// Les sommets avant et arriere tombent au meme pixel :
		// on decale le texte vers le haut (avant) ou le bas (arriere)
		float decalage = (SOMMETS[i].z > 0) ? -10.0f : 20.0f;
		ofDrawBitmapString(texte, ecran[i].x + 8, ecran[i].y + decalage);
	}

	// --- Explications ---
	ofSetColor(200);
	ofDrawBitmapString("ETAPE 0A - Espace objet", 20, 30);
	ofDrawBitmapString("Les sommets sont definis autour du centre de l'objet.", 20, 50);
	ofDrawBitmapString("Affichage naif : on ignore z -> on ne voit qu'un carre.", 20, 66);
}
```

Chaque coin du carré porte maintenant un point jaune et **deux** étiquettes : le programme le dit lui-même, deux sommets différents au même endroit.

- `ofToString(valeur, 0)` : le nombre en texte, **sans décimale** (`-1` plutôt que `-1.000000`). On colle les morceaux avec `+`, comme les `std::string` du cours 04.
- `condition ? a : b` (cours 16) choisit le décalage : un sommet de l'avant (`z > 0`) a son texte **au-dessus** du point (−10 pixels), un sommet de l'arrière **en dessous** (+20). Sans ça, les deux étiquettes s'écriraient l'une sur l'autre.
- `ofDrawBitmapString(texte, x, y)` écrit du texte dans la fenêtre, à partir du point `(x, y)` — sans accents, que sa petite police affiche mal.

Le texte d'aide, en gris, en haut à gauche, résume l'étape. Le programme est complet.

> **Essaie** : n'affiche les étiquettes que pour les sommets de l'avant — un `if` autour des deux dernières lignes de la boucle.

## Exercices

1. **Lire avant de lancer** — dans la fenêtre de 800 × 600, avec `ECHELLE` à 80 : à quel pixel tombe le sommet 3, `(1, 1, 1)` ? Et le sommet 4, `(-1, -1, -1)` ? Réponds sur papier, puis vérifie : affiche `ofToString(ecran[3].x)` et `ofToString(ecran[3].y)` avec `ofDrawBitmapString`.

2. **La pyramide** — remplace le cube par une pyramide à base carrée : quatre sommets à la base (`y = -1`), un sommet en haut, `(0, 1, 0)`. Combien de sommets, combien d'arêtes ? Change la taille des tableaux et les bornes des boucles (`8` et `12` apparaissent plusieurs fois : n'en oublie pas). Que montre l'affichage naïf ?

3. **Vue de dessus** — écris `versEcranDessus`, une copie de `versEcranNaif` qui oublie `y` au lieu de `z` : `p.x` à l'horizontale, `p.z` à la verticale. Utilise-la à la place de `versEcranNaif`. Quels sommets se superposent maintenant ? Que deviennent les axes ?

4. **Les trois vues** *(plus costaud)* — comme un plan d'architecte, ou les vues de face, de dessus et de côté d'un logiciel 3D : dessine le cube trois fois, côte à côte, chaque fois en oubliant une coordonnée différente. Une seule fonction de dessin, qui reçoit un décalage en pixels et le numéro de l'axe oublié, vaut mieux que trois copies des boucles. Réduis `ECHELLE` pour que tout tienne dans la fenêtre.

## Ce qu'il faut retenir

- Un objet 3D est une **liste de sommets**, définis autour de **son propre centre** : l'espace objet. Ces coordonnées disent la forme, pas la place.
- Le numéro d'un sommet est son **indice** ; une arête est une **paire d'indices**, pas une copie de coordonnées.
- Repère 3D : X à droite, **Y en haut**, Z vers nous ; couleurs RGB = XYZ.
- Passer aux pixels : centrer, multiplier par une échelle, **inverser y**.
- Oublier `z`, c'est l'affichage naïf : l'avant et l'arrière se superposent, le cube devient un carré. Il faut des transformations pour voir le volume : c'est l'objet des trois étapes suivantes.
- Les paramètres sont des **copies**, `glm::vec3` comme `int` : la fonction lit le point, elle **renvoie** son résultat.

## Le code de l'étape

L'état final est dans [`cube_0a_objet/ofApp.h`](../cube_0a_objet/ofApp.h) et [`cube_0a_objet/ofApp.cpp`](../cube_0a_objet/ofApp.cpp), avec le [`main.cpp`](../main.cpp) commun, à la racine des ressources : la référence téléchargeable. Le `ofApp.cpp` de référence commence par un long commentaire qui résume l'étape (le schéma du cube en fait partie) ; le recopier est facultatif.
