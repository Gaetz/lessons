# Cours 0B — Le monde : la matrice MODEL

> **Avant** : cours 0A ; *Code et pixels*, cours 00 (ranger un dessin dans une fonction), 05 (la souris), 06 quater (fonctions et surcharge), 13 (radians, `ofTranslate`).
> **Comment travailler** : on part du programme de 0A, dans `ofApp.h` et `ofApp.cpp`, par versions successives. `cube_0b_monde/ofApp.h` / `cube_0b_monde/ofApp.cpp` : la référence téléchargeable de l'état final.

En 0A, le cube restait dans son propre repère, centré sur lui-même. Pour le poser dans une scène, il faut dire **où** il est, **orienté comment**, et **de quelle taille** : c'est le travail de la matrice **MODEL**, qui fait passer chaque sommet de l'espace objet à l'espace **monde**. Le même cube, avec deux matrices différentes, devient deux objets : un grand cube blanc à gauche que la souris fait tourner, un petit cube bleu à droite qui tourne tout seul. L'affichage reste naïf (on oublie toujours `z`), mais comme les cubes tournent, leurs sommets bougent en `x` et en `y` : on voit enfin du volume.

![Un grand cube blanc tourné à gauche, un petit cube bleu à droite, la matrice MODEL affichée en haut](../img/0b-monde.png)

## 1. Étape 1 — une fonction pour dessiner un cube

Dans `ofApp.h`, deux fonctions à nous, dans une nouvelle section `private` :

```cpp
#pragma once
#include "ofMain.h"

// Etape 0B — Objet -> Monde (matrice MODEL)
// Le meme cube place deux fois dans le monde,
// avec deux matrices model differentes.

class ofApp : public ofBaseApp {
public:
	void setup() override;
	void draw() override;

private:
	void dessinerCube(const glm::mat4& model, const ofColor& couleur);
	void afficherMatrice(const std::string& nom, const glm::mat4& m, float x, float y);
};
```

Dans `ofApp.cpp`, une ligne de plus sous le premier `#include` :

```cpp
#include "ofApp.h"
#include "glm/gtc/matrix_transform.hpp"
```

Et **tout en bas** du fichier, sous `draw()`, la première des deux fonctions :

```cpp
void ofApp::dessinerCube(const glm::mat4& model, const ofColor& couleur) {
	glm::vec2 ecran[8];
	for (int i = 0; i < 8; i++) {
		// Objet -> Monde
		// On ajoute w = 1 : coordonnees homogenes.
		// C'est ce 1 qui permet a la matrice 4x4 de faire
		// aussi les translations.
		glm::vec4 monde = model * glm::vec4(SOMMETS[i], 1.0f);

		// Monde -> Ecran (naif)
		ecran[i] = versEcranNaif(glm::vec3(monde));
	}

	ofSetColor(couleur);
	ofSetLineWidth(2);
	for (int i = 0; i < 12; i++) {
		glm::vec2 a = ecran[ARETES[i][0]];
		glm::vec2 b = ecran[ARETES[i][1]];
		ofDrawLine(a.x, a.y, b.x, b.y);
	}
}
```

Ce sont les deux boucles de 0A, rangées dans une fonction, avec **une ligne de plus** : avant de convertir un sommet en pixels, on le multiplie par la matrice `model`.

- `glm::mat4` est une **matrice** 4 × 4 : un tableau de 16 nombres qui code une transformation. Multiplier un point par la matrice, c'est lui appliquer la transformation : `sommet_monde = model * sommet_objet`, une multiplication par sommet.
- La multiplication se fait avec un `glm::vec4` : on ajoute aux trois coordonnées une quatrième, **w = 1**. Ce sont les **coordonnées homogènes**. Pourquoi ? Une matrice 3 × 3 sait tourner et agrandir un point, mais pas le **déplacer** ; la quatrième colonne de la matrice 4 × 4, multipliée par ce `1`, ajoute la translation. On verra ces nombres à l'écran à l'étape 3.
- `glm::vec3(monde)` garde `x`, `y`, `z` et jette `w` : `versEcranNaif` attend un `glm::vec3`.
- `matrix_transform.hpp` apporte les fonctions qui fabriquent les matrices (`glm::translate`, `glm::rotate`, `glm::scale`) : elles servent à l'étape 2.

C'est le geste de la `funnyFace` du cours 00 : **une fonction, autant de cubes qu'on veut**, chacun avec sa matrice et sa couleur. Les deux fonctions sont en `private` : elles ne servent qu'à `ofApp` lui-même, personne d'autre n'a à les appeler. `afficherMatrice` est annoncée mais pas encore écrite : tant que personne ne l'appelle, le programme compile.

> **Essaie** : lance. Rien ne change : la fonction existe, mais personne ne l'appelle. Ajoute à la fin de `draw()` la ligne `dessinerCube(glm::mat4(1.0f), ofColor(255, 0, 0));`. Un carré rouge se pose exactement sur le blanc : `glm::mat4(1.0f)` est la matrice **identité**, celle qui ne fait rien. Retire la ligne.

## 2. Étape 2 — deux matrices MODEL

Remplace **tout** le `draw()` de 0A par celui-ci (on le complétera aux étapes 3 et 4 : ferme-le pour l'instant par une accolade après les deux `dessinerCube`) :

```cpp
void ofApp::draw() {
	// =========================================
	// Cube A : a gauche, tourne avec la souris
	// =========================================
	float angleY = ofMap(ofGetMouseX(), 0, ofGetWidth(), -180, 180);
	float angleX = ofMap(ofGetMouseY(), 0, ofGetHeight(), -180, 180);

	glm::mat4 modelA(1.0f);  // identite : "ne fait rien"
	modelA = glm::translate(modelA, glm::vec3(-2, 0, 0));
	modelA = glm::rotate(modelA, glm::radians(angleY), glm::vec3(0, 1, 0));
	modelA = glm::rotate(modelA, glm::radians(angleX), glm::vec3(1, 0, 0));

	// =========================================
	// Cube B : a droite, deux fois plus petit,
	// tourne tout seul (angle en radians)
	// =========================================
	glm::mat4 modelB(1.0f);
	modelB = glm::translate(modelB, glm::vec3(2.5f, 0, 0));
	modelB = glm::rotate(modelB, ofGetElapsedTimef(), glm::vec3(0, 1, 0));
	modelB = glm::scale(modelB, glm::vec3(0.5f));

	// --- Axes du MONDE ---
	glm::vec2 origine = versEcranNaif(glm::vec3(0, 0, 0));
	glm::vec2 axeX = versEcranNaif(glm::vec3(1, 0, 0));
	glm::vec2 axeY = versEcranNaif(glm::vec3(0, 1, 0));
	ofSetLineWidth(2);
	ofSetColor(255, 0, 0);
	ofDrawLine(origine.x, origine.y, axeX.x, axeX.y);
	ofSetColor(0, 255, 0);
	ofDrawLine(origine.x, origine.y, axeY.x, axeY.y);

	// --- Les deux instances du meme cube ---
	dessinerCube(modelA, ofColor(255));
	dessinerCube(modelB, ofColor(100, 180, 255));
```

Deux cubes : le blanc à gauche suit la souris, le bleu à droite tourne sur lui-même.

**Fabriquer une matrice MODEL.** On part de l'**identité**, `glm::mat4 modelA(1.0f)`, et chaque appel lui **ajoute** une transformation :

- `glm::translate(m, glm::vec3(-2, 0, 0))` : déplacer de 2 unités vers la gauche ;
- `glm::rotate(m, angle, axe)` : tourner d'un angle autour d'un axe — `(0, 1, 0)` est l'axe Y, vertical ; `(1, 0, 0)` l'axe X ;
- `glm::scale(m, glm::vec3(0.5f))` : réduire de moitié sur les trois axes.

Chaque fonction prend la matrice actuelle et renvoie la matrice complétée : d'où la forme `modelA = glm::translate(modelA, ...)`.

**Le cube A** tourne avec la souris. `ofMap(valeur, debut, fin, nouveauDebut, nouvelleFin)` convertit un intervalle en un autre : la souris de 0 à la largeur de la fenêtre devient un angle de −180 à 180 degrés. Souris au centre : angle 0. `glm::rotate` attend des **radians** (cours 13) : `glm::radians(angleY)` convertit les degrés.

**Le cube B** tourne tout seul : `ofGetElapsedTimef()`, le temps écoulé en secondes, sert directement d'angle, **en radians**. Un tour vaut 2π : le cube fait un tour en un peu plus de six secondes. Il est à droite, deux fois plus petit.

**Les axes du monde** restent au centre de la fenêtre, longs d'**une** unité cette fois (le point bleu de Z a disparu) : c'est l'origine du monde, autour de laquelle les deux cubes sont placés. Deux appels de `dessinerCube`, deux matrices : le **même** cube dessiné deux fois. On parle de deux **instances** d'un même objet ; un jeu qui affiche cent arbres identiques ne stocke qu'un arbre, et cent matrices.

### L'ordre des transformations compte

Pour le cube B, le code appelle `translate`, puis `rotate`, puis `scale`. La matrice obtenue s'écrit `model = T * R * S`, et elle s'applique au sommet **de droite à gauche** : d'abord l'échelle (`S`), puis la rotation (`R`), puis la translation (`T`). Le cube est réduit et tourné **pendant qu'il est encore centré sur l'origine** — il tourne donc sur lui-même — puis seulement envoyé à droite.

Pour le cube A, même lecture : `T * Ry * Rx`, la rotation autour de X d'abord, puis celle autour de Y, puis le déplacement.

C'est l'erreur la plus fréquente en 3D, et elle reviendra (le vaisseau, l'horloge Unity) : quand un objet ne tourne pas là où on l'attend, regarder **l'ordre**.

> **Essaie** : prédis d'abord, puis vérifie. Pour le cube B, échange les lignes `translate` et `rotate`. Que fait le cube ? (Il ne tourne plus sur lui-même : il est d'abord envoyé à droite, puis la rotation le fait tourner **autour de l'origine** du monde.) Remets l'ordre d'origine.

## 3. Étape 3 — afficher la matrice

Pour lire les 16 nombres de `modelA`, il faut les écrire proprement. Sous `versEcranNaif`, avant `setup()` :

```cpp
static std::string formater(float v) {
	std::string s = ofToString(v, 2);
	while (s.size() < 6) {
		s = " " + s;
	}
	return s;
}

static std::string formater(const glm::vec4& v) {
	return "(" + formater(v.x) + " " + formater(v.y) + " "
		+ formater(v.z) + " " + formater(v.w) + ")";
}
```

Tout en bas du fichier, sous `dessinerCube`, la fonction annoncée à l'étape 1 :

```cpp
void ofApp::afficherMatrice(const std::string& nom, const glm::mat4& m, float x, float y) {
	ofSetColor(200);
	ofDrawBitmapString(nom, x, y);
	// glm range ses matrices par COLONNE : m[colonne][ligne]
	for (int ligne = 0; ligne < 4; ligne++) {
		std::string texte;
		for (int col = 0; col < 4; col++) {
			texte += formater(m[col][ligne]) + " ";
		}
		ofDrawBitmapString(texte, x, y + 16 + ligne * 14);
	}
	// La derniere colonne contient la translation (-2, 0, 0)
}
```

Et dans `draw()`, après les deux `dessinerCube` :

```cpp
	// --- Informations ---
	ofSetColor(200);
	ofDrawBitmapString("ETAPE 0B - Objet -> Monde (MODEL)", 20, 30);
	afficherMatrice("MODEL du cube A", modelA, 20, 60);
```

En haut à gauche, quatre lignes de quatre nombres : la matrice du cube A, qui change quand la souris bouge.

- `formater(float)` : `ofToString(v, 2)` écrit le nombre avec **deux décimales**, puis la boucle `while` ajoute des espaces **à gauche** jusqu'à 6 caractères. Tous les nombres ont la même largeur : les colonnes s'alignent.
- Deux fonctions portent le **même nom** avec des paramètres différents : c'est la **surcharge** (cours 06 quater). Le compilateur choisit selon le type passé. La version `glm::vec4` appelle quatre fois la version `float` ; elle servira à l'étape 4.
- `afficherMatrice` : une double boucle, comme les pixels d'une image. glm range ses matrices **par colonne** : `m[col][ligne]` et non `m[ligne][col]`, d'où l'ordre inversé des indices. On affiche ligne par ligne, 14 pixels plus bas à chaque fois.

**Lire la matrice.** La **dernière colonne** contient la translation : `-2`, `0`, `0`, la position du cube A dans le monde. Les trois premières colonnes contiennent la rotation : elles changent avec la souris. La dernière ligne reste `0 0 0 1`.

> **Essaie** : place la souris au centre exact de la fenêtre. Que lis-tu dans les trois premières colonnes ? Puis bouge la souris : qu'est-ce qui change, qu'est-ce qui reste ?

## 4. Étape 4 — le trajet d'un sommet

Sous `ECHELLE`, une constante :

```cpp
constexpr int SOMMET_SUIVI = 3;
```

Et à la fin de `draw()`, après l'appel à `afficherMatrice`, les dernières lignes ; cette fois on ferme `draw()` pour de bon :

```cpp
	glm::vec4 local(SOMMETS[SOMMET_SUIVI], 1.0f);
	glm::vec4 monde = modelA * local;
	float y = ofGetHeight() - 50;
	ofSetColor(255, 200, 0);
	ofDrawBitmapString("Sommet " + ofToString(SOMMET_SUIVI) + " du cube A (cercle jaune)", 20, y);
	ofSetColor(200);
	ofDrawBitmapString("objet          " + formater(local), 20, y + 14);
	ofDrawBitmapString("monde = M * p  " + formater(monde), 20, y + 28);

	ofSetColor(255, 200, 0);
	glm::vec2 p = versEcranNaif(glm::vec3(monde));
	ofNoFill();
	ofDrawCircle(p.x, p.y, 8);
	ofFill();
}
```

Un cercle jaune entoure un coin du cube A, et en bas de la fenêtre s'affichent ses coordonnées, avant et après MODEL.

C'est le calcul de `dessinerCube`, pour **un seul** sommet, le numéro 3, dont on garde le résultat pour l'afficher :

- `objet` ne change jamais : `(1, 1, 1, 1)`. C'est la forme du cube, elle est fixe.
- `monde = M * p` change avec la souris : c'est la place du sommet dans la scène.
- Le `w` reste à 1 après MODEL : un `translate`, un `rotate` ou un `scale` ne le touchent pas. (À l'étape 0D, une autre matrice le fera bouger.)
- `ofNoFill()` dessine un cercle **vide** autour du sommet ; `ofFill()` rétablit le remplissage pour la suite.

> **Essaie** : passe `SOMMET_SUIVI` à 4. Puis, souris au centre, calcule à la main la position monde du sommet 3 : la matrice ne fait plus qu'une translation de `(-2, 0, 0)`. Remets 3 et vérifie.

## Exercices

1. **Lire avant de lancer** — la souris est au centre exact de la fenêtre : les deux angles valent 0. Écris les quatre lignes de la matrice MODEL du cube A que le programme va afficher. Où est alors le sommet 3 dans le monde ? Vérifie.

2. **Un troisième cube** — ajoute un cube C, vert, posé **au-dessus** de l'origine, `(0, 2.5, 0)`, et **aplati** : une échelle différente sur chaque axe, `glm::vec3(1, 0.2f, 1)`. Une matrice de plus, un appel de plus : `dessinerCube` ne change pas.

3. **L'ordre, encore** — pour le cube B, mets l'appel à `scale` **en premier**, avant `translate`. Avant de lancer : le cube est-il toujours à 2,5 unités de l'origine ? Plus près ? Plus loin ? Explique avec la lecture de droite à gauche.

4. **La lune** *(plus costaud)* — un petit cube, au quart de la taille, qui tourne **autour du cube A** et le suit quand la souris le fait tourner. L'idée : sa matrice ne part pas de l'identité, mais de `modelA` ; on lui ajoute une rotation qui dépend du temps, puis une translation qui l'écarte, puis une échelle. Cherche l'ordre des trois appels. C'est une **hiérarchie** : l'objet enfant hérite des transformations du parent — tu la retrouveras dans tous les moteurs.

## Ce qu'il faut retenir

- La matrice **MODEL** place l'objet dans le monde : `sommet_monde = model * sommet_objet`.
- On part de l'**identité** `glm::mat4(1.0f)`, et on ajoute `glm::translate`, `glm::rotate` (en **radians**), `glm::scale`.
- **w = 1** (coordonnées homogènes) : c'est ce 1 qui permet à la matrice 4 × 4 de faire aussi les translations.
- `model = T * R * S` s'applique **de droite à gauche** : échelle, rotation, translation. L'ordre change le résultat.
- Un même objet, plusieurs matrices : plusieurs **instances**. Une fonction, autant de cubes qu'on veut.
- glm range ses matrices **par colonne** : `m[colonne][ligne]` ; la dernière colonne contient la translation.
- La **surcharge** : deux fonctions de même nom, le compilateur choisit selon le type.

## Le code de l'étape

L'état final est dans [`cube_0b_monde/ofApp.h`](../cube_0b_monde/ofApp.h) et [`cube_0b_monde/ofApp.cpp`](../cube_0b_monde/ofApp.cpp) : la référence téléchargeable. Les tableaux `SOMMETS` et `ARETES` y sont écrits en plus compact, sans les commentaires de 0A : même contenu, tu peux garder les tiens. `versEcranNaif`, `ECHELLE` et `setup()` n'ont pas changé.
