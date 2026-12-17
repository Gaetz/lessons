---
layout: section
breadcrumb: 3 — Le vaisseau
---

# Le vaisseau

Un petit jeu 3D, en six étapes

<!--
On réinvestit tout : caméra, meshes, transformations, et les listes du
module Code et pixels. Chaque étape ajoute une seule idée et produit un jeu
qui tourne.
-->

---
layout: split
breadcrumb: 3 — Le vaisseau / Étape 1
---

# Étape 1 — L'espace vide

Trois cents points dans un grand volume, qui avancent
vers nous et se recyclent au fond : un tunnel d'étoiles.

<div class="mt-6 text-base">

Trois outils du bloc 2, réemployés :

<v-clicks>

- une **caméra** `ofCamera`
- des positions 3D dans un `std::vector<glm::vec3>`
- un `ofMesh` de **points**

</v-clicks>

</div>

::right::

<div>
<ZoomImage src="/ressources/img/v1-espace.png" alt="Champ d'étoiles blanches sur fond bleu nuit, plus dense vers le centre" class="w-full object-contain" />
</div>

<!--
L'étape 1 est donnée en entier : c'est le squelette du jeu. Les étapes
suivantes n'ajoutent que ce qui change.
Les étoiles du centre sont loin, celles des bords sont proches : la
perspective seule donne l'impression de profondeur.
-->

---
layout: split
breadcrumb: 3 — Le vaisseau / Étape 1
---

# Mise en place — `ofApp.h`

<div class="mt-4 text-sm">

<v-clicks>

- `camera` : le point de vue et la perspective
- `etoiles` : les positions de départ, qui **ne changent jamais**
- `meshEtoiles` : ce qu'on envoie au GPU, reconstruit à chaque frame
- `frame` : le compteur de frames, qui fait défiler le tunnel

</v-clicks>

</div>

::right::

```cpp
#pragma once
#include "ofMain.h"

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

<!--
dessinerEtoiles est une fonction à nous, privée : draw() reste court et se
lit comme une liste de ce qu'on dessine.
-->

---
layout: split
breadcrumb: 3 — Le vaisseau / Étape 1
---

# `setup()` — la caméra et les étoiles

<div class="mt-4 text-sm">

- Fond bleu nuit `(5, 3, 20)`, 60 images par seconde
- La **projection** : champ de vision de 60°, on voit de 0.1 à 200 unités — la perspective du bloc 2
- La **vue** : la caméra en `(0, 2, 12)`, un peu au-dessus et en arrière, regarde le fond `(0, 0, -20)`
- 300 étoiles tirées au hasard dans un pavé : x et y entre −20 et 20, z entre −100 et 0

</div>

::right::

```cpp {2-3|5-10|12-18|all}
void ofApp::setup() {
	ofSetFrameRate(60);
	ofBackground(5, 3, 20);

	camera.setFov(60);
	camera.setNearClip(0.1f);
	camera.setFarClip(200.0f);

	camera.setPosition(0, 2, 12);
	camera.lookAt(glm::vec3(0, 0, -20));

	for (int i = 0; i < 300; i++) {
		etoiles.push_back(glm::vec3(
			ofRandom(-20, 20),
			ofRandom(-20, 20),
			ofRandom(-100, 0)
		));
	}
}
```

<!--
setFov / setNearClip / setFarClip : les trois paramètres de la matrice de
projection de l'étape 0D. setPosition + lookAt : la matrice de vue de 0C.
On ne calcule plus rien à la main : ofCamera le fait.
-->

---
layout: split
breadcrumb: 3 — Le vaisseau / Étape 1
---

# `update()` et `draw()`

<div class="mt-4 text-sm">

<v-clicks>

- `update()` ne fait que compter : `frame` augmente de 1 à chaque image
- Entre `camera.begin()` et `camera.end()`, on dessine **dans le monde 3D**, vu par la caméra
- `ofEnableDepthTest()` : le test de profondeur — ce qui est devant cache ce qui est derrière

</v-clicks>

</div>

::right::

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

<!--
On coupe le test de profondeur après camera.end() : c'est là qu'on
dessinera le texte en 2D, à partir de l'étape 4.
-->

---
layout: split
breadcrumb: 3 — Le vaisseau / Étape 1
---

# `dessinerEtoiles()` — le tunnel

<div class="mt-4 text-sm">

- Les étoiles ne bougent pas dans le `vector` : on calcule leur z **décalé** au moment de dessiner
- Le reste de la division par 100 ramène z dans `[0, 100[`, puis `- 100` dans `[-100, 0[` : une étoile qui dépasse 0 repart au fond
- Piège : en C++, `fmod` garde le signe (`fmod(-30, 100)` vaut −30) : on corrige à la main
- `glPointSize(2.0f)` : chaque point fait 2 pixels

</div>

::right::

```cpp {2-5|7-15|17-19|all}
void ofApp::dessinerEtoiles() {
	float defilement = frame * 0.2f;

	meshEtoiles.clear();
	meshEtoiles.setMode(OF_PRIMITIVE_POINTS);

	for (const glm::vec3& e : etoiles) {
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

<p class="ndp-credit">📄 <a href="/ressources/vaisseau_1_espace/ofApp.h" download>ofApp.h</a> · <a href="/ressources/vaisseau_1_espace/ofApp.cpp" download>ofApp.cpp</a></p>

<!--
Caméra un peu au-dessus et en arrière, qui regarde le fond (0, 0, -20).
Les étoiles ne bougent pas dans le vector : on calcule leur z décalé au
moment de dessiner.
Le mesh est vidé (clear) puis rempli à chaque frame : les positions
changent, il faut renvoyer les nouvelles.
Essai : changer 0.2f pour accélérer ou ralentir le tunnel.
-->

---
layout: split
breadcrumb: 3 — Le vaisseau / Étape 2
---

# Étape 2 — Le vaisseau

Un modèle en triangles, qui suit la souris
en douceur.

<div class="mt-6 text-base">

<v-clicks>

- un mesh **sans indices** : les sommets lus 3 par 3
- `glm::mix` : l'**interpolation**
- `ofPushMatrix` / `ofPopMatrix` : isoler une transformation

</v-clicks>

</div>

::right::

<div>
<ZoomImage src="/ressources/img/v2-vaisseau.png" alt="Vaisseau bleu clair en triangles, incliné, en bas à droite du champ d'étoiles" class="w-full object-contain" />
</div>

<!--
Sur l'image, la souris est restée en bas à droite : le vaisseau y est
arrivé et penche vers la droite.
-->

---
layout: split
breadcrumb: 3 — Le vaisseau / Étape 2
---

# Mise en place

<div class="mt-4 text-sm">

<v-clicks>

- `vaisseauPos` : où est le vaisseau — à l'origine au départ
- Deux meshes, deux couleurs : le corps et les ailes
- `ZONE_DEPLACEMENT` : jusqu'où le vaisseau peut aller, de −8 à 8 en x comme en y

</v-clicks>

</div>

::right::

```cpp
// ofApp.h
private:
	void dessinerEtoiles();
	void dessinerVaisseau();

	// ... (inchangé depuis l'étape 1)

	glm::vec3 vaisseauPos{0, 0, 0};
	ofMesh meshCorps;
	ofMesh meshAiles;
};
```

```cpp
// ofApp.cpp, sous #include "ofApp.h"
constexpr float ZONE_DEPLACEMENT = 8.0f;
```

<!--
constexpr : une constante connue à la compilation, écrite en majuscules.
Les réglages du jeu vont tous là, en haut du fichier.
-->

---
layout: default
breadcrumb: 3 — Le vaisseau / Étape 2
---

# Le modèle : des triangles en liste

```cpp {1-10|12-17|all}
static const std::vector<glm::vec3> VAISSEAU_CORPS = {
	// Dessous
	{ 0.0f,  0.0f, -1.5f}, {-0.5f, -0.2f,  0.5f}, { 0.5f, -0.2f,  0.5f},
	// Flanc gauche
	{ 0.0f,  0.0f, -1.5f}, {-0.5f, -0.2f,  0.5f}, { 0.0f,  0.3f,  0.5f},
	// Flanc droit
	{ 0.0f,  0.0f, -1.5f}, { 0.5f, -0.2f,  0.5f}, { 0.0f,  0.3f,  0.5f},
	// Base arrière
	{-0.5f, -0.2f,  0.5f}, { 0.5f, -0.2f,  0.5f}, { 0.0f,  0.3f,  0.5f},
};

static const std::vector<glm::vec3> VAISSEAU_AILES = {
	// Aile gauche
	{-0.5f, -0.2f,  0.5f}, {-1.5f, -0.3f,  0.7f}, {-0.3f, -0.2f, -0.3f},
	// Aile droite
	{ 0.5f, -0.2f,  0.5f}, { 1.5f, -0.3f,  0.7f}, { 0.3f, -0.2f, -0.3f},
};
```

<div class="mt-2 text-sm">

- Une ligne = un triangle = trois sommets. La pointe est vers −Z (le fond), Y vers le haut
- Le corps est une pyramide à quatre faces ; chaque aile, un triangle plat
- Les sommets partagés sont **recopiés** : pas d'indices, comme les deux triangles de l'étape 1C

</div>

<!--
Faire dessiner le vaisseau au tableau, vu de dessus, à partir des x et z :
la pointe en z = -1.5, l'arrière en z = 0.5, les ailes jusqu'à x = ±1.5.
-->

---
layout: default
breadcrumb: 3 — Le vaisseau / Étape 2
---

# `creerMeshTriangles()` — une liste devient un mesh

```cpp
static ofMesh creerMeshTriangles(const std::vector<glm::vec3>& sommets) {
	ofMesh mesh;
	mesh.setMode(OF_PRIMITIVE_TRIANGLES);
	for (const glm::vec3& s : sommets) {
		mesh.addVertex(s);
	}
	return mesh;
}
```

<div class="mt-3 text-sm">

<v-clicks>

- Une liste de sommets en entrée, un mesh en sortie : on l'écrit une fois, on s'en sert pour le corps et pour les ailes
- `OF_PRIMITIVE_TRIANGLES` : le GPU lit les sommets **3 par 3**, un triangle à chaque fois
- À placer sous les deux listes, avant `setup()`

</v-clicks>

</div>

<!--
creerMeshTriangles est static et hors de la classe : une simple fonction
du fichier, qui n'a besoin d'aucune variable d'ofApp.
Le paramètre est passé par référence constante (const &) : on lit la
liste sans la recopier.
-->

---
layout: split
breadcrumb: 3 — Le vaisseau / Étape 2
---

# `setup()` — fabriquer les meshes

<div class="mt-4 text-sm">

<v-clicks>

- `creerMeshTriangles` appelée deux fois : deux meshes
- `ofHideCursor()` : le vaisseau remplace le curseur
- La caméra n'est **plus placée ici** : elle suit le vaisseau, dans `draw()`
- La boucle des étoiles tient sur moins de lignes : même code

</v-clicks>

</div>

::right::

```cpp
void ofApp::setup() {
	ofSetFrameRate(60);
	ofBackground(5, 3, 20);
	ofHideCursor();

	camera.setFov(60);
	camera.setNearClip(0.1f);
	camera.setFarClip(200.0f);

	for (int i = 0; i < 300; i++) {
		etoiles.push_back(glm::vec3(
			ofRandom(-20, 20), ofRandom(-20, 20), ofRandom(-100, 0)));
	}

	meshCorps = creerMeshTriangles(VAISSEAU_CORPS);
	meshAiles = creerMeshTriangles(VAISSEAU_AILES);
}
```

<!--
camera.setPosition et camera.lookAt disparaissent de setup() : la caméra
bouge maintenant à chaque frame.
-->

---
layout: default
breadcrumb: 3 — Le vaisseau / Étape 2
---

# `update()` — suivre la souris en douceur

```cpp
void ofApp::update() {
	frame++;

	float cibleX = ofMap(ofGetMouseX(), 0, ofGetWidth(), -ZONE_DEPLACEMENT, ZONE_DEPLACEMENT);
	float cibleY = ofMap(ofGetMouseY(), 0, ofGetHeight(), ZONE_DEPLACEMENT, -ZONE_DEPLACEMENT);
	glm::vec3 cible(cibleX, cibleY, 0);

	vaisseauPos = glm::mix(vaisseauPos, cible, 0.08f);
}
```

<div class="mt-3 text-sm">

<v-clicks>

- `ofMap` : pixels de l'écran → coordonnées 3D. Y écran va vers le **bas**, Y 3D vers le **haut** : les bornes de Y sont inversées
- `glm::vec3` s'additionne, se soustrait, se multiplie ; `glm::length`, `glm::distance` donnent longueurs et distances
- `glm::mix(a, b, t)` : l'**interpolation**. 8 % du chemin à chaque frame, le mouvement ralentit en arrivant

</v-clicks>

</div>

<!--
ofMap est celui de Code et pixels. glm::mix(a, b, 0.08) vaut
a + (b - a) * 0.08 : on fait 8 % de la distance qui reste, donc des pas de
plus en plus petits.
Essai : 0.08f → 0.5f (nerveux), puis 0.01f (paresseux).
-->

---
layout: default
breadcrumb: 3 — Le vaisseau / Étape 2
---

# `draw()` — la caméra suit le vaisseau

```cpp
void ofApp::draw() {
	ofEnableDepthTest();

	camera.setPosition(vaisseauPos.x * 0.3f, vaisseauPos.y * 0.3f + 2.0f, 12.0f);
	camera.lookAt(glm::vec3(0, 0, -20));

	camera.begin();
	dessinerEtoiles();
	dessinerVaisseau();
	camera.end();

	ofDisableDepthTest();
}
```

<div class="mt-3 text-sm">

<v-clicks>

- La caméra se déplace de 30 % de la position du vaisseau : un léger effet de suivi
- Dans `dessinerEtoiles()`, `z -= 100.0f;` disparaît : le décalage passe dans `addVertex`

</v-clicks>

</div>

<div v-click="2">

```cpp
		meshEtoiles.addVertex(glm::vec3(e.x, e.y, z - 100.0f));
```

</div>

<!--
La caméra suit légèrement le vaisseau (30 % de sa position). Elle regarde
toujours le même point du fond : quand le vaisseau va à droite, on voit
le décor pivoter un peu.
-->

---
layout: split
breadcrumb: 3 — Le vaisseau / Étape 2
---

# `dessinerVaisseau()`

<div class="mt-4 text-sm">

<v-clicks>

- `ofPushMatrix` sauvegarde la transformation, `ofPopMatrix` la restaure : le reste de la scène n'est pas touché
- `ofTranslate` **puis** `ofRotateDeg` : le vaisseau penche sur lui-même, là où il est
- Sans lumière, les faces sont d'une couleur unie : les **arêtes** (`drawWireframe`) donnent la forme

</v-clicks>

</div>

::right::

```cpp
void ofApp::dessinerVaisseau() {
	ofPushMatrix();
	ofTranslate(vaisseauPos);
	ofRotateDeg(-vaisseauPos.x * 3.0f, 0, 0, 1);

	ofSetLineWidth(1.5f);

	ofSetColor(179, 204, 255);
	meshCorps.drawFaces();
	ofSetColor(102, 153, 255);
	meshCorps.drawWireframe();

	ofSetColor(102, 153, 255);
	meshAiles.drawFaces();

	ofPopMatrix();
}
```

<p class="ndp-credit">📄 <a href="/ressources/vaisseau_2_vaisseau/ofApp.h" download>ofApp.h</a> · <a href="/ressources/vaisseau_2_vaisseau/ofApp.cpp" download>ofApp.cpp</a></p>

<!--
Le vaisseau a sa pointe vers −Z (le fond). ofTranslate puis ofRotateDeg :
le vaisseau tourne sur lui-même, à l'endroit où il est — c'est l'ordre des
transformations de l'étape 0B.
La caméra suit légèrement le vaisseau (30 % de sa position).
L'inclinaison : 3 degrés par unité de x, autour de l'axe Z, dans le sens
opposé au déplacement.
Essai : inverser ofTranslate et ofRotateDeg, et regarder le vaisseau
tourner autour de l'origine.
-->

---
layout: split
breadcrumb: 3 — Le vaisseau / Étape 3
---

# Étape 3 — Les tirs

Le schéma de base de tout jeu, à chaque frame :
**mettre à jour**, puis **nettoyer**.

<div class="mt-6 text-base">

<v-clicks>

- un `std::vector` dont la **taille change**
- un clic **ajoute**, le temps **déplace**, la distance **supprime**

</v-clicks>

</div>

::right::

<div>
<ZoomImage src="/ressources/img/v3-tirs.png" alt="Le vaisseau à gauche, une traînée de tirs verts qui file vers le fond" class="w-full object-contain" />
</div>

<!--
Sur l'image, le joueur clique en balayant l'écran : chaque tir garde la
position x, y du vaisseau au moment du clic, d'où la traînée courbe.
-->

---
layout: split
breadcrumb: 3 — Le vaisseau / Étape 3
---

# Mise en place

<div class="mt-4 text-sm">

<v-clicks>

- `tirs` : une position par tir en vol — vide au départ
- `mousePressed` : openFrameworks l'appelle à chaque clic
- `VITESSE_TIR` : en unités **par frame**

</v-clicks>

</div>

::right::

```cpp
// ofApp.h
class ofApp : public ofBaseApp {
public:
	void setup() override;
	void update() override;
	void draw() override;
	void mousePressed(int x, int y, int button) override;

private:
	void dessinerEtoiles();
	void dessinerVaisseau();
	void dessinerTirs();

	// ... (inchangé depuis l'étape 2)

	std::vector<glm::vec3> tirs;
};
```

```cpp
// ofApp.cpp, sous ZONE_DEPLACEMENT
constexpr float VITESSE_TIR = 0.8f;
```

<!--
Le code compte en frames : à 30 images par seconde, les tirs iraient deux
fois moins vite. C'est la question du delta time de Code et pixels (cours
06), laissée de côté ici.
-->

---
layout: default
breadcrumb: 3 — Le vaisseau / Étape 3
---

# `update()` — déplacer, puis nettoyer

```cpp
void ofApp::update() {
	frame++;

	// ... (cibleX, cibleY : inchangés depuis l'étape 2)
	vaisseauPos = glm::mix(vaisseauPos, glm::vec3(cibleX, cibleY, 0), 0.08f);

	for (glm::vec3& t : tirs) {
		t.z -= VITESSE_TIR;
	}

	ofRemove(tirs, [](const glm::vec3& t) {
		return t.z < -80.0f;
	});
}
```

<div class="mt-3 text-sm">

<v-clicks>

- La variable `cible` disparaît : le `glm::vec3` est construit directement dans l'appel
- Le `&` de la boucle : on modifie le tir **dans la liste**, pas une copie
- `ofRemove(liste, condition)` supprime tous les éléments qui vérifient la condition

</v-clicks>

</div>

<!--
ofRemove est un raccourci pour l'idiome C++ erase + remove_if. La condition
est une lambda : ne pas s'attarder sur la syntaxe, la lire comme « supprime
les tirs dont z est inférieur à −80 ».
Essai : retirer le & et constater que les tirs ne bougent plus.
-->

---
layout: split
breadcrumb: 3 — Le vaisseau / Étape 3
---

# Tirer, et dessiner les tirs

<div class="mt-4 text-sm">

<v-clicks>

- Un clic ajoute un tir au `vector`, une unité devant le vaisseau
- Un tir est un **segment** vert de 0.8, épais de 3 pixels, tourné vers l'arrière
- `draw()` : un appel de plus, entre `begin` et `end`

</v-clicks>

</div>

::right::

```cpp
void ofApp::mousePressed(int x, int y, int button) {
	tirs.push_back(vaisseauPos + glm::vec3(0, 0, -1.0f));
}
```

```cpp
void ofApp::dessinerTirs() {
	ofSetColor(0, 255, 77);
	ofSetLineWidth(3);
	for (const glm::vec3& t : tirs) {
		ofDrawLine(t, t + glm::vec3(0, 0, 0.8f));
	}
}
```

```cpp
// draw()
	camera.begin();
	dessinerEtoiles();
	dessinerVaisseau();
	dessinerTirs();
	camera.end();
```

<p class="ndp-credit">📄 <a href="/ressources/vaisseau_3_tirs/ofApp.h" download>ofApp.h</a> · <a href="/ressources/vaisseau_3_tirs/ofApp.cpp" download>ofApp.cpp</a></p>

<!--
Les paramètres x, y, button de mousePressed ne servent pas : le tir part
du vaisseau, pas de la souris.
Dans dessinerVaisseau(), le second ofSetColor(102, 153, 255) (avant les
ailes) a disparu : la couleur était déjà la bonne. Rien ne change à l'écran.
-->

---
layout: split
breadcrumb: 3 — Le vaisseau / Étape 4
---

# Étape 4 — Ennemis et collisions

Deux objets se touchent si la distance entre leurs
centres est sous un seuil : **sphère contre sphère**.

<div class="mt-6 text-base">

<v-clicks>

- des ennemis qui **apparaissent** et **avancent**
- un **test de collision** tir contre ennemi
- un **score**, écrit en 2D par-dessus la 3D

</v-clicks>

</div>

::right::

<div>
<ZoomImage src="/ressources/img/v4-ennemis.png" alt="Octaèdres rouges qui arrivent du fond, le vaisseau à droite, SCORE: 1300 en haut à gauche" class="w-full object-contain" />
</div>

<!--
Sur l'image, le joueur vise l'ennemi le plus proche et tire régulièrement.
-->

---
layout: split
breadcrumb: 3 — Le vaisseau / Étape 4
---

# Mise en place

<div class="mt-4 text-sm">

<v-clicks>

- `ennemis` : comme `tirs`, une liste de positions
- **Un seul** `meshEnnemi`, dessiné autant de fois qu'il y a d'ennemis
- Les réglages : vitesse, seuil de collision, une apparition toutes les 25 frames

</v-clicks>

</div>

::right::

```cpp
// ofApp.h
private:
	void verifierCollisions();

	void dessinerEtoiles();
	void dessinerVaisseau();
	void dessinerTirs();
	void dessinerEnnemis();

	// ... (inchangé depuis l'étape 3)

	std::vector<glm::vec3> ennemis;
	ofMesh meshEnnemi;
	int score = 0;
};
```

```cpp
// ofApp.cpp, sous VITESSE_TIR
constexpr float VITESSE_ENNEMI = 0.15f;
constexpr float DISTANCE_COLLISION = 1.2f;
constexpr int CADENCE_SPAWN = 25;  // frames entre deux ennemis
```

<!--
« Spawn » : le mot du jeu vidéo pour l'apparition d'un objet.
-->

---
layout: split
breadcrumb: 3 — Le vaisseau / Étape 4
---

# L'ennemi : un octaèdre

<div class="mt-4 text-sm">

<v-clicks>

- **6 sommets** nommés : haut, bas, avant, arrière, gauche, droite
- **8 faces**, deux pyramides collées par la base : un diamant
- `t` règle la taille : 0.5, soit un ennemi d'une unité de large

</v-clicks>

</div>

::right::

```cpp
static std::vector<glm::vec3> sommetsOctaedre(float t) {
	glm::vec3 haut(0, t, 0), bas(0, -t, 0);
	glm::vec3 avant(0, 0, t), arriere(0, 0, -t);
	glm::vec3 gauche(-t, 0, 0), droite(t, 0, 0);
	return {
		// pyramide du haut
		haut, avant, droite,    haut, droite, arriere,
		haut, arriere, gauche,  haut, gauche, avant,
		// pyramide du bas
		bas, droite, avant,     bas, arriere, droite,
		bas, gauche, arriere,   bas, avant, gauche,
	};
}
```

```cpp
// setup(), après meshAiles
	meshEnnemi = creerMeshTriangles(sommetsOctaedre(0.5f));
```

<!--
Même fabrique de mesh qu'à l'étape 2 : seule la liste de sommets change.
Ici la liste est calculée par une fonction au lieu d'être écrite à la main.
-->

---
layout: default
breadcrumb: 3 — Le vaisseau / Étape 4
---

# `update()` — apparaître, avancer

```cpp {5-11|13-16|18|all}
void ofApp::update() {
	// ... (frame, vaisseau, boucle des tirs : inchangés depuis l'étape 3)
	ofRemove(tirs, [](const glm::vec3& t) { return t.z < -80.0f; });

	if (frame % CADENCE_SPAWN == 0) {
		ennemis.push_back(glm::vec3(
			ofRandom(-6, 6),
			ofRandom(-4, 4),
			ofRandom(-60, -40)
		));
	}

	for (glm::vec3& e : ennemis) {
		e.z += VITESSE_ENNEMI;
	}
	ofRemove(ennemis, [](const glm::vec3& e) { return e.z > 10.0f; });

	verifierCollisions();
}
```

<div class="mt-2 text-sm">

- `frame % CADENCE_SPAWN == 0` : vrai une frame sur 25 — un ennemi apparaît, loin dans le fond
- Le même schéma que les tirs, dans l'autre sens : les ennemis avancent vers +Z, supprimés une fois passés
- Tout a bougé : on cherche les collisions

</div>

<!--
Le ofRemove des tirs est le même qu'à l'étape 3, écrit sur une ligne.
% : le reste de la division entière (Code et pixels).
-->

---
layout: split
breadcrumb: 3 — Le vaisseau / Étape 4
---

# `dessinerEnnemis()`

<div class="mt-4 text-sm">

<v-clicks>

- Pour chaque ennemi : on **place** le même mesh à sa position, entre push et pop
- Deux rotations qui dépendent de `frame` : l'ennemi tourne sur lui-même
- Faces rouges, arêtes rose clair

</v-clicks>

</div>

::right::

```cpp
void ofApp::dessinerEnnemis() {
	for (const glm::vec3& e : ennemis) {
		ofPushMatrix();
		ofTranslate(e);
		ofRotateDeg(frame * 2.0f, 0, 1, 0);
		ofRotateDeg(frame * 1.4f, 1, 0, 0);

		ofSetLineWidth(1.5f);
		ofSetColor(255, 51, 51);
		meshEnnemi.drawFaces();
		ofSetColor(255, 153, 153);
		meshEnnemi.drawWireframe();

		ofPopMatrix();
	}
}
```

<!--
Un mesh, N dessins : la géométrie est envoyée une fois, seule la matrice
change. C'est ce que font les moteurs avec les objets répétés.
-->

---
layout: split
breadcrumb: 3 — Le vaisseau / Étape 4
---

# Le score, en 2D

<div class="mt-4 text-sm">

<v-clicks>

- Après `camera.end()` et sans test de profondeur, on dessine **en pixels**, par-dessus la scène
- `ofDrawBitmapString(texte, x, y)` : du texte à l'écran
- `ofToString(score)` : le nombre devient du texte, qu'on colle à `"SCORE: "`

</v-clicks>

</div>

::right::

```cpp
void ofApp::draw() {
	// ... (inchangé depuis l'étape 3)
	dessinerTirs();
	dessinerEnnemis();
	camera.end();

	ofDisableDepthTest();

	ofSetColor(255);
	ofDrawBitmapString("SCORE: " + ofToString(score), 20, 30);
}
```

<!--
openFrameworks sait afficher du texte, OpenGL seul non. Après camera.end(),
on revient au repère 2D de Code et pixels : (0, 0) en haut à gauche.
-->

---
layout: default
breadcrumb: 3 — Le vaisseau / Étape 4
---

# `verifierCollisions()` (1/2) — marquer

```cpp {2-3|5-6|7-9|10-15|all}
void ofApp::verifierCollisions() {
	std::vector<bool> tirConsomme(tirs.size(), false);
	std::vector<bool> ennemiTouche(ennemis.size(), false);

	for (size_t i = 0; i < tirs.size(); i++) {
		for (size_t j = 0; j < ennemis.size(); j++) {
			if (ennemiTouche[j]) {
				continue;
			}
			if (glm::distance(tirs[i], ennemis[j]) < DISTANCE_COLLISION) {
				tirConsomme[i] = true;
				ennemiTouche[j] = true;
				score += 100;
				break;
			}
		}
	}
```

<div class="mt-2 text-sm">

- On ne supprime rien **pendant** les boucles : on **marque**, dans deux listes de `bool` de même taille
- On teste chaque tir contre chaque ennemi : une boucle dans une boucle
- `continue` saute un ennemi déjà détruit par un autre tir ; `break` : un tir ne touche qu'un ennemi

</div>

<!--
Pourquoi marquer : supprimer un élément pendant qu'on parcourt le vector
décale les indices, et on saute l'élément suivant.
-->

---
layout: split
breadcrumb: 3 — Le vaisseau / Étape 4
---

# `verifierCollisions()` (2/2) — reconstruire

<div class="mt-4 text-sm">

<v-clicks>

- On recopie les **survivants** dans une nouvelle liste
- `!tirConsomme[i]` : « le tir n'a **pas** été consommé »
- La nouvelle liste remplace l'ancienne d'un coup

</v-clicks>

</div>

::right::

```cpp
	std::vector<glm::vec3> tirsRestants;
	for (size_t i = 0; i < tirs.size(); i++) {
		if (!tirConsomme[i]) {
			tirsRestants.push_back(tirs[i]);
		}
	}
	tirs = tirsRestants;

	std::vector<glm::vec3> ennemisRestants;
	for (size_t j = 0; j < ennemis.size(); j++) {
		if (!ennemiTouche[j]) {
			ennemisRestants.push_back(ennemis[j]);
		}
	}
	ennemis = ennemisRestants;
}
```

<!--
Les deux moitiés se ressemblent : c'est le même travail pour deux listes.
-->

---
layout: default
breadcrumb: 3 — Le vaisseau / Étape 4
clicks: 2
---

# Touché ou raté : une distance

<div class="mt-6 mx-auto" style="max-width: 42rem">
<SchemaCollision :steps="$clicks" />
</div>

<div v-click="2" class="mt-2 text-sm text-center">

`glm::distance(tirs[i], ennemis[j]) < DISTANCE_COLLISION`

</div>

<p class="ndp-credit">📄 <a href="/ressources/vaisseau_4_ennemis/ofApp.h" download>ofApp.h</a> · <a href="/ressources/vaisseau_4_ennemis/ofApp.cpp" download>ofApp.cpp</a></p>

<!--
On ne regarde pas la forme de l'ennemi : seulement la distance entre les
centres, comparée à un seuil. Tout ce qui est dans le cercle pointillé
(une sphère, en 3D) est touché. Grossier, mais rapide, et invisible à
l'œil quand ça va vite.
glm::distance, c'est Pythagore en 3D : la fonction distance du cours 12 de
Code et pixels, avec un dz en plus.
-->

---
layout: split
breadcrumb: 3 — Le vaisseau / Étape 5
---

# Étape 5 — Le jeu complet

Des vies, un game over, un score à l'écran,
et on recommence.

<div class="mt-6 text-base">

<v-clicks>

- l'**état** du jeu dans une `struct Jeu`
- une **collision** ennemi contre vaisseau
- un **HUD** : score et vies, puis l'écran de fin

</v-clicks>

</div>

::right::

<div>
<ZoomImage src="/ressources/img/v5-jeu.png" alt="Écran de game over : voile sombre sur la scène, grand X rouge, GAME OVER - Score: 2000 et R pour recommencer" class="w-full object-contain" />
</div>

<!--
Sur l'image, le joueur a perdu ses trois vies : la scène est figée sous
le voile, les vies ont disparu en haut à droite.
-->

---
layout: split
breadcrumb: 3 — Le vaisseau / Étape 5
---

# Mise en place (1/2) — la `struct Jeu`

<div class="mt-4 text-sm">

<v-clicks>

- L'**état** : tout ce qui change pendant une partie, et qu'il faut remettre à zéro pour recommencer
- Nouveaux : `vies` et `gameOver`
- `Jeu() { ... }` : le **constructeur**, exécuté chaque fois qu'on crée un `Jeu` — il remplit les étoiles

</v-clicks>

</div>

::right::

```cpp
// ofApp.h, avant la classe ofApp
struct Jeu {
	glm::vec3 vaisseauPos{0, 0, 0};
	std::vector<glm::vec3> tirs;
	std::vector<glm::vec3> ennemis;
	std::vector<glm::vec3> etoiles;
	int score = 0;
	int vies = 3;
	bool gameOver = false;
	int frame = 0;

	Jeu() {
		for (int i = 0; i < 300; i++) {
			etoiles.push_back(glm::vec3(
				ofRandom(-20, 20), ofRandom(-20, 20), ofRandom(-100, 0)));
		}
	}
};
```

<!--
Les struct ont été vues au cours 08 de Code et pixels. La seule nouveauté
est le constructeur : une fonction au nom de la struct, sans type de
retour.
-->

---
layout: split
breadcrumb: 3 — Le vaisseau / Étape 5
---

# Mise en place (2/2) — `ofApp`

<div class="mt-4 text-sm">

<v-clicks>

- Les variables d'état quittent `ofApp` : elles sont toutes dans `jeu`
- Restent les **ressources** : caméra et meshes, créés une fois, qui ne changent pas
- Dans `setup()`, la boucle des étoiles **disparaît** : le constructeur de `Jeu` s'en charge

</v-clicks>

</div>

::right::

```cpp
class ofApp : public ofBaseApp {
public:
	// ... (setup à mousePressed : inchangés depuis l'étape 4)
	void keyPressed(int key) override;

private:
	// ... (verifierCollisions à dessinerEnnemis : inchangés)
	void dessinerHud();
	void dessinerGameOver();

	Jeu jeu;

	ofCamera camera;
	ofMesh meshEtoiles;
	ofMesh meshCorps;
	ofMesh meshAiles;
	ofMesh meshEnnemi;
};
```

<!--
etoiles, frame, vaisseauPos, tirs, ennemis et score sont retirés de la
classe. Le compilateur signale ensuite chaque endroit où il faut écrire
jeu. devant : c'est la diapo suivante.
-->

---
layout: split
breadcrumb: 3 — Le vaisseau / Étape 5
---

# Les dessins : `jeu.` devant l'état

<div class="mt-4 text-sm">

<v-clicks>

- L'état est rangé dans `jeu` : on écrit `jeu.frame`, `jeu.tirs`, `jeu.vaisseauPos`…
- Les fonctions de dessin ne changent que par ce préfixe
- Un oubli ? Le compilateur le dit : « `frame` was not declared »

</v-clicks>

</div>

::right::

```cpp
// dessinerEtoiles()
	float defilement = jeu.frame * 0.2f;
	// ...
	for (const glm::vec3& e : jeu.etoiles) {

// dessinerVaisseau()
	ofTranslate(jeu.vaisseauPos);
	ofRotateDeg(-jeu.vaisseauPos.x * 3.0f, 0, 0, 1);

// dessinerTirs()
	for (const glm::vec3& t : jeu.tirs) {

// dessinerEnnemis()
	for (const glm::vec3& e : jeu.ennemis) {
		// ...
		ofRotateDeg(jeu.frame * 2.0f, 0, 1, 0);
		ofRotateDeg(jeu.frame * 1.4f, 1, 0, 0);
```

<!--
Seules les lignes modifiées sont montrées ; le reste de chaque fonction
est celui de l'étape 4.
-->

---
layout: default
breadcrumb: 3 — Le vaisseau / Étape 5
---

# `update()` — tout s'arrête au game over

```cpp {2-4|6-8|10-13|15-24|all}
void ofApp::update() {
	if (jeu.gameOver) {
		return;
	}

	jeu.frame++;
	// ... (cibleX, cibleY : inchangés depuis l'étape 2)
	jeu.vaisseauPos = glm::mix(jeu.vaisseauPos, glm::vec3(cibleX, cibleY, 0), 0.08f);

	for (glm::vec3& t : jeu.tirs) {
		t.z -= VITESSE_TIR;
	}
	ofRemove(jeu.tirs, [](const glm::vec3& t) { return t.z < -80.0f; });

	if (jeu.frame % CADENCE_SPAWN == 0) {
		jeu.ennemis.push_back(glm::vec3(
			ofRandom(-6, 6), ofRandom(-4, 4), ofRandom(-60, -40)));
	}
	for (glm::vec3& e : jeu.ennemis) {
		e.z += VITESSE_ENNEMI;
	}
	ofRemove(jeu.ennemis, [](const glm::vec3& e) { return e.z > 10.0f; });

	verifierCollisions();
}
```

<div class="mt-1 text-sm">

- `return` sort de la fonction tout de suite : en game over, plus rien ne bouge
- Le reste : le même code, avec `jeu.` devant l'état

</div>

<!--
L'apparition des ennemis tient maintenant sur deux lignes : mêmes valeurs
qu'à l'étape 4.
-->

---
layout: default
breadcrumb: 3 — Le vaisseau / Étape 5
---

# `verifierCollisions()` (1/3) — tirs contre ennemis

```cpp {2,3,5,6,10,13|all}
void ofApp::verifierCollisions() {
	std::vector<bool> tirConsomme(jeu.tirs.size(), false);
	std::vector<bool> ennemiTouche(jeu.ennemis.size(), false);

	for (size_t i = 0; i < jeu.tirs.size(); i++) {
		for (size_t j = 0; j < jeu.ennemis.size(); j++) {
			if (ennemiTouche[j]) {
				continue;
			}
			if (glm::distance(jeu.tirs[i], jeu.ennemis[j]) < DISTANCE_COLLISION) {
				tirConsomme[i] = true;
				ennemiTouche[j] = true;
				jeu.score += 100;
				break;
			}
		}
	}
```

<div class="mt-2 text-sm">

- Le marquage de l'étape 4, à l'identique : seules les lignes surlignées changent, par le préfixe `jeu.`

</div>

---
layout: split
breadcrumb: 3 — Le vaisseau / Étape 5
---

# `verifierCollisions()` (2/3) — reconstruire

<div class="mt-4 text-sm">

- La reconstruction de l'étape 4, elle aussi préfixée par `jeu.`
- La fonction **continue** : la collision avec le vaisseau vient après

</div>

::right::

```cpp
	std::vector<glm::vec3> tirsRestants;
	for (size_t i = 0; i < jeu.tirs.size(); i++) {
		if (!tirConsomme[i]) {
			tirsRestants.push_back(jeu.tirs[i]);
		}
	}
	jeu.tirs = tirsRestants;

	std::vector<glm::vec3> ennemisRestants;
	for (size_t j = 0; j < jeu.ennemis.size(); j++) {
		if (!ennemiTouche[j]) {
			ennemisRestants.push_back(jeu.ennemis[j]);
		}
	}
	jeu.ennemis = ennemisRestants;
```

---
layout: default
breadcrumb: 3 — Le vaisseau / Étape 5
---

# `verifierCollisions()` (3/3) — ennemi contre vaisseau

```cpp
	// ... (suite directe de jeu.ennemis = ennemisRestants;)
	std::vector<glm::vec3> ennemisApres;
	for (const glm::vec3& e : jeu.ennemis) {
		if (glm::distance(jeu.vaisseauPos, e) < DISTANCE_COLLISION * 1.5f) {
			jeu.vies--;
			if (jeu.vies <= 0) {
				jeu.gameOver = true;
			}
		} else {
			ennemisApres.push_back(e);
		}
	}
	jeu.ennemis = ennemisApres;
}
```

<div class="mt-3 text-sm">

<v-clicks>

- Le même test de distance, avec un seuil une fois et demie plus grand : le vaisseau est plus gros qu'un tir
- Un ennemi qui percute le vaisseau coûte une vie, et **n'est pas recopié** : il disparaît
- Plus de vies : `gameOver` passe à `true`, et `update()` s'arrêtera à la frame suivante

</v-clicks>

</div>

<!--
Ici on reconstruit la liste en une seule boucle : pas besoin de marquer,
car on ne parcourt qu'une liste.
-->

---
layout: split
breadcrumb: 3 — Le vaisseau / Étape 5
---

# Tirer, recommencer

<div class="mt-4 text-sm">

<v-clicks>

- Pas de tir après le game over
- La touche R, minuscule ou majuscule, et seulement en game over
- `jeu = Jeu();` : un état **tout neuf** — score à 0, trois vies, d'autres étoiles. Caméra et meshes restent

</v-clicks>

</div>

::right::

```cpp
void ofApp::mousePressed(int x, int y, int button) {
	if (!jeu.gameOver) {
		jeu.tirs.push_back(jeu.vaisseauPos + glm::vec3(0, 0, -1.0f));
	}
}
```

```cpp
void ofApp::keyPressed(int key) {
	if ((key == 'r' || key == 'R') && jeu.gameOver) {
		jeu = Jeu();
	}
}
```

<!--
Touche R pour recommencer après un game over.
C'est tout l'intérêt d'avoir séparé l'état des ressources : recommencer
tient en une ligne.
-->

---
layout: split
breadcrumb: 3 — Le vaisseau / Étape 5
---

# `draw()` — la 3D, puis la 2D

<div class="mt-4 text-sm">

<v-clicks>

- `pos` : un nom court pour `jeu.vaisseauPos`
- Le score quitte `draw()` : il passe dans `dessinerHud()`
- Le HUD en 2D par-dessus la 3D : après `camera.end()`, on dessine en pixels

</v-clicks>

</div>

::right::

```cpp
void ofApp::draw() {
	ofEnableDepthTest();

	glm::vec3 pos = jeu.vaisseauPos;
	camera.setPosition(pos.x * 0.3f, pos.y * 0.3f + 2.0f, 12.0f);
	camera.lookAt(glm::vec3(0, 0, -20));

	camera.begin();
	dessinerEtoiles();
	dessinerVaisseau();
	dessinerTirs();
	dessinerEnnemis();
	camera.end();

	ofDisableDepthTest();
	dessinerHud();
	if (jeu.gameOver) {
		dessinerGameOver();
	}
}
```

<!--
Après camera.end(), on revient au repère 2D du module précédent : (0, 0) en
haut à gauche, Y vers le bas.
-->

---
layout: split
breadcrumb: 3 — Le vaisseau / Étape 5
---

# `dessinerHud()` — score et vies

<div class="mt-4 text-sm">

<v-clicks>

- Le score, comme à l'étape 4
- Un petit triangle par vie, de la droite vers la gauche, tous les 25 pixels
- Y vers le bas : la pointe est **en haut**, en `y - 10`

</v-clicks>

</div>

::right::

```cpp
void ofApp::dessinerHud() {
	ofSetColor(255);
	ofDrawBitmapString("SCORE: " + ofToString(jeu.score), 20, 30);

	ofSetColor(179, 204, 255);
	for (int i = 0; i < jeu.vies; i++) {
		float x = ofGetWidth() - 30 - i * 25;
		float y = 30;
		ofDrawTriangle(x, y - 10, x - 7, y + 5, x + 7, y + 5);
	}
}
```

<!--
Les triangles ont la couleur du corps du vaisseau. ofDrawTriangle prend
trois points en pixels : c'est la géométrie 2D de Code et pixels.
-->

---
layout: default
breadcrumb: 3 — Le vaisseau / Étape 5
---

# `dessinerGameOver()` — l'écran de fin

```cpp {2-3|5-6|8-12|14-16|all}
void ofApp::dessinerGameOver() {
	float cx = ofGetWidth() / 2.0f;
	float cy = ofGetHeight() / 2.0f;

	ofSetColor(0, 0, 0, 153);
	ofDrawRectangle(0, 0, ofGetWidth(), ofGetHeight());

	float t = 60;
	ofSetColor(255, 26, 26);
	ofSetLineWidth(8);
	ofDrawLine(cx - t, cy - t, cx + t, cy + t);
	ofDrawLine(cx - t, cy + t, cx + t, cy - t);

	ofDrawBitmapStringHighlight("GAME OVER - Score: " + ofToString(jeu.score),
		cx - 90, cy + 100);
	ofDrawBitmapStringHighlight("R pour recommencer", cx - 72, cy + 130);
}
```

<div class="mt-2 text-sm">

- Le centre de la fenêtre, puis un voile noir sur toute la fenêtre : alpha 153 sur 255, la scène reste visible dessous
- Un grand X rouge et épais, centré ; `ofDrawBitmapStringHighlight` : du texte blanc sur un fond noir

</div>

<p class="ndp-credit">📄 <a href="/ressources/vaisseau_5_jeu_complet/ofApp.h" download>ofApp.h</a> · <a href="/ressources/vaisseau_5_jeu_complet/ofApp.cpp" download>ofApp.cpp</a></p>

<!--
Les struct ont été vues au cours 08 de Code et pixels. Le constructeur de
Jeu remplit aussi les étoiles : il est dans le .h.
Touche R pour recommencer après un game over.
Le X : deux diagonales d'un carré de 120 pixels centré sur l'écran.
-->

---
layout: split
breadcrumb: 3 — Le vaisseau / Étape 6
---

# Étape 6 — Les particules

Une explosion, c'est une vingtaine de petits
objets très simples.

<div class="mt-6 text-base">

<v-clicks>

- une **particule** : position, vitesse, durée de vie, couleur
- le **même schéma** que les tirs et les ennemis
- une **transparence** qui suit la vie restante

</v-clicks>

</div>

::right::

<div>
<ZoomImage src="/ressources/img/v6-particules.png" alt="Le vaisseau vient d'être touché : un nuage de points bleus autour de lui, plus que deux vies en haut à droite" class="w-full object-contain" />
</div>

<!--
Sur l'image, le vaisseau vient d'être percuté : explosion bleue autour de
lui, deux vies restantes. Au loin, les points rouges presque effacés d'un
ennemi détruit un peu plus tôt.
-->

---
layout: split
breadcrumb: 3 — Le vaisseau / Étape 6
---

# Mise en place (1/2) — une particule

<div class="mt-4 text-sm">

<v-clicks>

- Une `struct` de quatre champs : où, dans quelle direction, combien de temps, de quelle couleur
- `vie` compte les frames qui restent
- La liste des particules fait partie de l'**état** : `jeu = Jeu();` la vide

</v-clicks>

</div>

::right::

```cpp
// ofApp.h, avant struct Jeu
struct Particule {
	glm::vec3 pos;
	glm::vec3 vit;
	int vie;
	ofFloatColor couleur;
};
```

```cpp
struct Jeu {
	// ... (vaisseauPos à etoiles : inchangés depuis l'étape 5)
	std::vector<Particule> particules;
	// ... (score à frame, constructeur : inchangés)
};
```

<!--
ofFloatColor : une couleur dont les composantes vont de 0 à 1, alpha
compris — pratique pour calculer une transparence.
-->

---
layout: default
breadcrumb: 3 — Le vaisseau / Étape 6
---

# Mise en place (2/2) — fonctions et réglages

```cpp
// ofApp.h
private:
	void verifierCollisions();
	void creerExplosion(const glm::vec3& position, const ofFloatColor& couleur);
	void mettreAJourParticules();
	// ... (dessinerEtoiles à dessinerEnnemis : inchangés)
	void dessinerParticules();
	// ... (dessinerHud à meshEnnemi : inchangés)
	ofMesh meshParticules;
};
```

```cpp
// ofApp.cpp, sous CADENCE_SPAWN
constexpr int PARTICULES_PAR_EXPLOSION = 20;
constexpr int DUREE_VIE_PARTICULE = 40;  // frames
constexpr float VITESSE_PARTICULE = 0.15f;

static const ofFloatColor COULEUR_ENNEMI(1.0f, 0.2f, 0.2f);
static const ofFloatColor COULEUR_AILES(0.4f, 0.6f, 1.0f);
static const ofFloatColor COULEUR_CORPS(0.7f, 0.8f, 1.0f);
```

<div class="mt-2 text-sm">

- Les couleurs sont celles des modèles, écrites de 0 à 1 : `102 / 255` donne `0.4`

</div>

---
layout: default
breadcrumb: 3 — Le vaisseau / Étape 6
---

# `directionAleatoire()` — une direction au hasard

```cpp
static glm::vec3 directionAleatoire() {
	while (true) {
		glm::vec3 v(ofRandom(-1, 1), ofRandom(-1, 1), ofRandom(-1, 1));
		float longueur = glm::length(v);
		if (longueur > 0.01f && longueur <= 1.0f) {
			return v / longueur;
		}
	}
}
```

<div class="mt-3 text-sm">

<v-clicks>

- On tire un point dans un cube, on ne le garde **que s'il est dans la sphère** de rayon 1, sinon on recommence
- `v / longueur` : le même sens, mais une longueur de 1 — on **normalise**
- `while (true)` ne tourne pas sans fin : le `return` en sort dès qu'un tirage convient

</v-clicks>

</div>

<!--
La direction aléatoire est tirée dans un cube puis gardée seulement si elle
tombe dans la sphère unité, avant d'être normalisée : sinon les explosions
seraient plus denses vers les coins.
Le 0.01f évite de diviser par une longueur presque nulle.
-->

---
layout: default
breadcrumb: 3 — Le vaisseau / Étape 6
---

# `creerExplosion()` — vingt particules au même endroit

```cpp
void ofApp::creerExplosion(const glm::vec3& position, const ofFloatColor& couleur) {
	for (int i = 0; i < PARTICULES_PAR_EXPLOSION; i++) {
		float facteur = ofRandom(0.5f, 1.5f);

		Particule p;
		p.pos = position;
		p.vit = directionAleatoire() * (VITESSE_PARTICULE * facteur);
		p.vie = DUREE_VIE_PARTICULE;
		p.couleur = couleur;
		jeu.particules.push_back(p);
	}
}
```

<div class="mt-3 text-sm">

<v-clicks>

- Toutes partent du **même point**, chacune dans sa direction
- `facteur` : des vitesses un peu différentes, pour un nuage plus naturel
- Chaque particule naît avec toute sa vie

</v-clicks>

</div>

---
layout: default
breadcrumb: 3 — Le vaisseau / Étape 6
---

# `mettreAJourParticules()` — avancer, vieillir, disparaître

```cpp
void ofApp::mettreAJourParticules() {
	for (Particule& p : jeu.particules) {
		p.pos += p.vit;
		p.vie--;
	}
	ofRemove(jeu.particules, [](const Particule& p) { return p.vie <= 0; });
}
```

```cpp
void ofApp::update() {
	mettreAJourParticules();

	if (jeu.gameOver) {
	// ... (inchangé depuis l'étape 5)
```

<div class="mt-3 text-sm">

<v-clicks>

- Chaque frame : position += vitesse, vie −1, supprimée à 0
- Le même schéma que les tirs et les ennemis
- Appelée **avant** le test du game over : l'explosion finale se joue jusqu'au bout

</v-clicks>

</div>

---
layout: default
breadcrumb: 3 — Le vaisseau / Étape 6
---

# Déclencher les explosions

```cpp
// verifierCollisions(), tirs contre ennemis
			if (glm::distance(jeu.tirs[i], jeu.ennemis[j]) < DISTANCE_COLLISION) {
				// ... (inchangé depuis l'étape 5, jusqu'à jeu.score += 100;)
				creerExplosion(jeu.ennemis[j], COULEUR_ENNEMI);
				break;
```

```cpp
// verifierCollisions(), ennemis contre vaisseau
		if (glm::distance(jeu.vaisseauPos, e) < DISTANCE_COLLISION * 1.5f) {
			jeu.vies--;
			creerExplosion(jeu.vaisseauPos, COULEUR_AILES);
			if (jeu.vies <= 0) {
				jeu.gameOver = true;
				creerExplosion(jeu.vaisseauPos, COULEUR_CORPS);
				creerExplosion(jeu.vaisseauPos, COULEUR_AILES);
			}
```

<div class="mt-2 text-sm">

<v-clicks>

- Un ennemi détruit : une explosion **rouge** à sa place
- Le vaisseau touché : une explosion **bleue** ; au game over, deux salves de plus

</v-clicks>

</div>

---
layout: split
breadcrumb: 3 — Le vaisseau / Étape 6
---

# `dessinerParticules()`

<div class="mt-4 text-sm">

<v-clicks>

- L'alpha suit la vie restante : 1 à la naissance, 0 à la mort — la particule **s'efface**
- Une couleur **par sommet** : pas besoin de `ofSetColor`
- Les particules en **dernier**, car transparentes ; plus de vaisseau après le game over : il a explosé

</v-clicks>

</div>

::right::

```cpp
void ofApp::dessinerParticules() {
	meshParticules.clear();
	meshParticules.setMode(OF_PRIMITIVE_POINTS);

	for (const Particule& p : jeu.particules) {
		ofFloatColor c = p.couleur;
		c.a = (float)p.vie / DUREE_VIE_PARTICULE;

		meshParticules.addVertex(p.pos);
		meshParticules.addColor(c);  // une couleur par sommet
	}

	glPointSize(3.0f);
	meshParticules.draw();
}
```

```cpp
// draw()
	camera.begin();
	dessinerEtoiles();
	if (!jeu.gameOver) {
		dessinerVaisseau();
	}
	dessinerTirs();
	dessinerEnnemis();
	dessinerParticules();
	camera.end();
```

<p class="ndp-credit">📄 <a href="/ressources/vaisseau_6_particules/ofApp.h" download>ofApp.h</a> · <a href="/ressources/vaisseau_6_particules/ofApp.cpp" download>ofApp.cpp</a></p>

<!--
(float) : sans lui, vie / 40 serait une division entière, et vaudrait 0
presque tout le temps (Code et pixels, cours 01).
Le mélange alpha est actif par défaut dans openFrameworks.
Même mesh de points que les étoiles de l'étape 1, avec une couleur en plus
pour chaque sommet.
-->
