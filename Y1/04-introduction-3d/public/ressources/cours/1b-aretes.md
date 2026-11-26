# Cours 1B — Les arêtes : `ofMesh`

> **Avant** : cours 1A (la caméra, les axes) ; étape 0A (les huit sommets du cube et leurs numéros).
> **Comment travailler** : tu pars du programme de 1A, dans `ofApp.h` et `ofApp.cpp`. `cube_1b_aretes/ofApp.h` / `ofApp.cpp` : la référence téléchargeable de l'état final.

À l'étape 0A, le cube était déjà là : huit sommets, douze arêtes, chacune désignée par les **numéros** de ses deux extrémités. On l'avait dessiné à la main, arête par arête. Cette fois, on range ces données dans un **`ofMesh`** : un tableau de sommets et un tableau d'indices, construits une fois et envoyés à la carte graphique. Résultat : un cube en fil de fer, traversé par les axes de 1A.

![Cube en fil de fer blanc traversé par les trois axes rouge, vert et bleu](../img/1b-aretes.png)

## 1. Étape 1 — les données du cube

En haut d'`ofApp.cpp`, juste sous `#include "ofApp.h"`, recopie le dessin du cube et les deux tableaux :

```cpp
//     6--------7        Y
//    /|       /|        |
//   2--------3 |        |
//   | |      | |        +--- X
//   | 4------|-5       /
//   |/       |/       Z
//   0--------1
//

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

// Les 12 aretes : paires (indice_debut, indice_fin)
static const int ARETES[12][2] = {
	// face avant
	{0, 1}, {1, 3}, {3, 2}, {2, 0},
	// face arriere
	{4, 5}, {5, 7}, {7, 6}, {6, 4},
	// liens avant-arriere
	{0, 4}, {1, 5}, {2, 6}, {3, 7},
};
```

Rien ne change à l'écran : ces données ne servent encore à rien. Ce sont celles de 0A.

**Les huit coins** sont numérotés de 0 à 7 : la face avant en z = 1 (0, 1, 2, 3), la face arrière en z = −1 (4, 5, 6, 7). Dans chaque groupe, bas gauche, bas droit, haut gauche, haut droit. Le dessin en commentaire porte ces numéros : on s'en sert jusqu'à la fin du bloc, garde-le sous les yeux.

**Une arête, c'est deux numéros**, pas deux positions. `{1, 3}` veut dire « du sommet 1 au sommet 3 ». Le tableau `ARETES[12][2]` a douze lignes de deux cases : `ARETES[i][0]` est le début de l'arête `i`, `ARETES[i][1]` sa fin.

**`static const`** : `const`, ces valeurs ne changeront jamais ; `static`, elles appartiennent à ce fichier seul. Ce sont des données fixes, écrites une fois en haut du fichier, en dehors de toute fonction.

> **Essaie** : sur le dessin, le sommet 3 touche trois arêtes. Retrouve-les dans `ARETES`. Combien de fois le numéro 3 apparaît-il dans le tableau ? Et la **position** du sommet 3, combien de fois est-elle écrite ?

## 2. Étape 2 — construire le mesh

Dans `ofApp.h`, sous `ofCamera camera;` :

```cpp
	ofMesh aretes;  // sommets + indices des 12 segments
```

Dans `ofApp.cpp`, à la fin de `setup()`, après les réglages de la caméra (inchangés depuis 1A) :

```cpp
	// --- Construction du mesh des aretes ---
	// On le construit UNE fois dans setup, pas a chaque frame.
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
```

Toujours rien de nouveau à l'écran : le mesh est prêt, mais on ne le dessine pas encore.

**Un `ofMesh`, c'est deux tableaux.** `addVertex` ajoute un sommet (une position 3D) au tableau des sommets ; le premier ajouté porte le numéro 0, le suivant 1, etc. `addIndex` ajoute un numéro au tableau des indices. Après les deux boucles, le mesh contient 8 sommets et 24 indices : 12 arêtes × 2 extrémités.

**`setMode` dit comment lire les indices.** Avec `OF_PRIMITIVE_LINES`, ils sont lus **deux par deux**, et chaque paire donne un segment : 0 et 1, puis 1 et 3, puis 3 et 2… Les douze arêtes de `ARETES`, dans l'ordre.

**C'est l'intérêt de l'indexation** : le sommet 3 sert à trois arêtes, mais sa position n'est stockée qu'**une fois**. Si on le déplace, les trois arêtes suivent.

**Une fois, dans `setup()`** : le cube ne change pas de forme, inutile de le reconstruire 60 fois par seconde. On le tournera avec des matrices, comme en 1A. Ce que fait `ofMesh` correspond à ce qu'OpenGL appelle un VBO (les sommets) et un IBO (les indices), réunis dans un VAO ; retiens juste que les données partent sur la carte graphique.

> **Essaie** : à la fin de `setup()`, affiche le contenu du mesh dans la console : `std::cout << aretes.getNumVertices() << " sommets, " << aretes.getNumIndices() << " indices" << std::endl;`. Tu dois lire 8 et 24.

## 3. Étape 3 — dessiner le mesh

Dans `draw()`, entre `dessinerAxes(3.0f);` et `camera.end();`, ajoute quatre lignes (et le commentaire). La fin de `draw()` devient :

```cpp
	// ... (début de draw() : inchangé depuis 1A)
	dessinerAxes(3.0f);

	// Le mesh n'a pas de couleurs par sommet :
	// il utilise la couleur courante (ofSetColor)
	ofSetColor(255);
	ofSetLineWidth(2);
	aretes.draw();

	camera.end();
	ofDisableDepthTest();
}
```

Le cube en fil de fer apparaît, traversé par les axes. `aretes.draw()` envoie tout le mesh d'un coup : douze segments en une ligne de code.

**La couleur** : nos sommets n'ont qu'une position, pas de couleur. Le mesh prend donc la **couleur courante**, celle du dernier `ofSetColor` — ici le blanc. Sans cette ligne, il serait bleu, la couleur laissée par `dessinerAxes`.

**Il est dessiné entre `camera.begin()` et `camera.end()`**, après les `ofRotateDeg` : il passe par MODEL, VIEW et PROJECTION, et tourne avec la souris comme les axes.

**On voit à travers.** Il n'y a pas encore de faces : les arêtes de derrière sont aussi visibles que celles de devant. Fais tourner le cube et fixe-le : ton œil hésite entre deux lectures, laquelle des deux faces carrées est devant ? Les faces de 1C lèveront l'ambiguïté.

> **Essaie** : passe le mode du mesh à `OF_PRIMITIVE_LINE_STRIP` : les indices ne sont plus lus deux par deux, chacun est relié au **précédent**. Des segments en trop apparaissent. Écris la suite des 24 indices sur papier et trouve lesquels. Remets `OF_PRIMITIVE_LINES`.

## Exercices

1. **Lire avant de lancer** — on supprime la dernière ligne de `ARETES` (les liens avant-arrière), on écrit `ARETES[8][2]` et la boucle des indices devient `i < 8`. Combien d'indices ? Que voit-on à l'écran ? Réponds, puis vérifie.

2. **Les diagonales** — ajoute les deux diagonales de la face avant. Quels numéros ? Pense à agrandir le tableau et à changer la borne de la boucle.

3. **Le pavé** — rends le cube deux fois plus long sur X, en ne modifiant **que** `SOMMETS`. Pourquoi les douze arêtes suivent-elles toutes seules ?

4. **La pyramide** *(plus costaud)* — un second mesh `pyramide` (déclaré dans le `.h`), en `OF_PRIMITIVE_LINES` : une base carrée de quatre sommets en y = −1, un sommet en haut en `(0, 1, 0)`, et les huit arêtes qui les relient. Fais un petit dessin numéroté avant d'écrire les tableaux, comme celui du cube. Dessine-la en orange, à la place du cube, puis à côté (un `ofTranslate` entre `ofPushMatrix` et `ofPopMatrix`).

## Ce qu'il faut retenir

- Une forme 3D = une liste de **sommets** ; une arête = **deux numéros** de sommets.
- `ofMesh` : un tableau de sommets (`addVertex`) et un tableau d'**indices** (`addIndex`), construit **une fois** dans `setup()`, dessiné à chaque frame par `draw()`.
- Indexer, c'est stocker chaque sommet une fois et le désigner autant de fois qu'il le faut.
- `OF_PRIMITIVE_LINES` : les indices sont lus deux par deux, un segment par paire.
- Un mesh sans couleurs par sommet prend la couleur courante (`ofSetColor`).
- Sans faces, on voit à travers : un fil de fer est ambigu.
