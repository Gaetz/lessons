# Cours 1F — MVP dans un shader

> **Avant** : cours 1D (le cube éclairé, la rotation automatique) ; étapes 0B à 0D (`glm::rotate`, `glm::lookAt`, `glm::perspective`).
> **Comment travailler** : tu pars du programme de 1D. Tu remplaces `main.cpp`, tu modifies `ofApp.h` et `ofApp.cpp`, et tu crées deux fichiers dans `bin/data/shaders/`. `cube_1f_shader/` : la référence téléchargeable de l'état final (`ofApp.h`, `ofApp.cpp`, `main.cpp`, et `data/shaders/cube.vert`, `cube.frag`).

Depuis 1A, `ofCamera` construit les matrices et la carte graphique fait le reste, sans qu'on voie comment. Dernière étape du bloc : on ouvre la boîte. Plus de caméra openFrameworks : les trois matrices MODEL, VIEW et PROJECTION sont calculées avec glm, comme en 0B-0D, puis envoyées à la carte graphique. Et c'est **elle** qui transforme chaque sommet, dans un petit programme qu'on écrit nous-mêmes : le **vertex shader**.

![Le cube coloré de 1C, lignes fines, et la formule gl_Position en haut à gauche](../img/1f-shader.png)

Les commentaires du code de référence parlent d'une étape 1E : elle n'existe pas, 1F suit directement 1D. Une différence se voit tout de suite : le cube perd son éclairage et retrouve les couleurs unies de 1C, parce qu'en OpenGL 3.3 il n'y a plus de pipeline fixe, et donc plus d'`ofLight`.

## 1. Étape 1 — demander OpenGL 3.3

Remplace tout le contenu de `main.cpp` :

```cpp
#include "ofMain.h"
#include "ofApp.h"

// main.cpp SPECIFIQUE a l'etape 1F.
// On demande OpenGL 3.3 (renderer programmable) :
// plus de pipeline fixe, tout passe par nos shaders.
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

Une seule ligne nouvelle par rapport au `main.cpp` commun : `settings.setGLVersion(3, 3);`. Ce `main.cpp` ne vaut que pour cette étape ; le bloc suivant revient au `main.cpp` commun.

**Pipeline fixe, pipeline programmable.** Depuis 1A, on utilisait le renderer par défaut d'openFrameworks, OpenGL 2.1 : la carte graphique savait déjà transformer les sommets avec les matrices qu'on lui donnait, et éclairer avec une `ofLight`, sans qu'on écrive une ligne pour elle. C'est le pipeline **fixe**. En OpenGL 3.3, le renderer est **programmable** : tout ce qui est dessiné passe par des **shaders**, de petits programmes qui tournent sur la carte graphique. On écrit soi-même ce qu'elle fait de chaque sommet et de chaque pixel. En échange, l'ancienne lumière toute faite disparaît.

Cette étape est un chantier : le programme ne retrouvera son état normal qu'à la fin de l'étape 4, quand la caméra et la lumière auront été remplacées. Recopie les quatre étapes, puis lance.

## 2. Étape 2 — les deux shaders

Dans le dossier de ton projet, ouvre `bin/data/`, crée un dossier `shaders`, et dedans deux fichiers texte. Le premier, `cube.vert` :

```glsl
#version 330

// Les 3 matrices, envoyees depuis le C++ (setUniformMatrix4f)
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

// Les attributs de chaque sommet, fournis par l'ofMesh.
// openFrameworks utilise ces noms par convention.
in vec4 position;
in vec4 color;

// Transmis au fragment shader
out vec4 vCouleur;

void main() {
	vCouleur = color;

	// On lit de droite a gauche : model, puis view, puis projection.
	// Le GPU fera ensuite lui-meme la division par w et le viewport.
	gl_Position = projection * view * model * position;
}
```

Le second, `cube.frag` :

```glsl
#version 330

// Couleur recue du vertex shader
// (interpolee entre les sommets du triangle)
in vec4 vCouleur;

// Couleur finale du pixel
out vec4 outputColor;

void main() {
	outputColor = vCouleur;
}
```

Vérifie les noms : l'extension doit être `.vert` et `.frag`, pas `.vert.txt` (Windows cache parfois les extensions).

Ces deux fichiers ne sont pas du C++ : c'est du **GLSL**, le langage des shaders d'OpenGL. La syntaxe ressemble au C++ (types, accolades, point-virgule, une fonction `main`), avec des types faits pour la 3D : `vec4` (quatre nombres), `mat4` (une matrice 4 × 4). `#version 330` annonce la version de GLSL qui va avec OpenGL 3.3. Ils ne sont pas compilés avec le projet : le programme les lit au lancement, depuis `bin/data/`.

**Le vertex shader (`cube.vert`) s'exécute une fois par sommet**, sur la carte graphique.

- `uniform` : une valeur envoyée par le C++, **la même pour tous les sommets** d'un dessin. Ici, les trois matrices.
- `in` : les attributs **du sommet** en cours, fournis par l'`ofMesh` — la position donnée par `addVertex`, la couleur donnée par `addColor`. openFrameworks les relie à ces noms-là par convention : `position` et `color`, exactement.
- `out` : ce que le vertex shader transmet à l'étape suivante. Ici, la couleur, rebaptisée `vCouleur`.
- `gl_Position` : le résultat obligatoire, la position du sommet après les trois matrices. Tout le bloc 1 tient dans cette ligne, qui se lit **de droite à gauche** : la position dans l'objet, puis MODEL (objet → monde), puis VIEW (monde → vue), puis PROJECTION.

**Le fragment shader (`cube.frag`) s'exécute une fois par pixel** de chaque triangle. Il reçoit `vCouleur` et écrit la couleur finale du pixel dans `outputColor`. La couleur qu'il reçoit est **interpolée** : pour un pixel situé entre les trois sommets d'un triangle, la carte graphique mélange leurs trois couleurs selon sa distance à chacun. Ici, ça ne se voit pas : les quatre sommets d'une face ont la même couleur.

**Entre les deux shaders, la carte graphique travaille seule** : la division par w et le viewport de 0D, le choix des pixels couverts par chaque triangle, et le Z-buffer de 1A.

```
  C++ (CPU)          vertex shader       automatique           fragment shader
  ---------          -------------       -----------           ---------------
  sommets      -->   1 fois par    -->   division par w   -->  1 fois par
  matrices           sommet :            viewport              pixel :
  (uniforms)         P * V * M * pos     pixels du triangle    sa couleur
                                         Z-buffer
```

Le vertex shader tourne une fois par sommet, le fragment shader une fois par pixel, et ces exécutions ont lieu **en parallèle** : c'est pour ça que la carte graphique est rapide.

> **Essaie** : relis `gl_Position = projection * view * model * position;` et retrouve, pour chaque matrice, l'étape du bloc 1 où on l'a calculée à la main.

## 3. Étape 3 — `ofApp.h` et `setup()`

Voici `ofApp.h` complet :

```cpp
#pragma once
#include "ofMain.h"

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

`camera`, `lumiere` et la déclaration de `dessinerAxes` **disparaissent** ; `shader` et `axes` arrivent.

Dans `ofApp.cpp` :

- **ajoute**, sous `#include "ofApp.h"`, la ligne `#include "glm/gtc/matrix_transform.hpp"` ;
- **supprime** le tableau `NORMALES` et toute la fonction `dessinerAxes` (en bas du fichier) ;
- garde `SOMMETS`, `FACES`, `COULEURS_FACES` et `ARETES` tels quels (le fichier de référence écrit `FACES` plus serré, les valeurs sont les mêmes) ;
- garde `update()` telle quelle, celle de 1D ;
- **remplace** tout `setup()` par :

```cpp
void ofApp::setup() {
	ofSetFrameRate(60);
	ofBackground(26, 26, 31);

	// Charge bin/data/shaders/cube.vert et cube.frag
	shader.load("shaders/cube.vert", "shaders/cube.frag");

	// --- Faces : 24 sommets colores, 36 indices (comme en 1C) ---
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

	// --- Aretes ---
	// Notre shader lit la couleur de chaque sommet :
	// il faut donc donner une couleur (blanche) a chaque sommet.
	aretes.setMode(OF_PRIMITIVE_LINES);
	for (int i = 0; i < 8; i++) {
		aretes.addVertex(SOMMETS[i]);
		aretes.addColor(ofFloatColor(1.0f, 1.0f, 1.0f));
	}
	for (int i = 0; i < 12; i++) {
		aretes.addIndex(ARETES[i][0]);
		aretes.addIndex(ARETES[i][1]);
	}

	// --- Axes : 3 segments colores ---
	axes.setMode(OF_PRIMITIVE_LINES);
	axes.addVertex(glm::vec3(0, 0, 0)); axes.addColor(ofFloatColor(1, 0, 0));
	axes.addVertex(glm::vec3(3, 0, 0)); axes.addColor(ofFloatColor(1, 0, 0));
	axes.addVertex(glm::vec3(0, 0, 0)); axes.addColor(ofFloatColor(0, 1, 0));
	axes.addVertex(glm::vec3(0, 3, 0)); axes.addColor(ofFloatColor(0, 1, 0));
	axes.addVertex(glm::vec3(0, 0, 0)); axes.addColor(ofFloatColor(0, 0, 1));
	axes.addVertex(glm::vec3(0, 0, 3)); axes.addColor(ofFloatColor(0, 0, 1));
}
```

Par rapport à 1D : les cinq réglages de la caméra et tout le bloc de la lumière ont disparu ; la ligne `addNormal` aussi ; trois choses sont nouvelles.

**L'`#include` de glm** donne accès à `glm::lookAt`, `glm::perspective`, `glm::rotate` et `glm::scale`, les fonctions de 0B-0D dont on se sert dans `draw()`.

**`shader.load`** lit les deux fichiers de l'étape 2 et les envoie à la carte graphique, qui les compile. Le chemin part de `bin/data/` : `"shaders/cube.vert"` désigne `bin/data/shaders/cube.vert`.

**Les arêtes reçoivent du blanc, sommet par sommet.** En 1B-1D, leur couleur venait d'`ofSetColor`, la couleur courante. Notre shader, lui, ne connaît que les attributs des sommets (`in vec4 color`) : un sommet sans couleur n'a rien à lui donner. D'où `addColor` pour chacun des huit sommets.

**Les axes deviennent un mesh.** `ofDrawLine` ne connaît pas nos matrices : il ne passe pas par notre shader. Les trois axes deviennent donc six sommets colorés, comme le cube. Ce mesh n'a **pas d'indices** : sans `addIndex`, les sommets sont lus dans l'ordre, deux par deux — 0 et 1 font l'axe X, 2 et 3 l'axe Y, 4 et 5 l'axe Z. Chaque ligne du code ajoute un sommet **et** sa couleur.

**Plus d'`ofSetLineWidth`** : en OpenGL 3.3, une épaisseur de ligne supérieure à 1 pixel n'est pas garantie. Les lignes sont fines, c'est normal.

> **Essaie** : sur papier, liste les six sommets du mesh `axes` avec leur couleur, et relie-les deux par deux. Retrouves-tu les trois segments de `dessinerAxes` ?

## 4. Étape 4 — `draw()` : les trois matrices, envoyées au GPU

Remplace tout `draw()` :

```cpp
void ofApp::draw() {
	float largeur = ofGetWidth();
	float hauteur = ofGetHeight();

	// =========================================
	// 1. MODEL : rotation de l'objet
	// =========================================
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

	// =========================================
	// 2. VIEW : la camera
	// =========================================
	glm::mat4 view = glm::lookAt(
		glm::vec3(0, 0, 6), glm::vec3(0, 0, 0), glm::vec3(0, 1, 0));

	// =========================================
	// 3. PROJECTION : perspective
	// =========================================
	glm::mat4 projection = glm::perspective(
		glm::radians(45.0f), largeur / hauteur, 0.1f, 50.0f);

	// =========================================
	// Envoi au GPU et dessin
	// =========================================
	ofEnableDepthTest();
	shader.begin();

	// Les 3 matrices sont envoyees SEPAREMENT.
	// La multiplication se fait dans le vertex shader.
	shader.setUniformMatrix4f("model", model);
	shader.setUniformMatrix4f("view", view);
	shader.setUniformMatrix4f("projection", projection);

	axes.draw();
	faces.draw();

	// Aretes legerement agrandies pour eviter le z-fighting.
	// Avant on faisait ofScale ; ici on modifie simplement
	// la matrice model : model * echelle.
	glm::mat4 modelAretes = glm::scale(model, glm::vec3(1.002f));
	shader.setUniformMatrix4f("model", modelAretes);
	aretes.draw();

	shader.end();
	ofDisableDepthTest();

	ofSetColor(200);
	ofDrawBitmapString("gl_Position = projection * view * model * position", 20, 30);
}
```

Lance : le cube coloré de 1C, au même endroit qu'en 1D, avec des lignes fines et la formule en haut à gauche. Il tourne à la souris, et tout seul quand le bouton est enfoncé. Si le cube n'apparaît pas, regarde la console : un shader introuvable ou mal écrit y est signalé. Vérifie d'abord l'emplacement et le nom des deux fichiers.

**MODEL.** `glm::mat4 model(1.0f)` crée la matrice **identité**, celle qui ne change rien. Les deux `glm::rotate` la multiplient par une rotation autour de Y, puis autour de X : ce sont les deux `ofRotateDeg` de 1D, dans le même ordre, et le calcul de 0B. glm compte en **radians** : `glm::radians` convertit les degrés. `update()` est celle de 1D, toujours en degrés **par frame**.

**VIEW et PROJECTION.** `glm::lookAt` : l'œil en z = 6, la cible à l'origine, le haut selon Y — le `setPosition` + `lookAt` de 1A. `glm::perspective` : 45 degrés, le rapport largeur / hauteur, near 0.1, far 50 — le `setFov` / `setNearClip` / `setFarClip` de 1A. C'est ce qu'`ofCamera` calculait pour nous, et ce qu'on avait calculé en 0C et 0D. Mêmes valeurs qu'en 1A : le cube apparaît au même endroit.

**L'envoi.** Entre `shader.begin()` et `shader.end()`, tout ce qui est dessiné passe par **nos** shaders. `setUniformMatrix4f("model", model)` envoie une matrice dans l'`uniform` du même nom. Les trois matrices partent **séparément** : la multiplication se fait sur la carte graphique, dans `gl_Position`. Attention, le nom entre guillemets doit être exactement celui de `cube.vert` : une faute de frappe, et la matrice n'arrive pas, sans aucune erreur de compilation.

**Les arêtes.** Fini `ofScale` : pour agrandir les arêtes de 0,2 % contre le z-fighting (1C), on multiplie **la matrice** : `glm::scale(model, ...)` donne `model` × échelle, comme `ofScale` multipliait la matrice courante. On renvoie cette matrice dans l'uniform `model` **avant** de dessiner les arêtes : un uniform garde sa valeur jusqu'au prochain envoi.

**Le texte.** Après `shader.end()`, on revient au dessin 2D d'openFrameworks : `ofDrawBitmapString` écrit la formule du vertex shader en `(20, 30)`.

> **Essaie** : dans `cube.frag`, remplace `outputColor = vCouleur;` par `outputColor = vec4(1.0, 1.0, 1.0, 1.0);`, puis relance **sans recompiler** : le shader est relu au lancement. Que reste-t-il du cube ? Remets la ligne d'origine.

## Exercices

1. **Lire avant de lancer** — dans `cube.vert`, on écrit `gl_Position = projection * view * position;` (on a oublié `model`). Que fait maintenant la souris ? Sous quel angle voit-on le cube ? Réponds, puis vérifie.

2. **Le dégradé** — dans `setup()`, donne une couleur **différente** à chacun des quatre sommets de la face avant (par exemple une condition sur `f` dans la boucle, et `COULEURS_FACES[i]` pour cette face-là). Regarde la face : c'est l'interpolation du fragment shader, enfin visible.

3. **Le fragment shader en noir et blanc** — dans `cube.frag`, calcule la moyenne des trois composantes de `vCouleur` (`vCouleur.r`, `vCouleur.g`, `vCouleur.b`) et écris-la dans les trois composantes de `outputColor` : `vec4(gris, gris, gris, 1.0)`. Le cube passe en niveaux de gris sans toucher au C++.

4. **Deux cubes** *(plus costaud)* — dessine un second cube à droite du premier : après `aretes.draw();` et avant `shader.end();`, calcule une autre matrice MODEL avec `glm::translate(glm::mat4(1.0f), glm::vec3(3, 0, 0))`, multipliée par `model` (dans quel ordre ? relis 0B), envoie-la dans l'uniform `model`, et redessine `faces`. Le second cube doit tourner sur lui-même, pas autour du premier.

## Ce qu'il faut retenir

- `settings.setGLVersion(3, 3)` : le renderer **programmable** ; plus de pipeline fixe, donc plus d'`ofLight` : tout passe par nos shaders.
- Le **vertex shader** tourne une fois par **sommet** : `gl_Position = projection * view * model * position`, à lire de droite à gauche.
- Le **fragment shader** tourne une fois par **pixel** : il reçoit la couleur **interpolée** entre les sommets du triangle.
- Entre les deux, la carte graphique fait seule la division par w, le viewport et le Z-buffer.
- Un **uniform** : la même valeur pour tous les sommets d'un dessin, envoyée par `shader.setUniformMatrix4f("nom", matrice)` — le nom doit correspondre exactement.
- Les attributs du mesh (`addVertex`, `addColor`) arrivent dans le shader sous les noms `position` et `color` ; sans `addColor`, pas de couleur.
- Une image 3D, c'est des sommets, des matrices et des triangles : tout le reste est construit dessus.
