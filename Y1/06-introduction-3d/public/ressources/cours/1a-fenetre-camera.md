# Cours 1A — La fenêtre et la caméra

> **Avant** : étapes 0A à 0E (les matrices MODEL, VIEW et PROJECTION calculées avec glm) ; *Code et pixels*, cours 07 (une fonction à nous, annoncée dans le `.h`).
> **Comment travailler** : un projet openFrameworks **neuf**, créé avec le Project Generator ; tu remplaces le contenu de `main.cpp`, `ofApp.h` et `ofApp.cpp`, par versions successives. `cube_1a_fenetre/ofApp.h` / `ofApp.cpp` : la référence téléchargeable de l'état final ; le `main.cpp` commun est à la racine du dossier ressources.

Aux étapes 0A à 0E, on a tout calculé à la main : la matrice MODEL qui place l'objet, la matrice VIEW de la caméra, la matrice PROJECTION de la perspective, puis la division par w et le passage aux pixels. Ce bloc confie ce travail aux outils, en sachant ce qu'ils font. Premier outil : une **caméra** openFrameworks, qui construit pour nous VIEW et PROJECTION. Le résultat : trois axes colorés, vus en perspective, qui tournent avec la souris.

![Les trois axes X rouge, Y vert, Z bleu, vus en perspective sur fond gris très sombre](../img/1a-fenetre.png)

## 1. Étape 1 — le projet et la fenêtre

Crée un projet openFrameworks neuf. Remplace tout le contenu de `main.cpp` par le `main.cpp` commun du module :

```cpp
#include "ofMain.h"
#include "ofApp.h"

int main() {
	ofGLWindowSettings settings;
	settings.setSize(800, 600);
	settings.windowMode = OF_WINDOW;

	auto window = ofCreateWindow(settings);
	ofRunApp(window, std::make_shared<ofApp>());
	ofRunMainLoop();
}
```

Tout le contenu de `ofApp.h` :

```cpp
#pragma once
#include "ofMain.h"

class ofApp : public ofBaseApp {
public:
	void setup() override;
	void draw() override;

private:
	void dessinerAxes(float longueur);

	ofCamera camera;
};
```

Et, pour commencer, tout le contenu de `ofApp.cpp` :

```cpp
#include "ofApp.h"

void ofApp::setup() {
	ofSetFrameRate(60);
	ofBackground(26, 26, 31);
}

void ofApp::draw() {
}
```

Une fenêtre de 800 × 600, d'un gris presque noir, et rien dedans. Trois choses à voir dans ces fichiers.

**`main.cpp`** ouvre la fenêtre et lance `ofApp`. Il garde le renderer OpenGL **par défaut** d'openFrameworks : le pipeline dit « fixe », celui qui sait éclairer un objet sans qu'on écrive de programme pour la carte graphique. On s'en servira en 1D ; en 1F, on le quittera.

**`ofCamera camera;`** est une variable **membre** : déclarée dans le `.h`, elle est partagée par `setup()` (où on la règle) et `draw()` (où on s'en sert), comme les variables partagées de *Code et pixels*. Les deux sont rangées sous `private:` : seul `ofApp` y touche.

**`dessinerAxes`** est une fonction à nous, annoncée dans le `.h` comme au cours 07. On l'écrit à l'étape 2. Et il n'y a pas d'`update()` : rien ne bouge tout seul, l'angle se lira directement à la souris dans `draw()`.

> **Essaie** : change la couleur du fond, puis la taille de la fenêtre dans `main.cpp`. Remets ensuite 800 × 600 : tout le module compte dessus.

## 2. Étape 2 — la caméra et les axes

Complète `setup()` :

```cpp
void ofApp::setup() {
	ofSetFrameRate(60);
	ofBackground(26, 26, 31);

	camera.setFov(45);
	camera.setNearClip(0.1f);
	camera.setFarClip(50.0f);

	camera.setPosition(0, 0, 6);
	camera.lookAt(glm::vec3(0, 0, 0));
}
```

Remplace `draw()`, et ajoute en bas du fichier la fonction `dessinerAxes` :

```cpp
void ofApp::draw() {
	ofEnableDepthTest();
	camera.begin();

	dessinerAxes(3.0f);

	camera.end();
	ofDisableDepthTest();
}

void ofApp::dessinerAxes(float longueur) {
	// Convention : X = rouge, Y = vert, Z = bleu
	ofSetLineWidth(2);

	ofSetColor(255, 0, 0);
	ofDrawLine(glm::vec3(0, 0, 0), glm::vec3(longueur, 0, 0));

	ofSetColor(0, 255, 0);
	ofDrawLine(glm::vec3(0, 0, 0), glm::vec3(0, longueur, 0));

	ofSetColor(0, 0, 255);
	ofDrawLine(glm::vec3(0, 0, 0), glm::vec3(0, 0, longueur));
}
```

Un trait rouge vers la droite, un trait vert vers le haut, qui partent du centre de la fenêtre. Et le bleu ? Il est là, mais il pointe **droit sur toi** : vu de face, un segment qui vient vers l'œil se réduit à un point. L'étape 3 le fera apparaître.

**La caméra fabrique les deux matrices de 0C et 0D.**

- `setFov`, `setNearClip`, `setFarClip` règlent la **projection** : l'angle de vue vertical (45 degrés), le plan le plus proche et le plus lointain qu'on accepte de voir. C'est la matrice PROJECTION de 0D ; le rapport largeur / hauteur de la fenêtre, la caméra le calcule toute seule.
- `setPosition` et `lookAt` règlent la **vue** : une caméra en z = 6 qui regarde l'origine. C'est la matrice VIEW de 0C. Souviens-toi : il n'y a pas vraiment de caméra. Placer la caméra en z = 6, ou reculer tout le monde de 6, c'est **la même matrice** ; `ofCamera` calcule l'inverse de la position de la caméra, exactement comme `glm::lookAt`.

**`camera.begin()` et `camera.end()`** encadrent le dessin 3D : tout ce qui est dessiné entre les deux passe par VIEW et PROJECTION. Ensuite, la division par w et le passage aux pixels (le viewport de 0D), c'est la carte graphique qui les fait, toute seule.

**`ofEnableDepthTest()`** allume le **Z-buffer** : pour chaque pixel, la carte graphique retient la profondeur de ce qu'elle y a déjà dessiné, et ne dessine par-dessus que si le nouveau point est **plus proche**. Résultat : le plus proche cache le plus loin, quel que soit l'ordre du dessin. Avec trois traits, ça ne se voit guère ; dès qu'il y aura des faces (1C), ce sera indispensable. On l'éteint à la fin de `draw()` pour ne pas gêner un éventuel dessin 2D par-dessus. Pas besoin d'effacer l'écran : openFrameworks efface la couleur **et** la profondeur au début de chaque frame.

**`ofDrawLine` accepte des points 3D** : deux `glm::vec3` au lieu de deux couples `(x, y)`. Les trois axes suivent la convention de tous les logiciels 3D (Blender, Maya, Unreal) : X rouge, Y vert, Z bleu. Longueur 3 : le cube de l'étape suivante ira de −1 à 1, les axes en dépasseront.

> **Essaie** : recule la caméra en z = 12 — les axes rapetissent. Puis remets z = 6 et passe le fov à 90 : même effet, pour une autre raison. Enfin, place la caméra en `(4, 3, 6)` : l'axe bleu apparaît.

## 3. Étape 3 — tourner avec la souris

Dans `draw()`, entre `camera.begin();` et `dessinerAxes(3.0f);`, ajoute la rotation. Voici `draw()` complet :

```cpp
void ofApp::draw() {
	ofEnableDepthTest();
	camera.begin();

	float angleY = ofMap(ofGetMouseX(), 0, ofGetWidth(), -180, 180);
	float angleX = ofMap(ofGetMouseY(), 0, ofGetHeight(), -180, 180);
	ofRotateDeg(angleY, 0, 1, 0);  // autour de l'axe Y
	ofRotateDeg(angleX, 1, 0, 0);  // autour de l'axe X

	dessinerAxes(3.0f);

	camera.end();
	ofDisableDepthTest();
}
```

Promène la souris : les trois axes tournent, et le bleu sort enfin de l'écran.

`ofMap(valeur, debutA, finA, debutB, finB)` convertit une plage en une autre, comme en 0B : la position de la souris, entre 0 et la largeur de la fenêtre, devient un angle entre −180 et 180 degrés. Souris au centre : angle nul ; tout à gauche : −180.

`ofRotateDeg(angle, x, y, z)` tourne de `angle` degrés autour de l'axe `(x, y, z)` : `(0, 1, 0)` est l'axe Y, `(1, 0, 0)` l'axe X. Ces deux appels construisent la matrice **MODEL** de 0B, et la multiplient à la matrice courante : tout ce qui est dessiné ensuite est tourné. Ils viennent **après** `camera.begin()` : on tourne l'objet, pas la caméra.

> **Essaie** : échange les deux lignes `ofRotateDeg`. Le repère tourne-t-il de la même façon ? Rappelle-toi l'étape 0B : l'ordre des transformations compte.

## Exercices

1. **Lire avant de lancer** — la souris est en `(200, 450)` dans la fenêtre de 800 × 600. Que valent `angleY` et `angleX` ? Dans quel sens le repère a-t-il tourné autour de chaque axe par rapport à la vue de face ? Calcule, puis vérifie en affichant les deux angles dans la console avec `std::cout` (cours 04).

2. **Les demi-axes** — dans `dessinerAxes`, dessine aussi la partie **négative** de chaque axe, de l'origine à `-longueur`, dans une version plus sombre de sa couleur (par exemple `ofSetColor(100, 0, 0)` pour X).

3. **Deux repères** — après `dessinerAxes(3.0f);`, dessine un second repère plus petit (`dessinerAxes(1.0f)`), décalé de 2 unités sur X avec `ofTranslate(2, 0, 0)`. Encadre-le d'`ofPushMatrix` / `ofPopMatrix` (cours 13). Tourne-t-il avec le premier ? Tourne-t-il sur lui-même ou autour de l'origine ?

4. **La caméra en orbite** *(plus costaud)* — supprime les deux `ofRotateDeg` et fais tourner **la caméra** autour de l'origine à la place : au début de `draw()`, place-la avec `camera.setPosition(cos(t) * 6, 0, sin(t) * 6);` où `float t = ofGetElapsedTimef();`, puis rappelle `camera.lookAt(glm::vec3(0, 0, 0));` (un `lookAt` vaut pour une position donnée). Compare avec la rotation du monde : peux-tu obtenir la même image des deux façons ? C'est l'idée de 0C, à l'écran.

## Ce qu'il faut retenir

- `ofCamera` construit **VIEW** (`setPosition`, `lookAt`) et **PROJECTION** (`setFov`, `setNearClip`, `setFarClip`) : les matrices de 0C et 0D.
- Tout ce qui est dessiné entre `camera.begin()` et `camera.end()` passe par ces deux matrices ; la division par w et le viewport sont faits par la carte graphique.
- `ofRotateDeg` (et `ofTranslate`, `ofScale`) construisent la matrice **MODEL** ; l'ordre des appels compte.
- `ofEnableDepthTest()` : le **Z-buffer**, le plus proche cache le plus loin, quel que soit l'ordre du dessin.
- `ofDrawLine` accepte des `glm::vec3` ; les axes : X rouge, Y vert, Z bleu.
- `ofMap` convertit une plage en une autre : la souris devient un angle.
