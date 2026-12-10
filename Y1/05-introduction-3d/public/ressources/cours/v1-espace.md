# Cours V1 — L'espace vide

> **Avant** : bloc 2, étapes 1A (`ofCamera`, test de profondeur) et 1B (`ofMesh`) ; Code et pixels, cours 04 (`std::vector`) et 05 (`setup` / `update` / `draw`).
> **Comment travailler** : dans un projet openFrameworks neuf, créé comme pour Code et pixels ; tu modifies `main.cpp`, `ofApp.h` et `ofApp.cpp`. `vaisseau_1_espace/ofApp.h` / `ofApp.cpp`, et le `main.cpp` commun à la racine des ressources : la référence téléchargeable de l'état final.

Le bloc 3 réinvestit tout ce qui précède dans un petit jeu 3D, construit en six cours : un vaisseau, des tirs, des ennemis, des vies, des explosions. Chaque cours part du programme du précédent et produit un jeu qui tourne. On commence par le décor : trois cents points dans un grand volume, qui avancent vers nous et se recyclent au fond — un tunnel d'étoiles.

![Champ d'étoiles blanches sur fond bleu nuit, plus dense vers le centre](../img/v1-espace.png)

Rien de neuf, trois outils du bloc 2 réemployés : une **caméra** `ofCamera`, des positions 3D dans un `std::vector<glm::vec3>`, un `ofMesh` de **points**.

## 1. Étape 1 — une fenêtre de 800 × 600

Remplace le contenu de `main.cpp` :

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

Lance : une fenêtre vide, de 800 pixels sur 600. `main()` est le point de départ de tout programme C++ ; openFrameworks y prépare les réglages de la fenêtre (`setSize`, et `OF_WINDOW` pour une fenêtre plutôt que le plein écran), la crée, y installe ton `ofApp`, puis démarre la boucle `setup` / `update` / `draw` que tu connais.

Le commentaire dit l'essentiel : on garde le moteur de rendu OpenGL **par défaut**, celui des étapes 1A à 1D. Seule l'étape 1F, avec son shader, avait besoin d'un autre `main.cpp`. La « version pygame » dont il parle est une ancienne version Python du jeu : tu peux l'ignorer.

> **Essaie** : compare avec le `main.cpp` que contenait le projet neuf. Puis passe la fenêtre en 1280 × 720 et reviens à 800 × 600 : les images de ces cours ont été calculées pour cette taille.

## 2. Étape 2 — le programme entier

Le projet neuf déclare dans `ofApp.h` toute une série de fonctions (clavier, souris…) dont on n'a pas besoin. Remplace **tout** `ofApp.h` :

```cpp
#pragma once
#include "ofMain.h"

// Etape 1 — L'espace vide
// Un champ d'etoiles qui defile vers la camera.

class ofApp : public ofBaseApp {
public:
	void setup() override;
	void update() override;
	void draw() override;

private:
	void dessinerEtoiles();

	ofCamera camera;
	std::vector<glm::vec3> etoiles;
	ofMesh meshEtoiles;
	int frame = 0;
};
```

Et remplace **tout** `ofApp.cpp` — les fonctions du projet neuf qui n'ont plus de déclaration doivent disparaître, sinon le compilateur proteste :

```cpp
#include "ofApp.h"

// =============================================
// Etape 1 — L'espace vide
// =============================================
// Concepts :
//   - ofCamera : projection perspective + point de vue
//   - Des points dans l'espace (std::vector<glm::vec3>)
//   - Un ofMesh en mode OF_PRIMITIVE_POINTS
//
// Resultat : un tunnel d'etoiles (effet "vitesse lumiere")

void ofApp::setup() {
	ofSetFrameRate(60);
	ofBackground(5, 3, 20);

	// Equivalent de gluPerspective(60, ratio, 0.1, 200)
	camera.setFov(60);
	camera.setNearClip(0.1f);
	camera.setFarClip(200.0f);

	// Camera un peu au-dessus et en arriere, qui regarde le fond
	camera.setPosition(0, 2, 12);
	camera.lookAt(glm::vec3(0, 0, -20));

	// 300 etoiles reparties dans un grand volume
	for (int i = 0; i < 300; i++) {
		etoiles.push_back(glm::vec3(
			ofRandom(-20, 20),
			ofRandom(-20, 20),
			ofRandom(-100, 0)
		));
	}
}

void ofApp::update() {
	frame++;
}

void ofApp::draw() {
	ofEnableDepthTest();
	camera.begin();

	dessinerEtoiles();

	camera.end();
	ofDisableDepthTest();
}

void ofApp::dessinerEtoiles() {
	float defilement = frame * 0.2f;

	// On reconstruit le mesh a chaque frame,
	// car la position des etoiles change.
	meshEtoiles.clear();
	meshEtoiles.setMode(OF_PRIMITIVE_POINTS);

	for (const glm::vec3& e : etoiles) {
		// L'etoile avance vers nous, puis se recycle au fond.
		// On veut z dans [-100, 0[.
		// Attention : en C++, fmod garde le signe (fmod(-30, 100) = -30),
		// alors qu'en Python (-30) % 100 = 70. On corrige a la main.
		float z = fmod(e.z + defilement, 100.0f);
		if (z < 0) {
			z += 100.0f;
		}
		z -= 100.0f;

		meshEtoiles.addVertex(glm::vec3(e.x, e.y, z));
	}

	ofSetColor(255);
	glPointSize(2.0f);
	meshEtoiles.draw();
}
```

Lance : le tunnel d'étoiles. Ce programme est le **squelette du jeu** ; les cinq cours suivants n'ajouteront que ce qui change. Les trois étapes suivantes le relisent morceau par morceau.

Dans le `.h`, quatre variables partagées :

- `camera` : le point de vue et la perspective ;
- `etoiles` : les positions de départ des étoiles, qui **ne changent jamais** ;
- `meshEtoiles` : ce qu'on envoie au GPU, reconstruit à chaque frame ;
- `frame` : le compteur de frames, qui fait défiler le tunnel.

`dessinerEtoiles()` est une fonction à nous, rangée en `private` : `draw()` reste court et se lit comme la liste de ce qu'on dessine.

> **Essaie** : passe le nombre d'étoiles de 300 à 3000, puis à 30.

## 3. Étape 3 — la caméra

Reviens sur `setup()` :

```cpp
	// Equivalent de gluPerspective(60, ratio, 0.1, 200)
	camera.setFov(60);
	camera.setNearClip(0.1f);
	camera.setFarClip(200.0f);

	// Camera un peu au-dessus et en arriere, qui regarde le fond
	camera.setPosition(0, 2, 12);
	camera.lookAt(glm::vec3(0, 0, -20));
```

Les trois premières lignes règlent la **projection**, la matrice que tu as calculée à la main à l'étape 0D : un champ de vision de 60°, et on ne voit que ce qui est entre 0.1 et 200 unités de la caméra. Les deux suivantes règlent la **vue**, celle de l'étape 0C : la caméra est en `(0, 2, 12)`, un peu au-dessus et en arrière, et regarde le point `(0, 0, -20)`, au fond. On ne calcule plus rien à la main : `ofCamera` fabrique les deux matrices.

Avant, le fond bleu nuit `(5, 3, 20)` et 60 images par seconde. Après, les 300 étoiles :

```cpp
	for (int i = 0; i < 300; i++) {
		etoiles.push_back(glm::vec3(
			ofRandom(-20, 20),
			ofRandom(-20, 20),
			ofRandom(-100, 0)
		));
	}
```

Chacune est tirée au hasard (cours 03) dans un grand pavé : x et y entre −20 et 20, z entre −100 et 0, donc **devant** la caméra, qui regarde vers les z négatifs. `glm::vec3(x, y, z)` fabrique un point 3D, `push_back` l'ajoute au bout de la liste (cours 04).

Regarde l'image : les étoiles du centre sont loin, celles des bords sont proches. Personne n'a programmé ça, c'est la perspective seule qui donne la profondeur.

> **Essaie** : passe le champ de vision à 30°, puis à 100°. Puis remets 60 et passe le plan lointain (`setFarClip`) à 50 : que deviennent les étoiles du fond ?

## 4. Étape 4 — dessiner dans le monde 3D

```cpp
void ofApp::update() {
	frame++;
}

void ofApp::draw() {
	ofEnableDepthTest();
	camera.begin();

	dessinerEtoiles();

	camera.end();
	ofDisableDepthTest();
}
```

`update()` ne fait que compter : `frame` augmente de 1 à chaque image. Toute l'animation du tunnel sortira de ce compteur.

Dans `draw()`, entre `camera.begin()` et `camera.end()`, on dessine **dans le monde 3D**, vu par la caméra : les coordonnées sont des unités du monde, plus des pixels. `ofEnableDepthTest()` active le test de profondeur de l'étape 1A : ce qui est devant cache ce qui est derrière. On le coupe après `camera.end()`, parce que c'est là, revenu en 2D, qu'on écrira le texte à partir du cours V4.

Dans `dessinerEtoiles()`, le mesh est **vidé puis rempli** à chaque frame :

```cpp
	meshEtoiles.clear();
	meshEtoiles.setMode(OF_PRIMITIVE_POINTS);

	for (const glm::vec3& e : etoiles) {
		// ...
		meshEtoiles.addVertex(glm::vec3(e.x, e.y, z));
	}
```

Les positions changent à chaque image, il faut donc renvoyer les nouvelles. `OF_PRIMITIVE_POINTS` : chaque sommet est dessiné comme un point. C'est le troisième mode que tu croises, après les lignes de 1B (sommets lus 2 par 2) et les triangles de 1C (3 par 3).

La boucle est une forme de `for` nouvelle : `for (const glm::vec3& e : etoiles)` se lit « pour chaque étoile `e` de la liste `etoiles` ». Pas de compteur, pas d'indice. Le `&` veut dire qu'on travaille sur l'étoile **de la liste**, sans la recopier ; le `const`, qu'on s'interdit de la modifier. Le cours V3 reviendra sur ce `&`.

Enfin, `ofSetColor(255)` pour du blanc, `glPointSize(2.0f)` pour des points de 2 pixels, et `draw()` envoie le tout.

> **Essaie** : des points de 5 pixels. Puis des étoiles jaune pâle.

## 5. Étape 5 — le tunnel

Les étoiles ne bougent jamais dans le `vector`. On calcule leur z **décalé** au moment de les dessiner :

```cpp
	float defilement = frame * 0.2f;
```

```cpp
		float z = fmod(e.z + defilement, 100.0f);
		if (z < 0) {
			z += 100.0f;
		}
		z -= 100.0f;
```

`defilement` grandit de 0.2 à chaque frame ; ajouté au z de départ, il fait avancer l'étoile vers les z positifs, c'est-à-dire vers nous. Sans rien d'autre, toutes les étoiles finiraient derrière la caméra, et l'écran serait vide au bout de quelques secondes.

`fmod(a, 100.0f)` donne le **reste** de la division de `a` par 100 : c'est le `%` du cours 13, pour les `float`. Il ramène z entre 0 et 100, puis `- 100` le ramène entre −100 et 0, le volume de départ. Une étoile qui dépasse 0 disparaît donc près de nous et réapparaît à −100, au fond : elle est **recyclée**.

Le piège : en C++, `fmod` garde le signe. `fmod(-30, 100)` vaut −30, pas 70. Or au début, `e.z + defilement` est négatif. Le `if` corrige à la main : un reste négatif, on lui ajoute 100.

Le défilement compte en **frames** : 0.2 unité par frame, soit 12 unités par seconde à 60 images par seconde, mais deux fois moins sur une machine qui n'en affiche que 30. Le cours 06 de Code et pixels réglait ça avec le delta time ; ce module le laisse de côté et compte en frames partout.

> **Essaie** : change `0.2f` pour accélérer ou ralentir le tunnel — 1.0 donne l'effet « vitesse lumière ». Puis mets le `if` en commentaire et regarde ce qui change au démarrage.

## Exercices

1. **Lire avant de lancer** — une étoile a été créée avec `e.z = -30`. Quel z est dessiné à la frame 0 ? À la frame 100 ? À la frame 200 ? À quelle frame repart-elle au fond pour la première fois ?

2. **Marche arrière** — fais reculer les étoiles : elles s'éloignent, et réapparaissent tout près de nous. Une seule ligne suffit. La correction du `fmod` sert-elle encore ?

3. **Le mur du fond** — répartis les étoiles entre z = −300 et 0, au lieu de −100 et 0 (un nombre à changer dans `setup()`, trois dans `dessinerEtoiles()`). Lance : où sont passées les étoiles les plus lointaines ? Quel réglage de la caméra les fait revenir, et pourquoi (étape 0D) ?

4. **Deux couches** *(plus costaud)* — ajoute un second champ de 300 étoiles, grises et plus petites, qui défilent deux fois moins vite. On croit voir deux profondeurs : c'est la **parallaxe**. Il te faudra un deuxième `vector`, un deuxième mesh, et leurs déclarations dans `ofApp.h`.

## Ce qu'il faut retenir

- `ofCamera` : `setFov`, `setNearClip`, `setFarClip` règlent la projection (0D) ; `setPosition` et `lookAt`, la vue (0C).
- Entre `camera.begin()` et `camera.end()`, on dessine dans le monde 3D ; après, on revient aux pixels.
- Un `ofMesh` en `OF_PRIMITIVE_POINTS` : un sommet = un point, de `glPointSize` pixels.
- Un mesh dont les positions changent se vide (`clear`) et se remplit à chaque frame.
- Les données ne bougent pas, la position se calcule au moment de dessiner. `fmod` recycle les étoiles, mais garde le signe.
- `for (const T& x : liste)` : pour chaque élément de la liste, lu sans copie.
- Ce module compte en frames, pas en secondes.
