# Cours V2 — Le vaisseau

> **Avant** : cours V1 ; bloc 1, étape 0B (`ofMap`, l'ordre des transformations) ; bloc 2, étape 1C (triangles, sommets dupliqués) ; Code et pixels, cours 05 (la souris).
> **Comment travailler** : tu pars de ton programme du cours V1, dans `ofApp.h` et `ofApp.cpp`. `vaisseau_2_vaisseau/ofApp.h` / `ofApp.cpp` : la référence téléchargeable de l'état final.

Un vaisseau en triangles entre dans le tunnel d'étoiles. Il suit la souris, mais en douceur : il glisse vers elle et ralentit en arrivant, en penchant dans les virages. Trois idées nouvelles : un mesh **sans indices**, l'**interpolation** `glm::mix`, et `ofPushMatrix` / `ofPopMatrix` pour isoler une transformation.

![Vaisseau bleu clair en triangles, incliné, en bas à droite du champ d'étoiles](../img/v2-vaisseau.png)

Sur l'image, la souris est restée en bas à droite : le vaisseau y est arrivé et penche vers la droite.

## 1. Étape 1 — de la place pour le vaisseau

Dans `ofApp.h`, la partie `private` devient :

```cpp
private:
	void dessinerEtoiles();
	void dessinerVaisseau();

	ofCamera camera;
	std::vector<glm::vec3> etoiles;
	ofMesh meshEtoiles;
	int frame = 0;

	// Vaisseau
	glm::vec3 vaisseauPos{0, 0, 0};
	ofMesh meshCorps;
	ofMesh meshAiles;
};
```

Et dans `ofApp.cpp`, juste sous `#include "ofApp.h"` :

```cpp
constexpr float ZONE_DEPLACEMENT = 8.0f;
```

Trois variables partagées : `vaisseauPos`, où est le vaisseau (à l'origine au départ), et deux meshes, parce que le corps et les ailes auront deux couleurs. Une fonction de dessin de plus, `dessinerVaisseau()`, qu'on écrira à l'étape 3 : déclarée sans être appelée, elle ne gêne personne.

`ZONE_DEPLACEMENT` dit jusqu'où le vaisseau peut aller : de −8 à 8 en x comme en y. `constexpr` déclare une **constante connue à la compilation** — un cousin du `const` du cours 06 quater. Par convention, son nom est en majuscules, et tous les réglages du jeu iront là, en haut du fichier : on les retrouve d'un coup d'œil.

Le programme tourne comme au cours V1 : rien n'utilise encore ces déclarations.

> **Essaie** : écris `ZONE_DEPLACEMENT = 10;` dans `setup()` et lis le message du compilateur. Puis efface la ligne.

## 2. Étape 2 — le modèle : des triangles en liste

Toujours dans `ofApp.cpp`, sous `ZONE_DEPLACEMENT` et avant `setup()` :

```cpp
// =============================================
// DONNEES DU VAISSEAU
// =============================================
// La pointe est orientee vers Z negatif (vers le fond).
// Y est vers le haut.

static const std::vector<glm::vec3> VAISSEAU_CORPS = {
	// Dessous
	{ 0.0f,  0.0f, -1.5f}, {-0.5f, -0.2f,  0.5f}, { 0.5f, -0.2f,  0.5f},
	// Flanc gauche
	{ 0.0f,  0.0f, -1.5f}, {-0.5f, -0.2f,  0.5f}, { 0.0f,  0.3f,  0.5f},
	// Flanc droit
	{ 0.0f,  0.0f, -1.5f}, { 0.5f, -0.2f,  0.5f}, { 0.0f,  0.3f,  0.5f},
	// Base arriere
	{-0.5f, -0.2f,  0.5f}, { 0.5f, -0.2f,  0.5f}, { 0.0f,  0.3f,  0.5f},
};

static const std::vector<glm::vec3> VAISSEAU_AILES = {
	// Aile gauche
	{-0.5f, -0.2f,  0.5f}, {-1.5f, -0.3f,  0.7f}, {-0.3f, -0.2f, -0.3f},
	// Aile droite
	{ 0.5f, -0.2f,  0.5f}, { 1.5f, -0.3f,  0.7f}, { 0.3f, -0.2f, -0.3f},
};

// Construit un mesh de triangles a partir d'une liste de sommets.
// Sans indices : les sommets sont lus 3 par 3.
static ofMesh creerMeshTriangles(const std::vector<glm::vec3>& sommets) {
	ofMesh mesh;
	mesh.setMode(OF_PRIMITIVE_TRIANGLES);
	for (const glm::vec3& s : sommets) {
		mesh.addVertex(s);
	}
	return mesh;
}
```

Le modèle est écrit à la main : **une ligne = un triangle = trois sommets**. La pointe est vers −Z, le fond du tunnel ; Y est vers le haut. Le corps est une pyramide à quatre faces (dessous, deux flancs, base arrière) ; chaque aile, un triangle plat.

Regarde la pointe `{ 0.0f, 0.0f, -1.5f}` : elle est recopiée dans trois triangles. Il n'y a pas d'indices ici, contrairement au cube de 1C : chaque triangle porte ses trois sommets, quitte à répéter ceux qu'il partage avec ses voisins. Pour une douzaine de triangles, c'est plus simple à lire.

`static const` : deux listes constantes, propres à ce fichier. `creerMeshTriangles` est une simple fonction du fichier, hors de la classe — elle n'a besoin d'aucune variable d'`ofApp`. Une liste de sommets en entrée, un mesh en sortie : on l'écrit une fois, elle servira pour le corps et pour les ailes. `OF_PRIMITIVE_TRIANGLES` : le GPU lit les sommets **3 par 3**, un triangle à chaque fois. Le paramètre est passé par **référence constante** (`const &`) : la fonction lit la liste sans la recopier.

> **Essaie** : sur une feuille, dessine le vaisseau vu de dessus, en ne gardant que le x et le z de chaque sommet. Où est la pointe ? Jusqu'où vont les ailes ?

## 3. Étape 3 — fabriquer les meshes et dessiner

Remplace `setup()` :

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

Remplace `draw()` :

```cpp
void ofApp::draw() {
	ofEnableDepthTest();

	// La camera suit legerement le vaisseau
	camera.setPosition(vaisseauPos.x * 0.3f, vaisseauPos.y * 0.3f + 2.0f, 12.0f);
	camera.lookAt(glm::vec3(0, 0, -20));

	camera.begin();
	dessinerEtoiles();
	dessinerVaisseau();
	camera.end();

	ofDisableDepthTest();
}
```

Ajoute `dessinerVaisseau()` :

```cpp
void ofApp::dessinerVaisseau() {
	// ofPushMatrix sauvegarde la transformation courante.
	// Tout ce qu'on fait jusqu'a ofPopMatrix n'affecte
	// pas le reste de la scene.
	ofPushMatrix();
	ofTranslate(vaisseauPos);

	// Incliner le vaisseau quand il se deplace lateralement
	ofRotateDeg(-vaisseauPos.x * 3.0f, 0, 0, 1);

	ofSetLineWidth(1.5f);

	ofSetColor(179, 204, 255);
	meshCorps.drawFaces();
	ofSetColor(102, 153, 255);
	meshCorps.drawWireframe();  // les aretes des triangles

	ofSetColor(102, 153, 255);
	meshAiles.drawFaces();

	ofPopMatrix();
}
```

Et dans `dessinerEtoiles()`, supprime la ligne `z -= 100.0f;` et remplace l'appel à `addVertex` par :

```cpp
		meshEtoiles.addVertex(glm::vec3(e.x, e.y, z - 100.0f));
```

Le résultat est le même : le `- 100` est simplement fait dans l'appel. La référence en profite pour resserrer `dessinerEtoiles()` (commentaires et lignes vides retirés) : ce n'est pas à recopier.

Lance : le vaisseau est au milieu du tunnel, vu d'un peu au-dessus et derrière, et le curseur a disparu — `ofHideCursor()`, le vaisseau va le remplacer. Il ne bouge pas encore.

Dans `setup()`, `creerMeshTriangles` est appelée deux fois : deux meshes. La boucle des étoiles tient sur moins de lignes, c'est le même code. Surtout, `camera.setPosition` et `camera.lookAt` ont **quitté** `setup()` : ils sont maintenant dans `draw()`, parce que la caméra va bouger à chaque frame (étape 5).

Dans `dessinerVaisseau()`, chaque mesh est dessiné avec sa couleur. Sans lumière, les faces sont d'une couleur unie et le vaisseau ne serait qu'une silhouette plate : ce sont les **arêtes** (`drawWireframe`), d'un bleu plus soutenu, qui donnent la forme. `ofSetLineWidth(1.5f)` épaissit ces arêtes.

> **Essaie** : mets `meshCorps.drawWireframe();` en commentaire. Puis rétablis-le et mets `meshCorps.drawFaces();` en commentaire.

## 4. Étape 4 — suivre la souris en douceur

Remplace `update()` :

```cpp
void ofApp::update() {
	frame++;

	// --- Deplacer le vaisseau vers la souris ---
	// Convertir pixels ecran -> coordonnees 3D.
	// Attention : Y ecran va vers le BAS, Y 3D va vers le HAUT.
	// D'ou l'inversion des bornes pour Y.
	float cibleX = ofMap(ofGetMouseX(), 0, ofGetWidth(), -ZONE_DEPLACEMENT, ZONE_DEPLACEMENT);
	float cibleY = ofMap(ofGetMouseY(), 0, ofGetHeight(), ZONE_DEPLACEMENT, -ZONE_DEPLACEMENT);
	glm::vec3 cible(cibleX, cibleY, 0);

	// Interpolation : on fait 8 % du chemin a chaque frame
	// -> mouvement fluide qui ralentit en arrivant
	vaisseauPos = glm::mix(vaisseauPos, cible, 0.08f);
}
```

Le vaisseau suit la souris. D'abord, on calcule où il **voudrait** être : la `cible`. `ofMap` (étape 0B) convertit les pixels de l'écran en coordonnées 3D : de 0 à la largeur de la fenêtre → de −8 à 8. Pour Y, les bornes sont inversées : à l'écran Y va vers le **bas**, en 3D vers le **haut**. Souris en haut de la fenêtre, cible en y = 8.

Ensuite, on ne téléporte pas le vaisseau sur la cible : on le fait **glisser** vers elle. `glm::mix(a, b, t)` est l'**interpolation** : elle vaut `a + (b - a) * t`. Avec `t = 0.08`, le vaisseau parcourt 8 % de la distance qui reste, à chaque frame. Loin de la cible, 8 % c'est un grand pas ; tout près, un tout petit : le mouvement ralentit en arrivant, tout seul.

`glm::vec3` se manipule comme un nombre : `a + b`, `a - b`, `a * 2.0f`. glm fournit aussi `glm::length(v)`, la longueur d'un vecteur, et `glm::distance(a, b)`, la distance entre deux points — elle servira au cours V4.

Comme le tunnel, ces 8 % sont **par frame** : sur une machine plus lente, le vaisseau serait plus paresseux.

> **Essaie** : remplace `0.08f` par `0.5f` (nerveux), puis par `0.01f` (paresseux). Puis par `1.0f` : que fait `glm::mix` dans ce cas ?

## 5. Étape 5 — pencher, et la caméra qui suit

Reviens sur deux morceaux de l'étape 3. Dans `dessinerVaisseau()` :

```cpp
	ofPushMatrix();
	ofTranslate(vaisseauPos);

	// Incliner le vaisseau quand il se deplace lateralement
	ofRotateDeg(-vaisseauPos.x * 3.0f, 0, 0, 1);
```

`ofTranslate` place le vaisseau à sa position. `ofRotateDeg(angle, 0, 0, 1)` le fait tourner autour de l'axe Z, celui qui va de la pointe vers l'arrière : le vaisseau **penche**. L'angle vaut 3 degrés par unité de x, avec le signe opposé à x : au milieu, il est à plat ; vers la droite, l'angle devient négatif et le vaisseau penche à droite, comme un avion qui vire.

L'**ordre** compte, c'est l'étape 0B : `ofTranslate` **puis** `ofRotateDeg`, et le vaisseau tourne sur lui-même, là où il est. Dans l'autre ordre, il tournerait autour de l'origine du monde.

`ofPushMatrix()` sauvegarde la transformation courante, `ofPopMatrix()` la restaure. Tout ce qui est entre les deux — déplacer, tourner — ne touche que le vaisseau. Sans eux, tout ce qui serait dessiné après le vaisseau — les tirs du cours V3, par exemple — serait déplacé et tourné avec lui.

Dans `draw()` :

```cpp
	camera.setPosition(vaisseauPos.x * 0.3f, vaisseauPos.y * 0.3f + 2.0f, 12.0f);
	camera.lookAt(glm::vec3(0, 0, -20));
```

La caméra se déplace de 30 % de la position du vaisseau (plus 2 en hauteur, comme au cours V1), mais regarde toujours le même point du fond. Quand le vaisseau part à droite, la caméra le suit un peu, et on voit le décor pivoter légèrement : un effet de suivi qui donne du mouvement à la scène.

> **Essaie** : inverse `ofTranslate` et `ofRotateDeg`, et regarde le vaisseau tourner autour de l'origine. Puis remets-les dans l'ordre et retire les deux `* 0.3f` de la caméra : que voit-on ?

## Exercices

1. **Lire avant de lancer** — le vaisseau est en x = 0 et la souris tout à droite de la fenêtre. Quelle est la cible en x ? Où est le vaisseau après une frame ? Après deux ? Atteint-il un jour exactement la cible ? Et quelle cible donne la souris dans le coin en haut à gauche ?

2. **La dérive** — ajoute au vaisseau un aileron vertical sur le dos : une troisième liste `VAISSEAU_DERIVE` d'un seul triangle, dans le plan x = 0, qui part par exemple du sommet arrière du dos `{ 0.0f, 0.3f, 0.5f}`. Un troisième mesh, une troisième couleur.

3. **Le tangage** — le vaisseau penche à droite et à gauche ; fais-lui aussi lever le nez quand il monte et piquer quand il descend : une seconde rotation, autour de l'axe X, qui dépend de `vaisseauPos.y`. Quel signe faut-il ?

4. **Au clavier** *(plus costaud)* — remplace la souris par les flèches. La cible devient une variable partagée (un `glm::vec3` dans le `.h`) ; `keyPressed` la déplace d'un pas à chaque appui (`OF_KEY_LEFT`, `OF_KEY_RIGHT`, `OF_KEY_UP`, `OF_KEY_DOWN`), sans sortir de la zone (`ofClamp`, cours 10). N'oublie pas de déclarer `keyPressed` dans le `.h` : une fonction marquée `override` doit aussi avoir un corps dans le `.cpp`.

## Ce qu'il faut retenir

- Un modèle simple s'écrit à la main : une liste de sommets lus 3 par 3, sans indices, les sommets partagés recopiés.
- Une fonction du fichier (`creerMeshTriangles`) transforme n'importe quelle liste en mesh : on l'écrit une fois.
- `constexpr` : une constante connue à la compilation, en majuscules, en haut du fichier.
- `ofMap` convertit les pixels en coordonnées 3D ; Y écran vers le bas, Y 3D vers le haut.
- `glm::mix(a, b, t)` = `a + (b - a) * t` : un pourcentage du chemin restant à chaque frame, un mouvement qui ralentit en arrivant.
- `ofPushMatrix` / `ofPopMatrix` isolent une transformation ; `ofTranslate` puis `ofRotateDeg` : l'objet tourne sur lui-même.
- Sans lumière, les arêtes (`drawWireframe`) donnent la forme.
