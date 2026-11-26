# Cours 1D — L'éclairage

> **Avant** : cours 1C (faces, attributs de sommet, sommets dupliqués) ; *Code et pixels*, cours 06 (vitesse et delta time).
> **Comment travailler** : tu pars du programme de 1C, dans `ofApp.h` et `ofApp.cpp`. `cube_1d_eclairage/ofApp.h` / `ofApp.cpp` : la référence téléchargeable de l'état final.

Le cube de 1C a des couleurs, mais pas de volume : chaque face est d'une teinte unie, quel que soit l'angle sous lequel on la voit. Sans lumière, un objet 3D paraît **plat**. Il faut deux choses : savoir où **regarde** chaque face — sa **normale** — et une **lumière**, dont on déduit la luminosité de chaque face. En prime, un clic maintenu fait tourner le cube tout seul.

![Le cube éclairé : dessus et droite clairs, face avant sombre](../img/1d-eclairage.png)

L'image est reconstituée, avec un éclairage approché d'une teinte par face ; le vrai programme dégrade légèrement chaque face. La souris est à la même position que sur l'image de 1C : compare les deux. La face avant, tournée vers le bas et la gauche, tourne le dos à la lumière.

## 1. Étape 1 — une normale par face

Dans `ofApp.cpp`, entre `FACES` et `COULEURS_FACES` (inchangés depuis 1C) :

```cpp
// Une normale par face, perpendiculaire et vers l'exterieur
static const glm::vec3 NORMALES[6] = {
	{ 0,  0,  1},  // avant
	{ 0,  0, -1},  // arriere
	{ 1,  0,  0},  // droite
	{-1,  0,  0},  // gauche
	{ 0,  1,  0},  // haut
	{ 0, -1,  0},  // bas
};
```

Dans `setup()`, la boucle intérieure des faces gagne une ligne :

```cpp
		for (int i = 0; i < 4; i++) {
			faces.addVertex(SOMMETS[FACES[f][i]]);
			faces.addColor(COULEURS_FACES[f]);
			faces.addNormal(NORMALES[f]);  // NOUVEAU
		}
```

Rien ne change à l'écran : sans lumière, les normales ne servent à rien. Elles sont prêtes pour l'étape 2.

**La normale** d'une face est un vecteur perpendiculaire à la face, de longueur 1, qui pointe vers l'**extérieur** du cube. Elle dit dans quelle direction la face regarde. La face avant regarde vers +Z, vers la caméra : `(0, 0, 1)`. La face du haut regarde vers le haut : `(0, 1, 0)`.

**`NORMALES[f]` va avec la face `f`** : même ordre que `FACES` et `COULEURS_FACES`.

**La normale est un attribut de sommet**, comme la couleur : `addNormal` la donne au sommet qu'on vient d'ajouter. Un coin du cube a donc trois normales différentes selon la face à laquelle il appartient : encore une raison de dupliquer les sommets. Chaque sommet de `faces` porte maintenant trois attributs : une position, une couleur, une normale.

> **Essaie** : sans regarder le tableau, trouve la normale de la face droite, puis de la face du bas. Vérifie sur le dessin : les quatre coins de la face droite, `{1, 5, 7, 3}`, ont tous x = 1.

## 2. Étape 2 — la lumière

Dans `ofApp.h`, sous `ofCamera camera;` :

```cpp
	ofLight lumiere;
```

À la fin de `setup()`, après les deux meshes :

```cpp
	// --- Lumiere ---
	lumiere.setPointLight();
	lumiere.setPosition(4, 6, 8);

	// Couleur principale de la lumiere (blanc)
	lumiere.setDiffuseColor(ofFloatColor(1.0f, 1.0f, 1.0f));

	// Lumiere ambiante faible : les faces a l'ombre
	// ne sont pas completement noires
	lumiere.setAmbientColor(ofFloatColor(0.2f, 0.2f, 0.2f));

	// Pas de reflet brillant, pour rester simple
	lumiere.setSpecularColor(ofFloatColor(0.0f, 0.0f, 0.0f));
```

Dans `draw()`, la lumière encadre les faces, et `dessinerAxes` passe **après** elles. Voici `draw()` complet :

```cpp
void ofApp::draw() {
	ofEnableDepthTest();
	camera.begin();

	float angleY = ofMap(ofGetMouseX(), 0, ofGetWidth(), -180, 180);
	float angleX = ofMap(ofGetMouseY(), 0, ofGetHeight(), -180, 180);
	ofRotateDeg(angleY, 0, 1, 0);
	ofRotateDeg(angleX, 1, 0, 0);

	// --- Faces eclairees ---
	ofEnableLighting();
	lumiere.enable();
	faces.draw();
	lumiere.disable();
	ofDisableLighting();

	// --- Axes et aretes sans eclairage (couleurs pures) ---
	dessinerAxes(3.0f);

	ofSetColor(255);
	ofSetLineWidth(2);
	ofPushMatrix();
	ofScale(1.002f, 1.002f, 1.002f);  // evite le z-fighting
	aretes.draw();
	ofPopMatrix();

	camera.end();
	ofDisableDepthTest();
}
```

Fais tourner le cube à la souris : les faces s'éclairent et s'assombrissent selon leur orientation. Le cube a du volume.

**`ofLight` est un objet**, comme la caméra : un membre de la classe, réglé dans `setup()`, utilisé dans `draw()`.

- `setPointLight()` en fait une lumière **ponctuelle** : une ampoule, qui éclaire dans toutes les directions depuis un point. `setPosition(4, 6, 8)` la place en haut, à droite et devant le cube, assez loin pour l'éclairer presque comme le soleil. (`ofLight` sait aussi faire des lumières directionnelles, avec `setDirectional()`.)
- La couleur **diffuse**, blanche, est la lumière principale : celle qui éclaire une face d'autant plus qu'elle est tournée vers la lampe.
- La couleur **ambiante**, faible, éclaire tout de la même façon : les faces à l'ombre ne sont pas complètement noires.
- La couleur **spéculaire**, à zéro, supprime le reflet brillant, pour rester simple.

**La lumière n'agit qu'entre `enable()` et `disable()`**, et seulement si l'éclairage est allumé (`ofEnableLighting` / `ofDisableLighting`). On n'y met que les faces : les axes et les arêtes, dessinés après, gardent des couleurs pures. C'est pour ça que `dessinerAxes` a changé de place par rapport à 1C. Avec le renderer par défaut, `ofEnableLighting` fait aussi servir la couleur de chaque sommet de couleur de matériau : chaque face garde sa teinte, plus ou moins éclairée.

**La lumière ne tourne pas avec le cube** : elle est placée une fois dans `setup()`, à un endroit fixe de la scène. Quand le cube tourne, ses faces passent tour à tour vers la lampe et dos à elle.

**Comment la carte graphique décide-t-elle ?** Elle compare, pour chaque sommet, la normale et la direction de la lumière. Une face qui regarde droit vers la lampe reçoit toute la lumière diffuse ; une face de biais, moins ; une face qui lui tourne le dos, rien que l'ambiante. Pour les curieux : la luminosité vient du **produit scalaire** entre la normale et la direction de la lumière, c'est-à-dire du cosinus de l'angle entre les deux (le cosinus du cours 13 de *Code et pixels*).

> **Essaie** : place la lumière en `(-4, 6, 8)`, puis en `(0, -6, 0)`. Quelles faces s'éclairent ? Puis mets l'ambiante à zéro : à quoi ressemblent les faces à l'ombre ?

## 3. Étape 3 — la rotation automatique

Voici `ofApp.h` complet : `update()` revient, avec un angle qui avance tout seul.

```cpp
#pragma once
#include "ofMain.h"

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

Dans `ofApp.cpp`, la fonction `update()`, entre `setup()` et `draw()` :

```cpp
void ofApp::update() {
	// Clic maintenu : rotation automatique
	if (ofGetMousePressed()) {
		angleAuto += 1.0f;
	}
}
```

Dans `draw()`, juste après `camera.begin();`, ce bloc **remplace** les quatre lignes de rotation à la souris :

```cpp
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

Maintiens le bouton de la souris enfoncé : le cube tourne tout seul sur deux axes, et la lumière glisse sur ses faces. Relâche : il revient à l'angle donné par la souris.

**`ofGetMousePressed()`** vaut `true` tant qu'un bouton de la souris est enfoncé. Dans `update()`, il fait avancer `angleAuto` ; dans `draw()`, il choisit la rotation : automatique ou à la souris.

**Deux axes, deux vitesses** : autour de Y, `angleAuto` ; autour de X, `angleAuto * 0.7f`. Les deux rotations ne se recalent pas au même rythme, et le cube montre toutes ses faces.

**`angleAuto` gagne 1 degré par frame**, et non par seconde. C'est contraire à la règle de *Code et pixels* (cours 06) : une vitesse s'exprime en unités par seconde et se multiplie par le delta time. Ici, sur une machine qui affiche moins de frames par seconde, le cube tourne moins vite. Le code du module compte en frames ; l'exercice 4 le corrige.

> **Essaie** : passe le `0.7f` à `1.0f`, puis à `0.0f`. Puis double la vitesse dans `update()`.

## Exercices

1. **Lire avant de lancer** — `setup()` demande 60 frames par seconde. Si la machine tient ce rythme, combien de temps le cube met-il à faire un tour complet autour de Y, bouton enfoncé ? Et sur une machine qui n'affiche que 30 frames par seconde ? Vérifie la première réponse avec `ofSetFrameRate(30)`, puis remets 60.

2. **La lampe colorée** — rends la lumière diffuse orange (`ofFloatColor(1.0f, 0.5f, 0.0f)`). Que devient la face avant, bleue, quand elle est tournée vers la lampe ? Et la face du haut, orange ? Explique avec les composantes : la lumière et la couleur de la face se **multiplient**.

3. **La normale à l'envers** — inverse la normale de la face du haut : `{ 0, -1, 0}`. Fais tourner le cube : quand la face du haut s'éclaire-t-elle maintenant ? Qu'est-ce que ça dit du rôle de la normale ?

4. **Le delta time** *(plus costaud)* — réécris `update()` pour que la vitesse ne dépende plus de la machine : une variable `vitesse` en **degrés par seconde**, multipliée par `ofGetLastFrameTime()` (cours 06). Quelle valeur de `vitesse` donne la même rotation qu'avant, à 60 frames par seconde ? Teste avec `ofSetFrameRate(30)` : le cube doit tourner à la même allure.

## Ce qu'il faut retenir

- Sans lumière, un objet 3D paraît plat ; la luminosité d'une face dépend de l'angle entre sa **normale** et la direction de la lumière.
- La **normale** : un vecteur perpendiculaire à la face, de longueur 1, vers l'extérieur ; c'est un **attribut de sommet** (`addNormal`), une raison de plus de dupliquer les sommets.
- `ofLight` : `setPointLight`, `setPosition`, et trois couleurs — **diffuse** (la principale), **ambiante** (l'ombre n'est pas noire), **spéculaire** (le reflet).
- La lumière n'agit qu'entre `ofEnableLighting()` + `lumiere.enable()` et `lumiere.disable()` + `ofDisableLighting()` ; ce qui est dessiné hors de ce bloc garde ses couleurs pures.
- `ofGetMousePressed()` : vrai tant que le bouton est enfoncé.
- `angleAuto += 1.0f` est une vitesse **par frame** : elle dépend de la machine ; le delta time la rend indépendante.
