---
layout: section
breadcrumb: 1 — Le pipeline à la main
---

# Le pipeline à la main

Un sommet, de l'objet jusqu'au pixel

<!--
Dans ce bloc, pas d'ofCamera : on calcule chaque matrice nous-mêmes avec glm
et on dessine en 2D avec ofDrawLine. Le but est de voir chaque changement de
repère séparément, avant que le GPU les fasse tous d'un coup.
-->

---
layout: split
breadcrumb: 1 — Le pipeline à la main / Étape 0A
---

# Étape 0A — L'espace objet

Un objet 3D, c'est d'abord une **liste de sommets**,
définis autour de **son propre centre** (0, 0, 0).

<div class="mt-4 text-sm">

<v-clicks>

- Ces coordonnées disent la **forme**, pas l'endroit où se trouve l'objet
- Pour les afficher, aucun calcul 3D : on **oublie z**. Résultat : un carré

</v-clicks>

</div>

::right::

<div>
<ZoomImage src="/ressources/img/0a-objet.png" alt="Un carré blanc, huit sommets jaunes numérotés deux par deux au même endroit, axes rouge et vert" class="w-full object-contain" />
</div>

<!--
L'image est ce qu'affiche le programme de l'étape. On l'écrit en entier :
le .h, les données du cube, une fonction de conversion, puis draw() en
trois morceaux.
-->

---
layout: split
breadcrumb: 1 — Le pipeline à la main / Étape 0A
---

# Mise en place

<div class="mt-4 text-sm">

<v-clicks>

- Le `.h` ne garde que `setup()` et `draw()` : pas d'`update()`, rien ne bouge dans cette étape
- `ofBackground(26, 26, 31)` : un gris très sombre, le fond de tout le bloc
- Tout le reste s'écrit dans `ofApp.cpp`, **au-dessus** de `setup()`

</v-clicks>

</div>

::right::

```cpp
// ofApp.h
#pragma once
#include "ofMain.h"

class ofApp : public ofBaseApp {
public:
	void setup() override;
	void draw() override;
};
```

```cpp
// ofApp.cpp
#include "ofApp.h"

void ofApp::setup() {
	ofSetFrameRate(60);
	ofBackground(26, 26, 31);
}
```

<!--
Partir du projet généré par le Project Generator et vider ofApp.h de tout
ce qui n'est pas setup et draw.
-->

---
layout: split
breadcrumb: 1 — Le pipeline à la main / Étape 0A
---

# Les sommets et les arêtes

<div class="mt-4 text-sm">

<v-clicks>

- Le **numéro** d'un sommet, c'est son **indice** dans le tableau `SOMMETS`
- Une arête ne recopie pas de coordonnées : c'est une **paire d'indices**
- `static const` : des tableaux fixes, visibles dans tout le fichier

</v-clicks>

</div>

::right::

```cpp
static const glm::vec3 SOMMETS[8] = {
	{-1, -1,  1},  // 0 : avant bas gauche
	{ 1, -1,  1},  // 1 : avant bas droit
	{-1,  1,  1},  // 2 : avant haut gauche
	{ 1,  1,  1},  // 3 : avant haut droit
	{-1, -1, -1},  // 4 : arrière bas gauche
	{ 1, -1, -1},  // 5 : arrière bas droit
	{-1,  1, -1},  // 6 : arrière haut gauche
	{ 1,  1, -1},  // 7 : arrière haut droit
};
```

```cpp
static const int ARETES[12][2] = {
	{0, 1}, {1, 3}, {3, 2}, {2, 0},  // face avant
	{4, 5}, {5, 7}, {7, 6}, {6, 4},  // face arrière
	{0, 4}, {1, 5}, {2, 6}, {3, 7},  // liens avant-arrière
};
```

<!--
glm::vec3 : trois float x, y, z, la struct du cours 08 avec des opérations
en plus. Douze arêtes = quatre devant, quatre derrière, quatre qui relient.
Un sommet partagé par trois arêtes n'est écrit qu'une fois : c'est l'idée
qui reviendra avec ofMesh et ses indices (1B).
-->

---
layout: split
breadcrumb: 1 — Le pipeline à la main / Étape 0A
---

# `versEcranNaif` — de la 3D aux pixels

<div class="mt-4 text-sm">

<v-clicks>

- Affichage naïf : on **oublie z**, 1 unité = 80 pixels
- Le point (0, 0, 0) tombe au **centre** de la fenêtre
- À l'écran, Y va vers le **bas** : on inverse y

</v-clicks>

</div>

::right::

```cpp
constexpr float ECHELLE = 80.0f;  // pixels par unité

static glm::vec2 versEcranNaif(glm::vec3 p) {
	return glm::vec2(
		ofGetWidth() / 2.0f + p.x * ECHELLE,
		ofGetHeight() / 2.0f - p.y * ECHELLE
	);
}
```

<!--
Le « - p.y » est le même retournement que dans Code et pixels : y grandit
vers le bas dans la fenêtre. Faire chercher où tombe le sommet 3 (1, 1, 1)
dans une fenêtre de 800 x 600 avant de lancer.
-->

---
layout: split
breadcrumb: 1 — Le pipeline à la main / Étape 0A
---

# `draw()` (1/3) — les axes

<div class="mt-4 text-sm">

<v-clicks>

- Un axe = une ligne entre deux points 3D, convertis comme les autres
- X rouge, Y vert, Z bleu : la convention des logiciels 3D
- Z pointe **vers nous** : on ne le voit que comme un point

</v-clicks>

</div>

::right::

```cpp
void ofApp::draw() {
	glm::vec2 origine = versEcranNaif(glm::vec3(0, 0, 0));
	glm::vec2 axeX = versEcranNaif(glm::vec3(3, 0, 0));
	glm::vec2 axeY = versEcranNaif(glm::vec3(0, 3, 0));

	ofSetLineWidth(2);
	ofSetColor(255, 0, 0);
	ofDrawLine(origine.x, origine.y, axeX.x, axeX.y);
	ofSetColor(0, 255, 0);
	ofDrawLine(origine.x, origine.y, axeY.x, axeY.y);
	ofSetColor(0, 0, 255);
	ofDrawCircle(origine.x, origine.y, 4);
```

<!--
Même convention de couleurs dans Blender, Maya, Unreal : RGB = XYZ.
-->

---
layout: split
breadcrumb: 1 — Le pipeline à la main / Étape 0A
---

# `draw()` (2/3) — les arêtes

<div class="mt-4 text-sm">

<v-clicks>

- On convertit les 8 sommets **une fois**, dans un tableau de pixels
- Chaque arête relie deux pixels de ce tableau, par leurs indices
- `ofSetLineWidth(2)` des axes est toujours actif : arêtes épaisses

</v-clicks>

</div>

::right::

```cpp
	glm::vec2 ecran[8];
	for (int i = 0; i < 8; i++) {
		ecran[i] = versEcranNaif(SOMMETS[i]);
	}

	ofSetColor(255);
	for (int i = 0; i < 12; i++) {
		glm::vec2 a = ecran[ARETES[i][0]];
		glm::vec2 b = ecran[ARETES[i][1]];
		ofDrawLine(a.x, a.y, b.x, b.y);
	}
```

<!--
ecran[ARETES[i][0]] se lit de l'intérieur vers l'extérieur : l'arête i,
son premier sommet, la position à l'écran de ce sommet.
-->

---
layout: default
breadcrumb: 1 — Le pipeline à la main / Étape 0A
---

# `draw()` (3/3) — les sommets et le texte

```cpp {1-12|14-18|all}
	for (int i = 0; i < 8; i++) {
		ofSetColor(255, 200, 0);
		ofDrawCircle(ecran[i].x, ecran[i].y, 4);

		std::string texte = ofToString(i) + " ("
			+ ofToString(SOMMETS[i].x, 0) + ", "
			+ ofToString(SOMMETS[i].y, 0) + ", "
			+ ofToString(SOMMETS[i].z, 0) + ")";

		float decalage = (SOMMETS[i].z > 0) ? -10.0f : 20.0f;
		ofDrawBitmapString(texte, ecran[i].x + 8, ecran[i].y + decalage);
	}

	ofSetColor(200);
	ofDrawBitmapString("ETAPE 0A - Espace objet", 20, 30);
	ofDrawBitmapString("Les sommets sont definis autour du centre de l'objet.", 20, 50);
	ofDrawBitmapString("Affichage naif : on ignore z -> on ne voit qu'un carre.", 20, 66);
}
```

<div class="mt-2 text-sm">

- `ofToString(valeur, 0)` : le nombre en texte, sans décimale
- Avant et arrière tombent au **même pixel** : `condition ? a : b` choisit le décalage, le texte monte (avant, z > 0) ou descend (arrière)
- Puis le texte d'aide, en gris, en haut à gauche

</div>

<!--
Faire remarquer que le programme affiche les coordonnées de chaque sommet :
deux sommets différents (0 et 4, par exemple) tombent au même pixel.
-->

---
layout: default
breadcrumb: 1 — Le pipeline à la main / Étape 0A
clicks: 1
---

# Huit sommets, un carré

<div class="mt-4 mx-auto" style="max-width: 44rem">
<SchemaCube :steps="$clicks" />
</div>

<p class="ndp-credit">📄 <a href="/ressources/cube_0a_objet/ofApp.h" download>ofApp.h</a> · <a href="/ressources/cube_0a_objet/ofApp.cpp" download>ofApp.cpp</a></p>

<!--
À gauche, le cube tel qu'on se le représente : faire lire les numéros, ce
sont les indices du tableau SOMMETS. Le sommet 4 est caché, ses arêtes sont
en pointillé.
Clic : ce que le programme affiche vraiment. 0 et 4 tombent au même pixel,
comme 1 et 5, 2 et 6, 3 et 7. Il faut des transformations pour voir que
c'est un cube : c'est l'objet des trois étapes suivantes.
-->

---
layout: split
breadcrumb: 1 — Le pipeline à la main / Étape 0B
---

# Étape 0B — Objet → monde

La matrice **MODEL** place l'objet dans la scène :
où, orienté comment, de quelle taille.

<div class="mt-4 text-sm">

<v-clicks>

- Le **même** cube, deux matrices : deux instances
- Le cube tourne, ses sommets bougent en x et y : enfin du volume

</v-clicks>

</div>

::right::

<div>
<ZoomImage src="/ressources/img/0b-monde.png" alt="Un grand cube blanc tourné à gauche, un petit cube bleu à droite, la matrice MODEL affichée en haut" class="w-full object-contain" />
</div>

<!--
Le cube A tourne avec la souris, le cube B tout seul. Le programme affiche la
matrice MODEL du cube A et le trajet d'un sommet (cercle jaune) : objet puis
monde.
-->

---
layout: default
breadcrumb: 1 — Le pipeline à la main / Étape 0B
---

# Mise en place

```cpp
// ofApp.h
class ofApp : public ofBaseApp {
public:
	void setup() override;
	void draw() override;

private:
	void dessinerCube(glm::mat4 model, ofColor couleur);
	void afficherMatrice(std::string nom, glm::mat4 m, float x, float y);
};
```

```cpp
// ofApp.cpp
#include "ofApp.h"
#include "glm/gtc/matrix_transform.hpp"

// ... SOMMETS, ARETES, ECHELLE (inchangés depuis 0A)
constexpr int SOMMET_SUIVI = 3;
// ... versEcranNaif, setup() (inchangés depuis 0A)
```

<div class="mt-2 text-sm">

<v-clicks>

- Deux fonctions à nous, en `private` : dessiner un cube, afficher une matrice
- `matrix_transform.hpp` apporte `glm::translate`, `glm::rotate`, `glm::scale`
- `SOMMET_SUIVI` : le sommet dont on va afficher le trajet

</v-clicks>

</div>

<!--
draw() est entièrement réécrit : on peut vider celui de 0A.
-->

---
layout: default
breadcrumb: 1 — Le pipeline à la main / Étape 0B
---

# `draw()` (1/3) — deux matrices MODEL

```cpp
void ofApp::draw() {
	float angleY = ofMap(ofGetMouseX(), 0, ofGetWidth(), -180, 180);
	float angleX = ofMap(ofGetMouseY(), 0, ofGetHeight(), -180, 180);

	glm::mat4 modelA(1.0f);  // identité : « ne fait rien »
	modelA = glm::translate(modelA, glm::vec3(-2, 0, 0));
	modelA = glm::rotate(modelA, glm::radians(angleY), glm::vec3(0, 1, 0));
	modelA = glm::rotate(modelA, glm::radians(angleX), glm::vec3(1, 0, 0));

	glm::mat4 modelB(1.0f);
	modelB = glm::translate(modelB, glm::vec3(2.5f, 0, 0));
	modelB = glm::rotate(modelB, ofGetElapsedTimef(), glm::vec3(0, 1, 0));
	modelB = glm::scale(modelB, glm::vec3(0.5f));
```

<div class="mt-2 text-sm">

<v-clicks>

- On part de l'**identité**, chaque appel lui **ajoute** une transformation : `translate`, `rotate`, `scale`
- Cube A : à gauche, tourné par la souris (`ofMap` : de 0 à la largeur → de −180° à 180°)
- Cube B : à droite, deux fois plus petit ; `ofGetElapsedTimef()` sert d'angle, **en radians**

</v-clicks>

</div>

<!--
glm::rotate attend des radians : d'où glm::radians(angleY) pour le cube A.
Pour le cube B, le temps en secondes est directement un angle en radians,
le cube fait donc un tour en un peu plus de six secondes (2π).
-->

---
layout: default
breadcrumb: 1 — Le pipeline à la main / Étape 0B
clicks: 4
---

# L'ordre des transformations compte

<div class="mt-2 text-sm">

<span class="font-mono text-base">model = T * R * S</span>
<span v-click="1" class="ml-4">appliqué au sommet de <b>droite à gauche</b> : l'échelle, puis la rotation, puis la translation</span>

</div>

<div class="mt-2 mx-auto" style="max-width: 40rem">
<SchemaOrdre :steps="$clicks < 2 ? 0 : $clicks < 4 ? 1 : 2" />
</div>

<div v-click="3" class="text-sm">
<b>Essaie</b> : pour le cube B, inverse <code>translate</code> et <code>rotate</code>. Que se passe-t-il ?
</div>

<!--
Clic 2 : le cas du code (translate puis rotate), le cube tourne sur
lui-même. Clic 3 : l'essai — laisser les étudiants le faire AVANT le
clic 4, qui montre la réponse : il tourne autour de l'origine.
C'est l'erreur la plus fréquente en 3D, elle reviendra dans le vaisseau
(ofTranslate puis ofRotateDeg pour incliner le vaisseau).
-->

---
layout: default
breadcrumb: 1 — Le pipeline à la main / Étape 0B
---

# `dessinerCube` — objet → monde

```cpp
void ofApp::dessinerCube(glm::mat4 model, ofColor couleur) {
	glm::vec2 ecran[8];
	for (int i = 0; i < 8; i++) {
		glm::vec4 monde = model * glm::vec4(SOMMETS[i], 1.0f);  // objet -> monde
		ecran[i] = versEcranNaif(glm::vec3(monde));             // monde -> écran (naïf)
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

<div class="mt-2 text-sm">

<v-clicks>

- `sommet_monde = model * sommet_objet` : une multiplication par sommet
- On ajoute **w = 1** (coordonnées homogènes) : c'est ce 1 qui permet à la matrice 4×4 de faire aussi les **translations**
- Les deux boucles de 0A, rangées dans une fonction : **une fonction, autant de cubes qu'on veut**

</v-clicks>

</div>

<!--
glm::vec3(monde) garde x, y, z et jette w. À écrire sous draw().
-->

---
layout: default
breadcrumb: 1 — Le pipeline à la main / Étape 0B
---

# `draw()` (2/3) — les axes du monde, deux instances

```cpp
	glm::vec2 origine = versEcranNaif(glm::vec3(0, 0, 0));
	glm::vec2 axeX = versEcranNaif(glm::vec3(1, 0, 0));
	glm::vec2 axeY = versEcranNaif(glm::vec3(0, 1, 0));
	ofSetLineWidth(2);
	ofSetColor(255, 0, 0);
	ofDrawLine(origine.x, origine.y, axeX.x, axeX.y);
	ofSetColor(0, 255, 0);
	ofDrawLine(origine.x, origine.y, axeY.x, axeY.y);

	dessinerCube(modelA, ofColor(255));
	dessinerCube(modelB, ofColor(100, 180, 255));

	ofSetColor(200);
	ofDrawBitmapString("ETAPE 0B - Objet -> Monde (MODEL)", 20, 30);
	afficherMatrice("MODEL du cube A", modelA, 20, 60);
```

<div class="mt-2 text-sm">

<v-clicks>

- Les axes du **monde**, longs d'une unité (le point bleu de Z disparaît)
- Deux appels, deux matrices : le **même** cube dessiné deux fois

</v-clicks>

</div>

<!--
Les axes restent au centre de l'écran : c'est l'origine du monde, autour de
laquelle les deux cubes sont placés.
-->

---
layout: split
breadcrumb: 1 — Le pipeline à la main / Étape 0B
---

# `formater` — aligner les nombres

<div class="mt-4 text-sm">

<v-clicks>

- `ofToString(v, 2)` : le nombre avec **deux décimales**
- On complète à gauche jusqu'à 6 caractères : les colonnes s'alignent
- Deux fonctions, **même nom**, paramètres différents : la **surcharge**. Le compilateur choisit selon le type passé

</v-clicks>

</div>

<div class="mt-4 text-xs op-75">
À placer sous <code>versEcranNaif</code>, avant <code>setup()</code>.
</div>

::right::

```cpp
static std::string formater(float v) {
	std::string s = ofToString(v, 2);
	while (s.size() < 6) {
		s = " " + s;
	}
	return s;
}

static std::string formater(glm::vec4 v) {
	return "(" + formater(v.x) + " " + formater(v.y) + " "
		+ formater(v.z) + " " + formater(v.w) + ")";
}
```

<!--
La surcharge a été vue dans le cours 06 quater de Code et pixels. La version
vec4 appelle quatre fois la version float.
-->

---
layout: default
breadcrumb: 1 — Le pipeline à la main / Étape 0B
---

# `afficherMatrice` — lire une `glm::mat4`

```cpp
void ofApp::afficherMatrice(std::string nom, glm::mat4 m, float x, float y) {
	ofSetColor(200);
	ofDrawBitmapString(nom, x, y);
	for (int ligne = 0; ligne < 4; ligne++) {
		std::string texte;
		for (int col = 0; col < 4; col++) {
			texte += formater(m[col][ligne]) + " ";
		}
		ofDrawBitmapString(texte, x, y + 16 + ligne * 14);
	}
}
```

<div class="mt-2 text-sm">

<v-clicks>

- glm range ses matrices **par colonne** : `m[colonne][ligne]`, d'où l'ordre inversé des indices
- On affiche ligne par ligne, 14 pixels plus bas à chaque fois
- À l'écran, la dernière colonne contient la translation **(−2, 0, 0)** du cube A

</v-clicks>

</div>

<!--
Faire bouger la souris : les trois premières colonnes changent (la
rotation), la dernière reste (-2, 0, 0).
-->

---
layout: default
breadcrumb: 1 — Le pipeline à la main / Étape 0B
---

# `draw()` (3/3) — le trajet d'un sommet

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

<div class="mt-2 text-sm">

<v-clicks>

- Le calcul de `dessinerCube`, pour **un seul** sommet, affiché avant et après MODEL
- `ofNoFill()` : un cercle vide autour du sommet ; `ofFill()` rétablit le remplissage

</v-clicks>

</div>

<p class="ndp-credit">📄 <a href="/ressources/cube_0b_monde/ofApp.h" download>ofApp.h</a> · <a href="/ressources/cube_0b_monde/ofApp.cpp" download>ofApp.cpp</a></p>

<!--
L'objet ne change jamais : (1, 1, 1, 1). Seul le monde bouge avec la souris.
Le w reste à 1 après MODEL.
-->

---
layout: split
breadcrumb: 1 — Le pipeline à la main / Étape 0C
---

# Étape 0C — Monde → vue

La matrice **VIEW** exprime le monde du point de vue
de la caméra : après elle, la caméra est à l'origine
et regarde vers −Z.

<div class="mt-4 text-sm">

<v-clicks>

- Il n'existe **pas de caméra** dans la carte graphique
- Déplacer la caméra à droite = déplacer **le monde entier** à gauche

</v-clicks>

</div>

::right::

<div>
<ZoomImage src="/ressources/img/0c-vue.png" alt="Les deux cubes et une grille au sol vus d'en haut et de face, la matrice VIEW affichée en haut" class="w-full object-contain" />
</div>

<!--
Dans cette étape le cube A ne tourne plus : c'est la caméra qu'on déplace,
au clavier. La grille au sol donne un repère.
-->

---
layout: default
breadcrumb: 1 — Le pipeline à la main / Étape 0C
---

# Mise en place

```cpp
// ofApp.h
class ofApp : public ofBaseApp {
public:
	void setup() override;
	void update() override;
	void draw() override;

private:
	void dessinerCube(glm::mat4 model, glm::mat4 view, ofColor couleur);
	void dessinerGrille(glm::mat4 view);
	void afficherMatrice(std::string nom, glm::mat4 m, float x, float y);

	float camAngle = 0.0f;     // degrés, autour de l'axe Y
	float camHauteur = 3.0f;
	float camDistance = 8.0f;
};
```

<div class="mt-2 text-sm">

<v-clicks>

- `update()` revient : c'est là qu'on lira le clavier
- La caméra est décrite **en orbite** : un angle autour de Y, une hauteur, une distance à l'origine
- Dans `ofApp.cpp` : `constexpr float ECHELLE = 50.0f;` (la scène est plus grande) ; `SOMMET_SUIVI` et `formater(glm::vec4 v)` ne servent plus et disparaissent

</v-clicks>

</div>

<!--
Le sommet suivi et la version vec4 de formater reviendront en 0E. La version
float de formater, versEcranNaif, setup et afficherMatrice ne changent pas.
-->

---
layout: default
breadcrumb: 1 — Le pipeline à la main / Étape 0C
---

# `update()` — le clavier déplace la caméra

```cpp
void ofApp::update() {
	if (ofGetKeyPressed(OF_KEY_LEFT))  camAngle -= 1.0f;
	if (ofGetKeyPressed(OF_KEY_RIGHT)) camAngle += 1.0f;
	if (ofGetKeyPressed(OF_KEY_UP))    camHauteur += 0.05f;
	if (ofGetKeyPressed(OF_KEY_DOWN))  camHauteur -= 0.05f;
	if (ofGetKeyPressed('w') || ofGetKeyPressed('W')) camDistance -= 0.1f;
	if (ofGetKeyPressed('s') || ofGetKeyPressed('S')) camDistance += 0.1f;

	camHauteur = ofClamp(camHauteur, -6.0f, 6.0f);
	camDistance = ofClamp(camDistance, 5.0f, 20.0f);
}
```

<div class="mt-2 text-sm">

<v-clicks>

- `ofGetKeyPressed` est vrai **tant que** la touche est enfoncée : la caméra bouge en continu
- `||` : « ou » — W majuscule ou minuscule
- `ofClamp` garde la valeur entre deux bornes : la caméra ne s'éloigne ni ne s'approche trop

</v-clicks>

</div>

<!--
Les pas sont par frame (1 degré par frame), pas par seconde : contrairement
à la règle de Code et pixels, il n'y a pas de delta time ici. Le signaler si
la question vient.
-->

---
layout: split
breadcrumb: 1 — Le pipeline à la main / Étape 0C
---

# `draw()` (1/2) — MODEL et VIEW

<div class="mt-2 text-sm">

- Le cube A ne garde que sa translation : **plus de rotation**, la souris ne sert plus
- La caméra tourne en cercle autour de l'origine : `sin` et `cos` de l'angle, fois la distance
- VIEW est l'**inverse** de la matrice qui place la caméra : `glm::lookAt` la calcule directement

</div>

::right::

```cpp {1-5|7-12|14-18|all}
void ofApp::draw() {
	glm::mat4 modelA(1.0f);
	modelA = glm::translate(modelA, glm::vec3(-2, 0, 0));

	// ... modelB (inchangé depuis 0B)

	float a = glm::radians(camAngle);
	glm::vec3 cameraPos(
		sin(a) * camDistance,
		camHauteur,
		cos(a) * camDistance
	);

	glm::mat4 view = glm::lookAt(
		cameraPos,            // position de la caméra
		glm::vec3(0, 0, 0),   // point regardé
		glm::vec3(0, 1, 0)    // le haut
	);
```

<div class="mt-3 text-xs op-75">
Flèches : tourner, monter, descendre · W / S : avancer, reculer
</div>

<!--
La caméra tourne en cercle autour de l'origine : on retrouve cos et sin du
cercle de cercles (cours 13 de Code et pixels).
Les deux lignes angleY / angleX de 0B disparaissent, ainsi que les deux
rotate du cube A.
-->

---
layout: default
breadcrumb: 1 — Le pipeline à la main / Étape 0C
clicks: 2
---

# Il n'y a pas de caméra

<div class="mt-4 mx-auto" style="max-width: 42rem">
<SchemaCamera :steps="$clicks" />
</div>

<!--
Vu de dessus. Clic 1 : ce qu'on imagine, la caméra se déplace. Clic 2 : ce
que fait vraiment la matrice VIEW, la caméra reste à l'origine et c'est le
monde entier qui bouge dans l'autre sens. Même position relative, même
image. D'où « VIEW est l'inverse de la matrice de la caméra ».
Image à donner : dans un train à l'arrêt, quand le train d'à côté part, on
ne sait plus lequel des deux bouge.
-->

---
layout: default
breadcrumb: 1 — Le pipeline à la main / Étape 0C
---

# `dessinerCube` — une ligne de plus

```cpp
void ofApp::dessinerCube(glm::mat4 model, glm::mat4 view, ofColor couleur) {
	glm::vec2 ecran[8];
	for (int i = 0; i < 8; i++) {
		glm::vec4 monde = model * glm::vec4(SOMMETS[i], 1.0f);  // objet -> monde
		glm::vec4 vue = view * monde;                           // monde -> vue
		ecran[i] = versEcranNaif(glm::vec3(vue));               // vue -> écran (naïf)
	}

	ofSetColor(couleur);
	ofSetLineWidth(2);
	for (int i = 0; i < 12; i++) {
		glm::vec2 p1 = ecran[ARETES[i][0]];
		glm::vec2 p2 = ecran[ARETES[i][1]];
		ofDrawLine(p1.x, p1.y, p2.x, p2.y);
	}
}
```

<div class="mt-2 text-sm">

<v-clicks>

- `sommet_vue = view * model * sommet_objet` : encore de droite à gauche
- C'est le point **vu par la caméra** qu'on affiche, toujours en oubliant z

</v-clicks>

</div>

<!--
Les variables a et b de 0B s'appellent maintenant p1 et p2 : simple
changement de nom, la boucle des arêtes fait la même chose.
-->

---
layout: default
breadcrumb: 1 — Le pipeline à la main / Étape 0C
---

# `dessinerGrille` — un sol pour se repérer

```cpp
void ofApp::dessinerGrille(glm::mat4 view) {
	ofSetColor(70);
	ofSetLineWidth(1);
	for (int i = -5; i <= 5; i++) {
		glm::vec2 a = versEcranNaif(glm::vec3(view * glm::vec4(i, -1.5f, -5, 1)));
		glm::vec2 b = versEcranNaif(glm::vec3(view * glm::vec4(i, -1.5f,  5, 1)));
		ofDrawLine(a.x, a.y, b.x, b.y);

		glm::vec2 c = versEcranNaif(glm::vec3(view * glm::vec4(-5, -1.5f, i, 1)));
		glm::vec2 d = versEcranNaif(glm::vec3(view * glm::vec4( 5, -1.5f, i, 1)));
		ofDrawLine(c.x, c.y, d.x, d.y);
	}
}
```

<div class="mt-2 text-sm">

<v-clicks>

- Le sol est donné **directement en coordonnées monde** : pas de matrice model
- 11 lignes dans chaque direction, de −5 à 5, à la hauteur y = −1,5 (sous les cubes)

</v-clicks>

</div>

<!--
Sans la grille, une caméra qui tourne autour de deux cubes immobiles est
difficile à lire. Avec, on voit le sol tourner.
-->

---
layout: default
breadcrumb: 1 — Le pipeline à la main / Étape 0C
---

# `draw()` (2/2) — dessiner, et vérifier

```cpp {1-7|9-16|all}
	dessinerGrille(view);
	dessinerCube(modelA, view, ofColor(255));
	dessinerCube(modelB, view, ofColor(100, 180, 255));

	ofSetColor(200);
	ofDrawBitmapString("ETAPE 0C - Monde -> Vue (VIEW)", 20, 30);
	afficherMatrice("VIEW", view, 20, 60);

	glm::vec4 retour = glm::inverse(view) * glm::vec4(0, 0, 0, 1);
	float y = ofGetHeight() - 64;
	ofDrawBitmapString("position camera         (" + formater(cameraPos.x) + " "
		+ formater(cameraPos.y) + " " + formater(cameraPos.z) + ")", 20, y);
	ofDrawBitmapString("inverse(view) * (0,0,0) (" + formater(retour.x) + " "
		+ formater(retour.y) + " " + formater(retour.z) + ")", 20, y + 14);
	ofDrawBitmapString("Fleches : tourner / monter.  W/S : distance (aucun effet ici !)",
		20, y + 42);
}
```

<div class="mt-2 text-sm">

- La grille d'abord, les cubes par-dessus ; le trajet du sommet suivi et le cercle jaune de 0B disparaissent
- La preuve : `inverse(view)` ramène l'origine de la vue (la caméra) à sa **position dans le monde**

</div>

<p class="ndp-credit">📄 <a href="/ressources/cube_0c_vue/ofApp.h" download>ofApp.h</a> · <a href="/ressources/cube_0c_vue/ofApp.cpp" download>ofApp.cpp</a></p>

<!--
Les deux lignes affichées en bas doivent être identiques : faire tourner la
caméra et le vérifier.
Observation à faire faire : W et S ne changent RIEN à l'image. Notre
affichage naïf ignore z, donc la distance à la caméra n'a aucun effet.
C'est ce que corrige la projection.
-->

---
layout: split
breadcrumb: 1 — Le pipeline à la main / Étape 0D
---

# Étape 0D — Vue → projection → écran

Les trois dernières étapes du trajet, dans une seule
fonction.

<div class="mt-4 text-sm">

<v-clicks>

- Le trajet complet : objet → monde → vue → clip → NDC → pixels
- Ce qui est loin paraît **plus petit** : le cube a enfin de la profondeur
- Touche **O** : la projection orthographique, pour comparer

</v-clicks>

</div>

::right::

<div>
<ZoomImage src="/ressources/img/0d-projection.png" alt="Les deux cubes en perspective au-dessus d'une grille qui fuit vers l'horizon, trois matrices affichées en haut" class="w-full object-contain" />
</div>

<!--
Le cube A tourne de nouveau avec la souris, la caméra se déplace au
clavier comme en 0C. Comparer l'image avec celle de 0C : même caméra, mais
la grille fuit vers l'horizon.
Cette étape ne fait que dessiner. Le suivi du sommet, ses coordonnées dans
chaque repère, viendra en 0E, une fois la projection en place.
-->

---
layout: default
breadcrumb: 1 — Le pipeline à la main / Étape 0D
---

# Mise en place

```cpp
// ofApp.h
class ofApp : public ofBaseApp {
public:
	// ... setup, update, draw (inchangés depuis 0C)
	void keyPressed(int key) override;

private:
	void dessinerCube(glm::mat4 model, glm::mat4 view, glm::mat4 projection,
		ofColor couleur);
	void dessinerGrille(glm::mat4 view, glm::mat4 projection);
	// ... afficherMatrice (inchangée depuis 0B)

	// ... camAngle, camHauteur, camDistance (inchangés depuis 0C)
	bool ortho = false;
};
```

<div class="mt-2 text-sm">

<v-clicks>

- `dessinerCube` et `dessinerGrille` reçoivent la `projection`
- `ortho` retient la projection choisie : perspective au départ
- Dans `ofApp.cpp`, `versEcranNaif` disparaît, remplacée par `projeter`

</v-clicks>

</div>

<!--
update(), setup(), formater et afficherMatrice ne changent pas.
Tous les paramètres sont des copies, comme dans Code et pixels : une
glm::mat4, c'est seize float, la copie ne se voit pas.
-->

---
layout: split
breadcrumb: 1 — Le pipeline à la main / Étape 0D
---

# `PointEcran` — trois résultats en un

<div class="mt-4 text-sm">

<v-clicks>

- Projeter un point donne **trois** réponses : son `x` et son `y` à l'écran, et s'il est **visible**
- Une fonction ne renvoie qu'une valeur : on range les trois dans une `struct`, comme la `Move` du cours 08
- `pixel` porte `x` et `y`, `visible` dit si le point est devant la caméra

</v-clicks>

</div>

::right::

```cpp
// Le resultat de la projection d'un point : sa position a l'ecran,
// et s'il est visible (false s'il est derriere la camera).
struct PointEcran {
	glm::vec2 pixel;
	bool visible;
};
```

<!--
À placer en haut d'ofApp.cpp, sous les constantes.
C'est la règle de Code et pixels : la fonction calcule et renvoie,
l'appelant se sert du résultat. Pas de paramètre que la fonction
remplirait à la place de l'appelant.
-->

---
layout: default
breadcrumb: 1 — Le pipeline à la main / Étape 0D
---

# `projeter` — vue → pixels

```cpp {1-4|6-8|10-11|13-16|all}
static PointEcran projeter(glm::vec4 vue, glm::mat4 projection) {
	PointEcran resultat;
	resultat.pixel = glm::vec2(0, 0);
	resultat.visible = false;

	if (vue.z > -0.1f) {   // la caméra regarde vers -Z : devant elle, z < 0
		return resultat;
	}

	glm::vec4 clip = projection * vue;          // 1. projection
	glm::vec3 ndc = glm::vec3(clip) / clip.w;   // 2. division par w

	resultat.pixel.x = (ndc.x + 1.0f) * 0.5f * ofGetWidth();    // 3. viewport
	resultat.pixel.y = (1.0f - ndc.y) * 0.5f * ofGetHeight();   //    (Y inversé)
	resultat.visible = true;
	return resultat;
}
```

<div class="mt-2 text-sm">

- Le résultat part **invisible** ; un point derrière la caméra repart tel quel
- **Projection** : vue → clip, `w` vaut la distance à la caméra. **Division par w** : la perspective naît **ici**
- **Viewport** : de [−1, 1] aux pixels de la fenêtre ; le point est visible

</div>

<!--
Sous PointEcran : elle remplace versEcranNaif, qu'on peut supprimer.
Le test sur vue.z : un point derrière la caméra n'est pas dessiné. Un vrai
GPU couperait le segment au bord du champ de vision (le clipping) ; ici on
ignore simplement le segment.
On remplit les deux champs dès le début : sinon, pour un point invisible,
pixel contiendrait n'importe quoi.
-->

---
layout: default
breadcrumb: 1 — Le pipeline à la main / Étape 0D
clicks: 3
---

# Pourquoi diviser par w

<div class="mt-2 mx-auto" style="max-width: 42rem">
<SchemaPerspective :steps="$clicks" />
</div>

<!--
Vue de côté. Deux poteaux de même hauteur ; le second est deux fois plus
loin, son image sur l'écran est deux fois plus petite (Thalès, pour ceux
qui s'en souviennent). Après la projection, w vaut la distance du point à
la caméra : diviser par w, c'est exactement ce rétrécissement.
-->

---
layout: default
breadcrumb: 1 — Le pipeline à la main / Étape 0D
---

# `draw()` (1/3) — MODEL et VIEW

```cpp {1-3|5-11|13-17|all}
void ofApp::draw() {
	float largeur = ofGetWidth();
	float hauteur = ofGetHeight();

	float angleY = ofMap(ofGetMouseX(), 0, largeur, -180, 180);
	float angleX = ofMap(ofGetMouseY(), 0, hauteur, -180, 180);

	glm::mat4 modelA(1.0f);
	modelA = glm::translate(modelA, glm::vec3(-2, 0, 0));
	modelA = glm::rotate(modelA, glm::radians(angleY), glm::vec3(0, 1, 0));
	modelA = glm::rotate(modelA, glm::radians(angleX), glm::vec3(1, 0, 0));

	// ... modelB (inchangé depuis 0B)

	float a = glm::radians(camAngle);
	glm::vec3 cameraPos(sin(a) * camDistance, camHauteur, cos(a) * camDistance);
	glm::mat4 view = glm::lookAt(cameraPos, glm::vec3(0, 0, 0), glm::vec3(0, 1, 0));
```

<div class="mt-2 text-sm">

- `largeur` et `hauteur` : lues une fois, elles servent aussi à la projection
- Le cube A retrouve ses **rotations à la souris**, comme en 0B
- VIEW : le calcul de 0C, écrit sur une ligne

</div>

<!--
Rien de nouveau dans cette diapo : on réassemble MODEL (0B) et VIEW (0C).
-->

---
layout: default
breadcrumb: 1 — Le pipeline à la main / Étape 0D
---

# `draw()` (2/3) — perspective ou orthographique

```cpp
	glm::mat4 projection;
	if (ortho) {
		float demiL = largeur / 2.0f / ECHELLE;
		float demiH = hauteur / 2.0f / ECHELLE;
		projection = glm::ortho(-demiL, demiL, -demiH, demiH, 0.1f, 100.0f);
	} else {
		projection = glm::perspective(
			glm::radians(45.0f),   // champ de vision vertical
			largeur / hauteur,     // ratio de l'écran
			0.1f, 100.0f           // plans proche et lointain
		);
	}
```

<div class="mt-3 text-sm">

<v-clicks>

- En orthographique, `w` vaut toujours 1 : pas de perspective
- Avec ces bornes, on retrouve l'affichage de 0C : on faisait de l'orthographique sans le savoir
- En perspective, W / S changent enfin l'image

</v-clicks>

</div>

<!--
Les bornes de l'ortho : la moitié de l'écran en pixels divisée par ECHELLE,
soit les unités visibles de chaque côté du centre. C'est pour elle que
ECHELLE reste à 50.
Orthographique : plans d'architecte, vues de côté des logiciels 3D, jeux en
vue isométrique.
-->

---
layout: default
breadcrumb: 1 — Le pipeline à la main / Étape 0D
clicks: 2
---

# Deux façons de projeter

<div class="mt-4 mx-auto" style="max-width: 44rem">
<SchemaVolumes :steps="$clicks" />
</div>

<!--
Le volume visible : une pyramide tronquée en perspective (le « frustum »,
entre le plan proche et le plan lointain), une boîte en orthographique.
En orthographique les rayons sont parallèles, w vaut 1, la distance ne
change pas la taille.
-->

---
layout: split
breadcrumb: 1 — Le pipeline à la main / Étape 0D
---

# `keyPressed` — la touche O

<div class="mt-4 text-sm">

<v-clicks>

- `keyPressed` est appelée **une fois** par appui, contrairement à `ofGetKeyPressed` qui reste vrai tant qu'on appuie
- `ortho = !ortho` : le `!` inverse le booléen, un appui bascule, le suivant revient
- En orthographique, la grille ne fuit plus : c'est l'image de 0C

</v-clicks>

</div>

```cpp
void ofApp::keyPressed(int key) {
	if (key == 'o' || key == 'O') {
		ortho = !ortho;
	}
}
```

::right::

<div>
<ZoomImage src="/ressources/img/0d-ortho.png" alt="La même scène en projection orthographique : la grille garde des lignes parallèles" class="w-full object-contain" />
</div>

<!--
Comparer avec l'image d'ouverture de 0D : même caméra, même souris, seule
la projection change. Avec ofGetKeyPressed dans update, la projection
basculerait à chaque frame tant que la touche est enfoncée.
-->

---
layout: default
breadcrumb: 1 — Le pipeline à la main / Étape 0D
---

# `dessinerCube` — tout le trajet

```cpp {1-9|11-19|all}
void ofApp::dessinerCube(glm::mat4 model, glm::mat4 view, glm::mat4 projection,
	ofColor couleur) {

	PointEcran ecran[8];
	for (int i = 0; i < 8; i++) {
		glm::vec4 monde = model * glm::vec4(SOMMETS[i], 1.0f);  // objet -> monde
		glm::vec4 vue = view * monde;                           // monde -> vue
		ecran[i] = projeter(vue, projection);                   // vue -> pixels
	}

	ofSetColor(couleur);
	ofSetLineWidth(2);
	for (int i = 0; i < 12; i++) {
		PointEcran a = ecran[ARETES[i][0]];
		PointEcran b = ecran[ARETES[i][1]];
		if (a.visible && b.visible) {
			ofDrawLine(a.pixel.x, a.pixel.y, b.pixel.x, b.pixel.y);
		}
	}
}
```

<div class="mt-2 text-sm">

- `ecran[8]` : un tableau de `PointEcran`, un par sommet, rempli par `projeter`
- Une arête n'est dessinée que si **ses deux bouts** sont visibles (`&&` : « et »)

</div>

<!--
Le cube ne passe jamais derrière la caméra : ofClamp la garde à 5 unités
au moins de l'origine. Pour voir le test à l'œuvre, caméra basse et proche
(flèche bas, W) : des lignes de la grille disparaissent d'un coup quand un
de leurs bouts passe derrière la caméra. C'est ce que le clipping du GPU
fait proprement.
-->

---
layout: default
breadcrumb: 1 — Le pipeline à la main / Étape 0D
---

# `dessinerGrille` — le sol, projeté

```cpp
void ofApp::dessinerGrille(glm::mat4 view, glm::mat4 projection) {
	ofSetColor(70);
	ofSetLineWidth(1);
	for (int i = -5; i <= 5; i++) {
		PointEcran a = projeter(view * glm::vec4(i, -1.5f, -5, 1), projection);
		PointEcran b = projeter(view * glm::vec4(i, -1.5f,  5, 1), projection);
		if (a.visible && b.visible) {
			ofDrawLine(a.pixel.x, a.pixel.y, b.pixel.x, b.pixel.y);
		}

		PointEcran c = projeter(view * glm::vec4(-5, -1.5f, i, 1), projection);
		PointEcran d = projeter(view * glm::vec4( 5, -1.5f, i, 1), projection);
		if (c.visible && d.visible) {
			ofDrawLine(c.pixel.x, c.pixel.y, d.pixel.x, d.pixel.y);
		}
	}
}
```

<div class="mt-2 text-sm">

<v-clicks>

- Les mêmes lignes qu'en 0C, mais chaque bout passe par `projeter`
- Une ligne n'est tracée que si ses deux bouts sont devant la caméra

</v-clicks>

</div>

<!--
La structure de 0C ne bouge pas (a, b pour une direction, c, d pour
l'autre) : seul le type change, glm::vec2 devient PointEcran.
-->

---
layout: default
breadcrumb: 1 — Le pipeline à la main / Étape 0D
---

# `draw()` (3/3) — dessiner, afficher

```cpp {1-3|5-10|12-15|all}
	dessinerGrille(view, projection);
	dessinerCube(modelA, view, projection, ofColor(255));
	dessinerCube(modelB, view, projection, ofColor(100, 180, 255));

	ofSetColor(200);
	ofDrawBitmapString(std::string("ETAPE 0D - Projection : ")
		+ (ortho ? "ORTHOGRAPHIQUE" : "PERSPECTIVE"), 20, 20);
	afficherMatrice("MODEL (cube A)", modelA, 20, 44);
	afficherMatrice("VIEW", view, 290, 44);
	afficherMatrice("PROJECTION", projection, 560, 44);

	ofSetColor(150);
	ofDrawBitmapString("Souris : cube A   Fleches : camera   W/S : distance   O : ortho",
		20, hauteur - 12);
}
```

<div class="mt-2 text-sm">

- La grille d'abord, les deux cubes par-dessus
- `std::string(...)` : on ne peut pas coller deux textes entre guillemets avec `+` sans en faire d'abord une `std::string`
- Les **trois matrices** côte à côte, en haut de l'écran

</div>

<p class="ndp-credit">📄 <a href="/ressources/cube_0d_projection/ofApp.h" download>ofApp.h</a> · <a href="/ressources/cube_0d_projection/ofApp.cpp" download>ofApp.cpp</a></p>

<!--
ortho ? "ORTHOGRAPHIQUE" : "PERSPECTIVE" : le même ? : que pour le décalage
des étiquettes en 0A.
L'image est complète. Reste à regarder ce qui se passe dans les calculs,
sommet par sommet : c'est l'étape 0E.
-->

---
layout: split
breadcrumb: 1 — Le pipeline à la main / Étape 0E
---

# Étape 0E — Le trajet d'un sommet

L'image de 0D, et les coordonnées d'un sommet dans
chaque repère.

<div class="mt-4 text-sm">

<v-clicks>

- Le dessin ne change pas : on **ajoute** un affichage, sans toucher au reste
- Le sommet 3 du cube A, cerclé de jaune, suivi de l'objet jusqu'au pixel
- Une ligne par repère : objet, monde, vue, clip, NDC, pixel

</v-clicks>

</div>

::right::

<div>
<ZoomImage src="/ressources/img/0e-trajet.png" alt="La scène de 0D, un sommet du cube A cerclé de jaune, et en bas à gauche ses coordonnées dans les six repères" class="w-full object-contain" />
</div>

<!--
Même scène, même caméra que 0D. Seul ajout : le cercle jaune et les
lignes en bas à gauche. C'est la carte du trajet du début du module, avec
les vrais nombres.
-->

---
layout: default
breadcrumb: 1 — Le pipeline à la main / Étape 0E
---

# Mise en place

```cpp
// ofApp.h, sous afficherMatrice
	void afficherTrajet(glm::mat4 model, glm::mat4 view, glm::mat4 projection,
		float x, float y);

// ofApp.cpp, sous ECHELLE
constexpr int SOMMET_SUIVI = 3;   // le sommet dont on affiche le trajet

// ofApp.cpp, sous formater(float)
static std::string formater(glm::vec4 v) {
	return "(" + formater(v.x) + " " + formater(v.y) + " "
		+ formater(v.z) + " " + formater(v.w) + ")";
}
```

<div class="mt-2 text-sm">

<v-clicks>

- `SOMMET_SUIVI` et la version `glm::vec4` de `formater` reviennent de 0B
- `afficherTrajet` reçoit les trois matrices : elle refait le trajet pour un seul sommet

</v-clicks>

</div>

<!--
Deux fonctions formater : même nom, paramètres différents. C++ choisit
celle qui correspond au type passé (la surcharge, cours 06 quater).
-->

---
layout: default
breadcrumb: 1 — Le pipeline à la main / Étape 0E
---

# `afficherTrajet` (1/2) — calculer, entourer

```cpp {1-11|13-19|all}
void ofApp::afficherTrajet(glm::mat4 model, glm::mat4 view, glm::mat4 projection,
	float x, float y) {

	// Le calcul de dessinerCube, pour un seul sommet,
	// en gardant le resultat de chaque etape
	glm::vec4 objet(SOMMETS[SOMMET_SUIVI], 1.0f);
	glm::vec4 monde = model * objet;
	glm::vec4 vue = view * monde;
	glm::vec4 clip = projection * vue;
	glm::vec4 ndc = clip / clip.w;
	PointEcran ecran = projeter(vue, projection);

	// Un cercle jaune autour du sommet, a l'ecran
	if (ecran.visible) {
		ofSetColor(255, 200, 0);
		ofNoFill();
		ofDrawCircle(ecran.pixel.x, ecran.pixel.y, 8);
		ofFill();
	}
```

<div class="mt-2 text-sm">

- Une variable **par repère** : on garde chaque résultat intermédiaire pour l'afficher
- Le cercle jaune se place avec le `PointEcran` de `projeter`, comme les arêtes

</div>

<!--
Faire lire les lignes 6 à 11 : c'est la carte du trajet d'un sommet, dans
l'ordre. dessinerCube fait le même calcul pour les huit sommets, sans rien
garder.
-->

---
layout: default
breadcrumb: 1 — Le pipeline à la main / Étape 0E
---

# `afficherTrajet` (2/2) — une ligne par repère

```cpp
	// Ses coordonnees dans chaque repere
	ofSetColor(255, 200, 0);
	ofDrawBitmapString("Trajet du sommet " + ofToString(SOMMET_SUIVI) + " du cube A",
		x, y);
	ofSetColor(200);
	ofDrawBitmapString("objet              " + formater(objet), x, y + 14);
	ofDrawBitmapString("monde  = M * objet " + formater(monde), x, y + 28);
	ofDrawBitmapString("vue    = V * monde " + formater(vue), x, y + 42);
	ofDrawBitmapString("clip   = P * vue   " + formater(clip), x, y + 56);
	ofDrawBitmapString("NDC    = clip / w  " + formater(ndc), x, y + 70);
	if (ecran.visible) {
		std::string pixel = "(" + ofToString(ecran.pixel.x, 0) + ", "
			+ ofToString(ecran.pixel.y, 0) + ")";
		ofDrawBitmapString("pixel              " + pixel, x, y + 84);
	} else {
		ofDrawBitmapString("pixel              (derriere la camera)", x, y + 84);
	}
}
```

<div class="mt-2 text-sm">

<v-clicks>

- En perspective, le `w` de clip n'est plus 1 : c'est lui qui divise
- En orthographique (touche O), il reste à 1

</v-clicks>

</div>

<!--
ofToString(valeur, 0) : zéro chiffre après la virgule, un pixel est entier.
Le texte du pixel est préparé dans une std::string, pour garder des lignes courtes.
-->

---
layout: default
breadcrumb: 1 — Le pipeline à la main / Étape 0E
---

# `draw()` — une ligne de plus

```cpp {1-2|6|all}
	ofDrawBitmapString(std::string("ETAPE 0E - Trajet d'un sommet : ")
		+ (ortho ? "ORTHOGRAPHIQUE" : "PERSPECTIVE"), 20, 20);
	afficherMatrice("MODEL (cube A)", modelA, 20, 44);
	afficherMatrice("VIEW", view, 290, 44);
	afficherMatrice("PROJECTION", projection, 560, 44);
	afficherTrajet(modelA, view, projection, 20, hauteur - 112);
```

<div class="mt-3 text-sm">

- Le titre change de nom d'étape
- `afficherTrajet` après les cubes : le cercle jaune se dessine **par-dessus**
- `hauteur - 112` : sept lignes de 14 pixels, au-dessus du rappel des touches

</div>

<!--
Le reste de draw() est celui de 0D, sans aucun changement : MODEL, VIEW,
PROJECTION, le dessin.
-->

---
layout: default
breadcrumb: 1 — Le pipeline à la main / Étape 0E
---

# Relire la carte

<div class="mx-auto" style="max-width: 36rem">
<SchemaPipeline />
</div>

<div class="mt-3 text-sm">

<v-clicks>

- `w` vaut 1 en objet, en monde et en vue
- En clip, `w` vaut la distance devant la caméra (le `z` de la vue, sans le signe moins)
- En NDC, `w` revient à 1, et `x`, `y` tombent entre −1 et 1 ; le pixel, c'est la position du cercle jaune

</v-clicks>

</div>

<p class="ndp-credit">📄 <a href="/ressources/cube_0e_trajet/ofApp.h" download>ofApp.h</a> · <a href="/ressources/cube_0e_trajet/ofApp.cpp" download>ofApp.cpp</a></p>

<!--
Le programme affiche les trois matrices et le trajet complet du sommet 3 :
c'est le moment de relire la carte du début, flèche par flèche, sur l'écran.
Faire éloigner la caméra (S) : le w de clip grandit, les NDC rétrécissent
vers 0, le cube rapetisse. C'est la division par w, en direct.
-->
