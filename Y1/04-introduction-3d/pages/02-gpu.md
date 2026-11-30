---
layout: section
breadcrumb: 2 — Le cube avec le GPU
---

# Le cube avec le GPU

Les mêmes matrices, construites par openFrameworks

<!--
On a tout fait à la main. Maintenant on confie le travail aux outils, en
sachant ce qu'ils font : ofCamera construit VIEW et PROJECTION, ofMesh envoie
les sommets à la carte graphique, et c'est le GPU qui fait la division par w
et le viewport.
-->

---
layout: split
breadcrumb: 2 — Le cube avec le GPU / Étape 1A
---

# Étape 1A — La fenêtre et la caméra

openFrameworks construit pour nous les matrices
des étapes 0B à 0D.

<div class="mt-4 text-sm">

<v-clicks>

- une **caméra** : la vue et la projection
- le **Z-buffer** : le plus proche cache le plus loin
- trois **axes** qui tournent avec la souris

</v-clicks>

</div>

::right::

<div>
<ZoomImage src="/ressources/img/1a-fenetre.png" alt="Les trois axes X rouge, Y vert, Z bleu, vus en perspective" class="w-full object-contain" />
</div>

<!--
Nouveau projet openFrameworks : on repart d'un ofApp vide, le main.cpp
commun ne change pas (renderer par défaut, pipeline fixe).
L'image : la souris en (333, 342), soit angleY ≈ −30° et angleX ≈ +25°.
-->

---
layout: split
breadcrumb: 2 — Le cube avec le GPU / Étape 1A
---

# Mise en place — `ofApp.h`

<div class="mt-4 text-sm">

<v-clicks>

- `ofCamera camera;` : la caméra est un **membre**, réglée dans `setup()`, utilisée dans `draw()`
- `dessinerAxes` : **notre** fonction, annoncée dans le `.h` comme au cours 07
- Pas d'`update()` : l'angle se lit à la souris, directement dans `draw()`

</v-clicks>

</div>

::right::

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

<!--
private : seul ofApp appelle dessinerAxes et touche à la caméra.
-->

---
layout: split
breadcrumb: 2 — Le cube avec le GPU / Étape 1A
---

# `setup()` — régler la caméra

<div class="mt-4 text-sm">

<v-clicks>

- `setFov`, `setNearClip`, `setFarClip` → la matrice **PROJECTION** de 0D ; le ratio largeur / hauteur est calculé tout seul
- `setPosition` + `lookAt` → la matrice **VIEW** de 0C : une caméra en z = 6 qui regarde l'origine
- Placer la caméra en z = 6 ou reculer le monde de 6 : **la même matrice**

</v-clicks>

</div>

::right::

```cpp
#include "ofApp.h"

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

<!--
ofCamera calcule la matrice de vue, qui est l'inverse de la transformation
de la caméra (0C : il n'y a pas de caméra, on déplace le monde).
-->

---
layout: default
breadcrumb: 2 — Le cube avec le GPU / Étape 1A
---

# `draw()` — la caméra et la souris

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

<div class="mt-2 text-sm">

<v-clicks>

- `ofEnableDepthTest` : le **Z-buffer** — pour chaque pixel, le plus proche cache le plus loin
- Entre `camera.begin()` et `camera.end()`, tout ce qui est dessiné passe par VIEW et PROJECTION
- `ofMap` : la souris [0, largeur] devient un angle [−180, 180] ; `ofRotateDeg` → la matrice **MODEL**

</v-clicks>

</div>

<!--
Tout ce qui est dessiné entre camera.begin() et camera.end() passe par la
vue et la projection. camera.begin() envoie VIEW et PROJECTION à OpenGL.
openFrameworks efface l'écran (couleur ET profondeur) au début de chaque
frame : rien à écrire pour ça.
-->

---
layout: split
breadcrumb: 2 — Le cube avec le GPU / Étape 1A
---

# `dessinerAxes()` — trois segments 3D

<div class="mt-4 text-sm">

<v-clicks>

- `ofDrawLine` accepte des points **3D** : deux `glm::vec3`
- La convention : X **rouge**, Y **vert**, Z **bleu**
- Longueur 3 : les axes dépasseront du cube de l'étape suivante, qui va de −1 à 1

</v-clicks>

</div>

::right::

```cpp
void ofApp::dessinerAxes(float longueur) {
	ofSetLineWidth(2);

	ofSetColor(255, 0, 0);
	ofDrawLine(glm::vec3(0, 0, 0), glm::vec3(longueur, 0, 0));

	ofSetColor(0, 255, 0);
	ofDrawLine(glm::vec3(0, 0, 0), glm::vec3(0, longueur, 0));

	ofSetColor(0, 0, 255);
	ofDrawLine(glm::vec3(0, 0, 0), glm::vec3(0, 0, longueur));
}
```

<p class="ndp-credit">📄 <a href="/ressources/cube_1a_fenetre/ofApp.h" download>ofApp.h</a> · <a href="/ressources/cube_1a_fenetre/ofApp.cpp" download>ofApp.cpp</a></p>

<!--
Convention des axes : X rouge, Y vert, Z bleu — la même que dans Blender,
Maya, Unreal.
-->

---
layout: split
breadcrumb: 2 — Le cube avec le GPU / Étape 1B
---

# Étape 1B — Les arêtes : `ofMesh`

On définit chaque sommet **une fois**, puis on le
désigne par son **numéro**.

<div class="mt-4 text-sm">

<v-clicks>

- un `ofMesh` = un tableau de sommets + un tableau d'**indices**
- construit **une fois** dans `setup()`, dessiné à chaque frame
- résultat : un cube en **fil de fer**

</v-clicks>

</div>

::right::

<div>
<ZoomImage src="/ressources/img/1b-aretes.png" alt="Cube en fil de fer blanc traversé par les trois axes" class="w-full object-contain" />
</div>

<!--
ofMesh correspond à ce qu'OpenGL moderne appelle VBO (les sommets) et IBO
(les indices), réunis dans un VAO. Le mot suffit pour l'instant.
-->

---
layout: split
breadcrumb: 2 — Le cube avec le GPU / Étape 1B
---

# Les données du cube

```cpp
// ofApp.h, sous ofCamera camera;
	ofMesh aretes;  // sommets + indices des 12 segments
```

<div class="mt-4 text-sm">

<v-clicks>

- Les huit coins de 0A, numérotés de 0 à 7 : l'avant en z = 1, l'arrière en z = −1
- Une arête = **deux numéros** de sommets, pas deux positions
- `static const`, en haut d'`ofApp.cpp` : des données fixes, écrites une fois

</v-clicks>

</div>

::right::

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
```

```cpp
static const int ARETES[12][2] = {
	// face avant
	{0, 1}, {1, 3}, {3, 2}, {2, 0},
	// face arriere
	{4, 5}, {5, 7}, {7, 6}, {6, 4},
	// liens avant-arriere
	{0, 4}, {1, 5}, {2, 6}, {3, 7},
};
```

<!--
Le fichier source porte le dessin du cube en commentaire, avec ses numéros :
c'est le schéma de 0A. Le faire recopier : on s'en sert jusqu'à la fin du bloc.
-->

---
layout: split
breadcrumb: 2 — Le cube avec le GPU / Étape 1B
---

# `setup()` — construire le mesh

<div class="mt-4 text-sm">

<v-clicks>

- `OF_PRIMITIVE_LINES` : les indices sont lus **2 par 2** → un segment par paire
- `addVertex` : les 8 positions ; `addIndex` : les 24 numéros (12 arêtes × 2 extrémités)
- Construit **une fois**, dans `setup()` — pas à chaque frame

</v-clicks>

</div>

::right::

```cpp
void ofApp::setup() {
	// ... (fenêtre et caméra : inchangé depuis 1A)

	aretes.setMode(OF_PRIMITIVE_LINES);

	// 1. Les 8 sommets
	for (int i = 0; i < 8; i++) {
		aretes.addVertex(SOMMETS[i]);
	}

	// 2. Les 24 indices (12 aretes x 2 extremites)
	for (int i = 0; i < 12; i++) {
		aretes.addIndex(ARETES[i][0]);
		aretes.addIndex(ARETES[i][1]);
	}
}
```

<!--
Le sommet 3 sert à trois arêtes ; il n'est stocké qu'une fois. C'est tout
l'intérêt de l'indexation.
-->

---
layout: split
breadcrumb: 2 — Le cube avec le GPU / Étape 1B
---

# `draw()` — dessiner le mesh

<div class="mt-4 text-sm">

<v-clicks>

- Le mesh n'a pas de couleurs par sommet : il prend la **couleur courante** (`ofSetColor`)
- Pas encore de faces : on voit **à travers**, les arêtes de derrière autant que celles de devant

</v-clicks>

</div>

::right::

```cpp
	// ... (début de draw() : inchangé depuis 1A)
	dessinerAxes(3.0f);

	ofSetColor(255);
	ofSetLineWidth(2);
	aretes.draw();

	camera.end();
	ofDisableDepthTest();
}
```

<p class="ndp-credit">📄 <a href="/ressources/cube_1b_aretes/ofApp.h" download>ofApp.h</a> · <a href="/ressources/cube_1b_aretes/ofApp.cpp" download>ofApp.cpp</a></p>

<!--
Faire tourner à la souris : sans faces, l'œil hésite entre deux lectures du
cube (lequel est devant ?). Les faces de 1C lèvent l'ambiguïté.
-->

---
layout: split
breadcrumb: 2 — Le cube avec le GPU / Étape 1C
---

# Étape 1C — Les faces : des triangles

Le GPU ne dessine que des **triangles**.
Un carré, c'est deux triangles.

<div class="mt-4 text-sm">

<v-clicks>

- six faces **colorées**, les arêtes blanches par-dessus
- le Z-buffer de 1A cache enfin quelque chose : l'arrière du cube, l'intérieur des axes

</v-clicks>

</div>

::right::

<div>
<ZoomImage src="/ressources/img/1c-faces.png" alt="Cube aux faces bleue, verte et orange, arêtes blanches, axes qui sortent des faces" class="w-full object-contain" />
</div>

<!--
Le depth buffer de 1A cache automatiquement les faces arrière : rien à
écrire pour ça.
-->

---
layout: split
breadcrumb: 2 — Le cube avec le GPU / Étape 1C
---

# Mise en place — faces et couleurs

```cpp
// ofApp.h
	ofCamera camera;
	ofMesh faces;   // 24 sommets colores, 36 indices
	ofMesh aretes;  // 8 sommets, 24 indices
```

<div class="mt-4 text-sm">

<v-clicks>

- Une face = **4 numéros** de sommets, dans le sens **anti-horaire** vu de l'extérieur
- `ofFloatColor` : des composantes entre **0 et 1**, et non 0-255
- `SOMMETS` et `ARETES` : inchangés depuis 1B

</v-clicks>

</div>

::right::

```cpp
static const int FACES[6][4] = {
	{0, 1, 3, 2},  // avant  (Z+)
	{5, 4, 6, 7},  // arriere (Z-)
	{1, 5, 7, 3},  // droite  (X+)
	{4, 0, 2, 6},  // gauche  (X-)
	{2, 3, 7, 6},  // haut    (Y+)
	{4, 5, 1, 0},  // bas     (Y-)
};
```

```cpp
static const ofFloatColor COULEURS_FACES[6] = {
	{0.3f, 0.6f, 1.0f},  // avant  - bleu
	{1.0f, 0.3f, 0.3f},  // arriere - rouge
	{0.3f, 1.0f, 0.3f},  // droite - vert
	{1.0f, 1.0f, 0.3f},  // gauche - jaune
	{1.0f, 0.5f, 0.0f},  // haut   - orange
	{0.7f, 0.3f, 1.0f},  // bas    - violet
};
```

<!--
Dans le fichier, SOMMETS est écrit en deux lignes au lieu de huit : mêmes
valeurs. FACES et COULEURS_FACES se placent entre SOMMETS et ARETES.
Anti-horaire : se placer face à la face, depuis l'extérieur, et suivre les
numéros avec le doigt.
-->

---
layout: split
breadcrumb: 2 — Le cube avec le GPU / Étape 1C
---

# `setup()` — 24 sommets, 36 indices

<div class="mt-4 text-sm">

- `base` : le numéro, dans le mesh, du premier sommet de la face — 0, 4, 8…
- 4 sommets par face, chacun **avec la couleur de sa face** : `addColor` suit `addVertex`
- Le quad a-b-c-d devient **a-b-c** et **a-c-d** : le sens anti-horaire est conservé

</div>

::right::

```cpp {3-5|7-10|12-18|all}
	// ... (fenêtre et caméra : inchangé depuis 1A)

	faces.setMode(OF_PRIMITIVE_TRIANGLES);
	for (int f = 0; f < 6; f++) {
		int base = faces.getNumVertices();

		for (int i = 0; i < 4; i++) {
			faces.addVertex(SOMMETS[FACES[f][i]]);
			faces.addColor(COULEURS_FACES[f]);
		}

		faces.addIndex(base + 0);
		faces.addIndex(base + 1);
		faces.addIndex(base + 2);

		faces.addIndex(base + 0);
		faces.addIndex(base + 2);
		faces.addIndex(base + 3);
	}

	// ... (mesh des arêtes : inchangé depuis 1B)
```

<!--
Le mesh des faces se construit avant celui des arêtes. Un sommet = une
position + des attributs (ici une couleur) : le coin 0 appartient à 3 faces
de couleurs différentes, on le duplique. 6 faces × 4 sommets = 24 sommets,
et pas 8 ; 6 faces × 2 triangles × 3 = 36 indices.
-->

---
layout: default
breadcrumb: 2 — Le cube avec le GPU / Étape 1C
clicks: 2
---

# Deux triangles par face, trois sommets par coin

<div class="mt-4 mx-auto" style="max-width: 44rem">
<SchemaTriangles :steps="$clicks" />
</div>

<!--
La face avant, FACES[0] = {0, 1, 3, 2}. Clic 1 : base + 0, 1, 2 donne le
triangle 0 → 1 → 3, base + 0, 2, 3 donne 0 → 3 → 2. Les deux tournent dans
le sens anti-horaire vu de face : c'est ce qui dit au GPU « ceci est le
devant ».
Clic 2 : le coin 3 appartient à trois faces de couleurs différentes. Un
sommet n'a qu'une couleur, donc trois sommets au même endroit. La
duplication surprend toujours ; elle revient juste après avec les normales.
-->

---
layout: split
breadcrumb: 2 — Le cube avec le GPU / Étape 1C
---

# `draw()` — les faces, puis les arêtes

<div class="mt-4 text-sm">

<v-clicks>

- `faces.draw()` : le mesh a **ses** couleurs par sommet, `ofSetColor` ne le touche pas
- Arêtes et faces à la **même profondeur** : le Z-buffer hésite et ça clignote (*z-fighting*)
- Le remède : agrandir les arêtes de 0,2 % ; `ofPushMatrix` / `ofPopMatrix` limitent l'`ofScale` aux arêtes

</v-clicks>

</div>

::right::

```cpp
	// ... (début de draw() : inchangé depuis 1A)
	dessinerAxes(3.0f);

	faces.draw();

	ofSetColor(255);
	ofSetLineWidth(2);
	ofPushMatrix();
	ofScale(1.002f, 1.002f, 1.002f);
	aretes.draw();
	ofPopMatrix();

	camera.end();
	ofDisableDepthTest();
}
```

<p class="ndp-credit">📄 <a href="/ressources/cube_1c_faces/ofApp.h" download>ofApp.h</a> · <a href="/ressources/cube_1c_faces/ofApp.cpp" download>ofApp.cpp</a></p>

<!--
Essai parlant : retirer les trois lignes push / scale / pop et faire tourner
le cube — les arêtes clignotent. Le Z-buffer n'arrive pas à décider qui est
devant.
-->

---
layout: split
breadcrumb: 2 — Le cube avec le GPU / Étape 1D
---

# Étape 1D — L'éclairage

Sans lumière, un objet 3D paraît **plat**.

<div class="mt-4 text-sm">

<v-clicks>

- une **normale** par face : la direction où elle regarde
- une **lumière** : la luminosité de chaque face en découle
- clic maintenu : **rotation automatique**

</v-clicks>

</div>

::right::

<div>
<ZoomImage src="/ressources/img/1d-eclairage.png" alt="Le cube éclairé : dessus et droite clairs, face avant sombre" class="w-full object-contain" />
</div>

<!--
L'image est reconstituée (éclairage approché, une teinte par face) : le vrai
programme dégrade légèrement chaque face. Même position de souris qu'en 1C :
comparer les deux images, la face avant, tournée vers le bas et la gauche,
tourne le dos à la lumière.
-->

---
layout: split
breadcrumb: 2 — Le cube avec le GPU / Étape 1D
---

# Mise en place — `ofApp.h`

<div class="mt-4 text-sm">

<v-clicks>

- `update()` revient : un angle qui **avance tout seul**, `angleAuto`
- `ofLight lumiere;` : la lumière est un objet, comme la caméra
- Chaque sommet de `faces` porte maintenant **trois** attributs

</v-clicks>

</div>

::right::

```cpp
class ofApp : public ofBaseApp {
public:
	void setup() override;
	void update() override;
	void draw() override;

private:
	void dessinerAxes(float longueur);

	ofCamera camera;
	ofLight lumiere;
	ofMesh faces;   // 24 sommets : position + couleur + normale
	ofMesh aretes;

	float angleAuto = 0.0f;
};
```

<!--
Nouveau : update(), lumiere, angleAuto. Le reste est celui de 1C.
-->

---
layout: split
breadcrumb: 2 — Le cube avec le GPU / Étape 1D
---

# Une normale par face

<div class="mt-4 text-sm">

<v-clicks>

- La **normale** : un vecteur perpendiculaire à la face, de longueur 1, vers l'**extérieur**
- Même ordre que `FACES` : `NORMALES[f]` va avec la face `f`
- Un **attribut de sommet**, comme la couleur : un coin a trois normales selon sa face — encore une raison de dupliquer

</v-clicks>

</div>

::right::

```cpp
static const glm::vec3 NORMALES[6] = {
	{ 0,  0,  1},  // avant
	{ 0,  0, -1},  // arriere
	{ 1,  0,  0},  // droite
	{-1,  0,  0},  // gauche
	{ 0,  1,  0},  // haut
	{ 0, -1,  0},  // bas
};
```

```cpp
	// dans setup(), la boucle des faces de 1C
		for (int i = 0; i < 4; i++) {
			faces.addVertex(SOMMETS[FACES[f][i]]);
			faces.addColor(COULEURS_FACES[f]);
			faces.addNormal(NORMALES[f]);  // NOUVEAU
		}
```

<!--
NORMALES se place entre FACES et COULEURS_FACES (ce dernier est écrit plus
serré dans le fichier, mêmes valeurs). La face avant regarde vers
+Z, vers la caméra : (0, 0, 1). Faire deviner la droite et le dessus avant
de montrer.
-->

---
layout: default
breadcrumb: 2 — Le cube avec le GPU / Étape 1D
clicks: 2
---

# La normale dit où regarde la face

<div class="mt-2 mx-auto" style="max-width: 42rem">
<SchemaNormales :steps="$clicks" />
</div>

<!--
Sans clic : le cube de 1C sans lumière, trois faces de même couleur, il
paraît plat. Clic 1 : les normales — celle de la face avant pointe vers
nous (le symbole ⊙, une flèche vue de face). Clic 2 : la lumière, en haut
et devant. La face qui la regarde le plus est la plus claire.
Pour les curieux : la luminosité vient du produit scalaire entre la normale
et la direction de la lumière (le cosinus de l'angle entre les deux).
-->

---
layout: split
breadcrumb: 2 — Le cube avec le GPU / Étape 1D
---

# `setup()` — la lumière

<div class="mt-4 text-sm">

<v-clicks>

- `setPointLight` : une **ampoule**, placée en haut, à droite, devant le cube
- **Diffuse** blanche : la lumière principale ; **ambiante** faible : l'ombre n'est pas noire
- **Spéculaire** à zéro : pas de reflet brillant, pour rester simple

</v-clicks>

</div>

::right::

```cpp
	// ... (fin de setup() : les deux meshes)

	lumiere.setPointLight();
	lumiere.setPosition(4, 6, 8);

	lumiere.setDiffuseColor(ofFloatColor(1.0f, 1.0f, 1.0f));
	lumiere.setAmbientColor(ofFloatColor(0.2f, 0.2f, 0.2f));
	lumiere.setSpecularColor(ofFloatColor(0.0f, 0.0f, 0.0f));
}
```

<!--
Lumière ponctuelle (une ampoule), assez loin pour éclairer presque comme le
soleil. L'ambiante faible évite que les faces à l'ombre soient noires.
Pas de spéculaire pour rester simple. ofLight sait aussi faire des lumières
directionnelles (setDirectional).
Avec le renderer par défaut, ofEnableLighting active GL_COLOR_MATERIAL : la
couleur de chaque sommet sert de couleur de matériau.
-->

---
layout: default
breadcrumb: 2 — Le cube avec le GPU / Étape 1D
---

# `update()` et la rotation — le clic maintenu

```cpp {1-5|7-17|all}
void ofApp::update() {
	if (ofGetMousePressed()) {
		angleAuto += 1.0f;
	}
}

	// draw(), juste après camera.begin(), remplace les deux ofRotateDeg
	if (ofGetMousePressed()) {
		ofRotateDeg(angleAuto, 0, 1, 0);
		ofRotateDeg(angleAuto * 0.7f, 1, 0, 0);
	} else {
		float angleY = ofMap(ofGetMouseX(), 0, ofGetWidth(), -180, 180);
		float angleX = ofMap(ofGetMouseY(), 0, ofGetHeight(), -180, 180);
		ofRotateDeg(angleY, 0, 1, 0);
		ofRotateDeg(angleX, 1, 0, 0);
	}
```

<div class="mt-2 text-sm">

- Bouton enfoncé : `angleAuto` gagne **1 degré par frame** ; deux axes, deux vitesses (`* 0.7f`)
- Bouton relâché : la rotation à la souris de 1A — le cube **revient** à l'angle de la souris

</div>

<!--
Une vitesse par frame, et non par seconde : contraire à la règle de Code et
pixels (delta time). À 30 fps, le cube tourne deux fois moins vite. Le
signaler, et faire corriger avec ofGetLastFrameTime() en exercice si le
temps le permet.
-->

---
layout: split
breadcrumb: 2 — Le cube avec le GPU / Étape 1D
---

# `draw()` — allumer, dessiner, éteindre

<div class="mt-4 text-sm">

<v-clicks>

- La lumière n'agit que **entre** `enable()` et `disable()` : seules les faces sont éclairées
- `dessinerAxes` passe **après** les faces, hors éclairage : axes et arêtes gardent des couleurs pures
- Le reste est celui de 1C

</v-clicks>

</div>

::right::

```cpp
	// ... (rotation : diapo précédente)

	ofEnableLighting();
	lumiere.enable();
	faces.draw();
	lumiere.disable();
	ofDisableLighting();

	dessinerAxes(3.0f);

	ofSetColor(255);
	ofSetLineWidth(2);
	ofPushMatrix();
	ofScale(1.002f, 1.002f, 1.002f);  // evite le z-fighting
	aretes.draw();
	ofPopMatrix();
	// ... (fin de draw() : inchangé depuis 1C)
```

<p class="ndp-credit">📄 <a href="/ressources/cube_1d_eclairage/ofApp.h" download>ofApp.h</a> · <a href="/ressources/cube_1d_eclairage/ofApp.cpp" download>ofApp.cpp</a></p>

<!--
Les axes et les arêtes sont dessinés hors éclairage, pour garder des
couleurs pures. Par rapport à 1C, dessinerAxes a changé de place : il vient
maintenant après les faces.
-->

---
layout: split
breadcrumb: 2 — Le cube avec le GPU / Étape 1F
---

# Étape 1F — MVP dans un shader

Les mêmes matrices, mais c'est **le GPU** qui transforme
les sommets, dans le **vertex shader**.

<div class="mt-4 text-sm">

<v-clicks>

- plus d'`ofCamera` : les trois matrices calculées avec **glm**, comme en 0B-0D
- deux petits programmes pour la carte graphique : `cube.vert` et `cube.frag`
- l'image de 1C : sans pipeline fixe, plus d'`ofLight`

</v-clicks>

</div>

::right::

<div>
<ZoomImage src="/ressources/img/1f-shader.png" alt="Le cube coloré de 1C, lignes fines, et la formule gl_Position en haut à gauche" class="w-full object-contain" />
</div>

<!--
Plus de pipeline fixe en OpenGL 3.3 : ofLight ne marche plus, c'est pourquoi
cette version revient aux couleurs de 1C, sans lumière.
Les commentaires du code parlent d'une étape 1E : elle n'existe pas (encore).
On part du code de 1D.
-->

---
layout: split
breadcrumb: 2 — Le cube avec le GPU / Étape 1F
---

# `main.cpp` — demander OpenGL 3.3

<div class="mt-4 text-sm">

<v-clicks>

- Une seule ligne nouvelle : `setGLVersion(3, 3)`, le renderer **programmable**
- Plus de pipeline fixe : tout ce qui est dessiné passe par **des shaders**
- Ce `main.cpp` remplace le commun, **pour cette étape seulement**

</v-clicks>

</div>

::right::

```cpp {6|all}
#include "ofMain.h"
#include "ofApp.h"

int main() {
	ofGLWindowSettings settings;
	settings.setGLVersion(3, 3);
	settings.setSize(800, 600);
	settings.windowMode = OF_WINDOW;

	auto window = ofCreateWindow(settings);
	ofRunApp(window, std::make_shared<ofApp>());
	ofRunMainLoop();
}
```

<!--
Pipeline fixe : OpenGL 2.1, ce que les étapes précédentes utilisaient (ofLight,
couleurs de sommets sans shader). Programmable : on écrit soi-même ce que fait
la carte graphique.
-->

---
layout: split
breadcrumb: 2 — Le cube avec le GPU / Étape 1F
---

# Mise en place — `ofApp.h`

<div class="mt-4 text-sm">

<v-clicks>

- `ofShader shader;` : le programme GPU, chargé depuis deux fichiers
- `camera`, `lumiere` et `dessinerAxes` **disparaissent** : on calcule les matrices nous-mêmes
- Les axes deviennent un **mesh**, comme le cube

</v-clicks>

</div>

::right::

```cpp
class ofApp : public ofBaseApp {
public:
	void setup() override;
	void update() override;
	void draw() override;

private:
	ofShader shader;
	ofMesh faces;
	ofMesh aretes;
	ofMesh axes;

	float angleAuto = 0.0f;
};
```

<!--
Supprimer aussi, dans ofApp.cpp, la fonction dessinerAxes et le tableau
NORMALES. SOMMETS, FACES, COULEURS_FACES et ARETES ne changent pas (FACES est
écrit plus serré dans le fichier, mêmes valeurs).
-->

---
layout: split
breadcrumb: 2 — Le cube avec le GPU / Étape 1F
---

# `setup()` (1/2) — le shader et les arêtes

<div class="mt-4 text-sm">

<v-clicks>

- L'`#include` de glm donne `glm::lookAt`, `glm::perspective`, `glm::rotate`, `glm::scale`
- Plus de réglages de caméra ; `shader.load` lit les fichiers dans `bin/data/shaders/`
- Le shader lit la couleur **de chaque sommet** : les arêtes reçoivent du blanc, sommet par sommet

</v-clicks>

</div>

::right::

```cpp
#include "ofApp.h"
#include "glm/gtc/matrix_transform.hpp"
```

```cpp
void ofApp::setup() {
	ofSetFrameRate(60);
	ofBackground(26, 26, 31);

	shader.load("shaders/cube.vert", "shaders/cube.frag");

	// ... (faces : comme en 1C, sans addNormal)

	aretes.setMode(OF_PRIMITIVE_LINES);
	for (int i = 0; i < 8; i++) {
		aretes.addVertex(SOMMETS[i]);
		aretes.addColor(ofFloatColor(1.0f, 1.0f, 1.0f));
	}
	// ... (indices des arêtes : inchangé depuis 1B)
```

<!--
Les cinq lignes camera.* de setup() disparaissent avec la caméra.
En 1B-1D, la couleur des arêtes venait d'ofSetColor ; notre shader, lui, ne
connaît que les attributs de sommet.
-->

---
layout: default
breadcrumb: 2 — Le cube avec le GPU / Étape 1F
---

# `setup()` (2/2) — les axes deviennent un mesh

```cpp
	axes.setMode(OF_PRIMITIVE_LINES);
	axes.addVertex(glm::vec3(0, 0, 0)); axes.addColor(ofFloatColor(1, 0, 0));
	axes.addVertex(glm::vec3(3, 0, 0)); axes.addColor(ofFloatColor(1, 0, 0));
	axes.addVertex(glm::vec3(0, 0, 0)); axes.addColor(ofFloatColor(0, 1, 0));
	axes.addVertex(glm::vec3(0, 3, 0)); axes.addColor(ofFloatColor(0, 1, 0));
	axes.addVertex(glm::vec3(0, 0, 0)); axes.addColor(ofFloatColor(0, 0, 1));
	axes.addVertex(glm::vec3(0, 0, 3)); axes.addColor(ofFloatColor(0, 0, 1));
}
```

<div class="mt-3 text-sm">

<v-clicks>

- `ofDrawLine` ne connaît pas nos matrices : les axes deviennent **6 sommets colorés**, dessinés par notre shader
- Pas d'indices : les sommets sont lus **dans l'ordre**, 2 par 2
- Pas d'`ofSetLineWidth` : en OpenGL 3.3, l'épaisseur des lignes est fixée à 1 pixel

</v-clicks>

</div>

<!--
L'épaisseur des lignes est fixée à 1 pixel en OpenGL 3.3 : c'est normal
(glLineWidth > 1 n'est pas garanti). update() : inchangé depuis 1D.
-->

---
layout: default
breadcrumb: 2 — Le cube avec le GPU / Étape 1F
---

# `draw()` (1/4) — MODEL

```cpp
void ofApp::draw() {
	float largeur = ofGetWidth();
	float hauteur = ofGetHeight();

	glm::mat4 model(1.0f);
	if (ofGetMousePressed()) {
		model = glm::rotate(model, glm::radians(angleAuto), glm::vec3(0, 1, 0));
		model = glm::rotate(model, glm::radians(angleAuto * 0.7f), glm::vec3(1, 0, 0));
	} else {
		float angleY = ofMap(ofGetMouseX(), 0, largeur, -180, 180);
		float angleX = ofMap(ofGetMouseY(), 0, hauteur, -180, 180);
		model = glm::rotate(model, glm::radians(angleY), glm::vec3(0, 1, 0));
		model = glm::rotate(model, glm::radians(angleX), glm::vec3(1, 0, 0));
	}
```

<div class="mt-2 text-sm">

<v-clicks>

- `glm::mat4 model(1.0f)` : la matrice **identité**, puis deux rotations — les deux `ofRotateDeg` de 1D
- glm compte en **radians** : `glm::radians` convertit les degrés

</v-clicks>

</div>

<!--
C'est le calcul de 0B, dans le même ordre que les ofRotateDeg : Y d'abord,
puis X. update() est celui de 1D.
-->

---
layout: split
breadcrumb: 2 — Le cube avec le GPU / Étape 1F
---

# `draw()` (2/4) — VIEW et PROJECTION

<div class="mt-4 text-sm">

<v-clicks>

- `lookAt` : l'œil en z = 6, la cible à l'origine, le haut en Y — le `setPosition` + `lookAt` de 1A
- `perspective` : 45°, le ratio, near 0.1, far 50 — le `setFov` / `setNearClip` / `setFarClip` de 1A
- Ce qu'`ofCamera` calculait pour nous, et ce qu'on a calculé en 0C et 0D

</v-clicks>

</div>

::right::

```cpp
	glm::mat4 view = glm::lookAt(
		glm::vec3(0, 0, 6), glm::vec3(0, 0, 0), glm::vec3(0, 1, 0));

	glm::mat4 projection = glm::perspective(
		glm::radians(45.0f), largeur / hauteur, 0.1f, 50.0f);
```

<!--
Rien de nouveau ici : c'est la boucle bouclée. Mêmes valeurs qu'en 1A
(position, cible, 45°, 0.1, 50) : le cube apparaît au même endroit qu'en 1D.
-->

---
layout: split
breadcrumb: 2 — Le cube avec le GPU / Étape 1F
---

# `draw()` (3/4) — envoyer au GPU

<div class="mt-4 text-sm">

<v-clicks>

- Entre `shader.begin()` et `shader.end()`, tout ce qui est dessiné passe par **nos** shaders
- Les 3 matrices partent **séparément** (`setUniformMatrix4f`) : la multiplication se fait sur la carte graphique
- Un *uniform* : la même valeur pour **tous** les sommets du dessin

</v-clicks>

</div>

::right::

```cpp
	ofEnableDepthTest();
	shader.begin();

	shader.setUniformMatrix4f("model", model);
	shader.setUniformMatrix4f("view", view);
	shader.setUniformMatrix4f("projection", projection);

	axes.draw();
	faces.draw();
```

<!--
Le nom entre guillemets doit être exactement celui déclaré dans cube.vert :
une faute de frappe, et la matrice n'arrive pas (pas d'erreur de compilation).
-->

---
layout: split
breadcrumb: 2 — Le cube avec le GPU / Étape 1F
---

# `draw()` (4/4) — les arêtes, le texte

<div class="mt-4 text-sm">

<v-clicks>

- Fini `ofScale` : on agrandit **la matrice** (`model` × échelle) et on la renvoie avant les arêtes
- Après `shader.end()`, retour au dessin 2D d'openFrameworks : le texte d'aide en (20, 30)

</v-clicks>

</div>

::right::

```cpp
	glm::mat4 modelAretes = glm::scale(model, glm::vec3(1.002f));
	shader.setUniformMatrix4f("model", modelAretes);
	aretes.draw();

	shader.end();
	ofDisableDepthTest();

	ofSetColor(200);
	ofDrawBitmapString("gl_Position = projection * view * model * position", 20, 30);
}
```

<!--
Même remède au z-fighting qu'en 1C, écrit avec glm : model * échelle, comme
ofScale multipliait la matrice courante.
-->

---
layout: split
breadcrumb: 2 — Le cube avec le GPU / Étape 1F
---

# `cube.vert` — une fois par sommet

<div class="mt-4 text-sm">

<v-clicks>

- Exécuté sur la carte graphique, **une fois par sommet**
- `in` : les attributs du sommet, fournis par l'`ofMesh` sous les noms `position` et `color`
- `gl_Position` : tout le bloc 1 en une ligne, lue **de droite à gauche** — model, puis view, puis projection

</v-clicks>

</div>

::right::

```glsl
#version 330

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

in vec4 position;
in vec4 color;

out vec4 vCouleur;

void main() {
	vCouleur = color;
	gl_Position = projection * view * model * position;
}
```

<!--
Tout le bloc 1 en une ligne, lue de droite à gauche : model, puis view, puis
projection. Les shaders vont dans bin/data/shaders/.
openFrameworks relie les attributs du mesh à ces noms-là, par convention :
position, color.
-->

---
layout: split
breadcrumb: 2 — Le cube avec le GPU / Étape 1F
---

# `cube.frag` — une fois par pixel

<div class="mt-4 text-sm">

<v-clicks>

- Exécuté **une fois par pixel** de chaque triangle
- `vCouleur` arrive **interpolée** entre les sommets du triangle
- Division par w, viewport, Z-buffer : faits par le GPU **entre** les deux shaders

</v-clicks>

</div>

::right::

```glsl
#version 330

in vec4 vCouleur;

out vec4 outputColor;

void main() {
	outputColor = vCouleur;
}
```

<!--
Ici l'interpolation ne se voit pas : les 4 sommets d'une face ont la même
couleur. Essai : donner une couleur différente à chaque sommet d'une face
dans setup(), et regarder le dégradé.
-->

---
layout: default
breadcrumb: 2 — Le cube avec le GPU / Étape 1F
clicks: 4
---

# Qui fait quoi

<div class="mt-4 mx-auto" style="max-width: 46rem">
<SchemaGPU :steps="$clicks" />
</div>

<p class="ndp-credit">📄 <a href="/ressources/cube_1f_shader/ofApp.h" download>ofApp.h</a> · <a href="/ressources/cube_1f_shader/ofApp.cpp" download>ofApp.cpp</a> · <a href="/ressources/cube_1f_shader/main.cpp" download>main.cpp</a> · <a href="/ressources/cube_1f_shader/data/shaders/cube.vert" download>cube.vert</a> · <a href="/ressources/cube_1f_shader/data/shaders/cube.frag" download>cube.frag</a></p>

<!--
Relire le trajet du début avec ce schéma : MODEL, VIEW, PROJECTION sont
dans le vertex shader (notre code) ; ÷ w et viewport sont faits par le GPU
tout seul ; le fragment shader colore chaque pixel. Le vertex shader tourne
une fois par sommet, le fragment shader une fois par pixel — en parallèle,
c'est pour ça que le GPU est rapide.
-->

---
layout: statement
---

# Une image 3D, c'est des sommets, des matrices et des triangles

Tout le reste est construit dessus.

<!--
Clôture des deux premiers blocs : tout ce que fait le GPU tient en ces trois
mots. Le vaisseau va le mettre en jeu, et Unity le rangera dans des objets
et des composants : un Mesh Filter (des sommets), des Transform (des
matrices), un Mesh Renderer (des triangles). Les autres moteurs (Unreal,
Godot) et les logiciels de rendu aussi. Ce qu'ils font de plus, c'est de
la lumière et des matériaux — et ça aussi, ça se calcule.
-->
