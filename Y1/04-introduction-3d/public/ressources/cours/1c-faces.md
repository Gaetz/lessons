# Cours 1C — Les faces : des triangles

> **Avant** : cours 1B (`ofMesh`, sommets et indices) ; *Code et pixels*, cours 13 (`ofPushMatrix` / `ofPopMatrix`).
> **Comment travailler** : tu pars du programme de 1B, dans `ofApp.h` et `ofApp.cpp`. `cube_1c_faces/ofApp.h` / `ofApp.cpp` : la référence téléchargeable de l'état final.

Le fil de fer de 1B est ambigu : on voit à travers. Il faut des **faces**. Or la carte graphique ne sait remplir qu'une seule forme : le **triangle**. Un carré, c'est deux triangles. Six faces colorées, les arêtes blanches par-dessus, et le Z-buffer de 1A qui cache enfin quelque chose : l'arrière du cube, et la partie des axes qui est à l'intérieur.

![Cube aux faces bleue, verte et orange, arêtes blanches, axes qui sortent des faces](../img/1c-faces.png)

## 1. Étape 1 — les faces et leurs couleurs

Dans `ofApp.cpp`, entre `SOMMETS` et `ARETES` (tous deux inchangés depuis 1B), ajoute deux tableaux :

```cpp
// Chaque face : 4 indices, sens anti-horaire vu de l'exterieur
static const int FACES[6][4] = {
	{0, 1, 3, 2},  // avant  (Z+)
	{5, 4, 6, 7},  // arriere (Z-)
	{1, 5, 7, 3},  // droite  (X+)
	{4, 0, 2, 6},  // gauche  (X-)
	{2, 3, 7, 6},  // haut    (Y+)
	{4, 5, 1, 0},  // bas     (Y-)
};

static const ofFloatColor COULEURS_FACES[6] = {
	{0.3f, 0.6f, 1.0f},  // avant  - bleu
	{1.0f, 0.3f, 0.3f},  // arriere - rouge
	{0.3f, 1.0f, 0.3f},  // droite - vert
	{1.0f, 1.0f, 0.3f},  // gauche - jaune
	{1.0f, 0.5f, 0.0f},  // haut   - orange
	{0.7f, 0.3f, 1.0f},  // bas    - violet
};
```

Rien ne change à l'écran : comme en 1B, on pose d'abord les données.

**Une face, c'est quatre numéros de sommets**, comme une arête en était deux. La face avant relie 0, 1, 3, 2 : avant bas gauche, avant bas droit, avant haut droit, avant haut gauche. Reprends le dessin du cube et suis-les du doigt.

**L'ordre compte : anti-horaire, vu de l'extérieur.** Place-toi face à la face, à l'extérieur du cube, et suis les quatre numéros : ils tournent dans le sens inverse des aiguilles d'une montre. Ce sens, qu'on appelle en anglais le *winding order*, est la convention qui dit à la carte graphique « ceci est le devant de la face ». Pour la face arrière, `{5, 4, 6, 7}` semble tourner à l'envers sur le dessin : c'est qu'il faut la regarder **de derrière** le cube.

**`ofFloatColor`** décrit une couleur avec des composantes entre **0 et 1**, et non entre 0 et 255 comme `ofColor`. `{0.3f, 0.6f, 1.0f}` : un peu de rouge, plus de vert, le bleu au maximum. C'est l'habitude de la carte graphique, on la retrouvera dans les shaders de 1F. `COULEURS_FACES[f]` est la couleur de la face `FACES[f]` : les deux tableaux vont dans le même ordre.

> **Essaie** : vérifie le sens anti-horaire de la face du haut, `{2, 3, 7, 6}`, en la regardant d'au-dessus du cube. Puis celui de la face droite, `{1, 5, 7, 3}`, en la regardant depuis la droite.

## 2. Étape 2 — le mesh des faces

Dans `ofApp.h`, un second mesh, **avant** celui des arêtes :

```cpp
	ofCamera camera;
	ofMesh faces;   // 24 sommets colores, 36 indices
	ofMesh aretes;  // 8 sommets, 24 indices
```

Dans `setup()`, après les réglages de la caméra et **avant** le mesh des arêtes (inchangé depuis 1B) :

```cpp
	// --- Mesh des faces ---
	faces.setMode(OF_PRIMITIVE_TRIANGLES);
	for (int f = 0; f < 6; f++) {
		// Numero du premier sommet de cette face dans le mesh
		int base = faces.getNumVertices();

		// 4 sommets, tous de la couleur de la face
		for (int i = 0; i < 4; i++) {
			faces.addVertex(SOMMETS[FACES[f][i]]);
			faces.addColor(COULEURS_FACES[f]);
		}

		// Le quad a-b-c-d devient 2 triangles : a-b-c et a-c-d
		// (l'ordre anti-horaire est conserve)
		faces.addIndex(base + 0);
		faces.addIndex(base + 1);
		faces.addIndex(base + 2);

		faces.addIndex(base + 0);
		faces.addIndex(base + 2);
		faces.addIndex(base + 3);
	}
```

Le mesh est prêt ; on le dessine à l'étape 3.

**`OF_PRIMITIVE_TRIANGLES`** : les indices sont lus **trois par trois**, et chaque groupe de trois donne un triangle plein.

**Pour chaque face, quatre sommets, chacun avec la couleur de sa face.** `SOMMETS[FACES[f][i]]` se lit de l'intérieur vers l'extérieur : `FACES[f][i]` est le numéro du `i`-ème coin de la face `f`, et `SOMMETS[...]` sa position. `addColor` suit `addVertex` : le sommet qu'on vient d'ajouter reçoit cette couleur. Un sommet n'est plus seulement une position : c'est une position **et des attributs** — ici, une couleur.

**Pourquoi 24 sommets, et pas 8 ?** Le coin 3 appartient à trois faces : l'avant (bleue), la droite (verte), le haut (orange). Or un sommet n'a qu'**une** couleur. Il faut donc trois sommets au même endroit, un par face. Six faces × quatre sommets = 24 sommets. En 1B, l'indexation évitait de répéter les positions ; ici, on est obligé de les dupliquer. Cette duplication revient en 1D, avec les normales.

**`base`** est le numéro, dans le mesh, du premier sommet de la face en cours. Avant la première face, le mesh est vide : `base` vaut 0. Avant la deuxième, il contient déjà quatre sommets : `base` vaut 4. Puis 8, 12… Les indices `base + 0` à `base + 3` désignent toujours les quatre sommets qu'on vient d'ajouter.

**Le quad a-b-c-d devient deux triangles a-b-c et a-c-d.** Pour la face avant, a-b-c-d = 0-1-3-2 :

```
  2 --------- 3
  |         / |
  |  a-c-d /  |
  |      /    |
  |    /      |
  |  / a-b-c  |
  0 --------- 1
```

Le premier triangle va de 0 à 1 à 3, le second de 0 à 3 à 2 : les deux tournent dans le sens anti-horaire, comme le quad. Deux triangles × trois indices × six faces = 36 indices.

> **Essaie** : à la fin de `setup()`, affiche `faces.getNumVertices()` et `faces.getNumIndices()` dans la console (comme en 1B). Retrouve 24 et 36.

## 3. Étape 3 — dessiner les faces

Dans `draw()`, entre `dessinerAxes(3.0f);` et `ofSetColor(255);`, une ligne et son commentaire :

```cpp
	// ... (début de draw() : inchangé depuis 1A)
	dessinerAxes(3.0f);

	// Faces : le mesh a ses propres couleurs par sommet,
	// ofSetColor n'a donc pas d'effet sur lui.
	faces.draw();

	ofSetColor(255);
	ofSetLineWidth(2);
	aretes.draw();

	camera.end();
	ofDisableDepthTest();
}
```

Le cube est plein, coloré, et on ne voit plus que les faces tournées vers nous.

**Le mesh a ses couleurs** : chaque sommet porte la sienne, donc la couleur courante (`ofSetColor`) ne le concerne pas. C'est la différence avec les arêtes de 1B, qui n'en ont pas.

**Le Z-buffer travaille enfin.** On n'a rien écrit pour cacher les faces de derrière : pour chaque pixel, la carte graphique garde le point le plus proche, comme on l'a vu en 1A. Même chose pour les axes : ils sont dessinés **avant** les faces, et pourtant on ne voit que leur partie qui sort du cube.

**Mais les arêtes clignotent.** Fais tourner le cube : les arêtes blanches apparaissent et disparaissent par morceaux. Chaque arête est exactement à la même profondeur que le bord des faces qu'elle longe. Le Z-buffer doit dire laquelle des deux est devant, et selon les arrondis de calcul, il répond l'une ou l'autre, d'un pixel à l'autre et d'une frame à l'autre. Ce défaut a un nom : le **z-fighting**.

> **Essaie** : déplace `dessinerAxes(3.0f);` juste **après** `faces.draw();`. L'image change-t-elle ? Pourquoi l'ordre du dessin n'a-t-il pas d'importance avec un Z-buffer ? Remets l'ordre de départ.

## 4. Étape 4 — le remède au z-fighting

Encadre `aretes.draw();` de trois lignes. Voici la fin de `draw()` :

```cpp
	faces.draw();

	// Aretes : on les grossit tres legerement (0.2 %).
	// Sinon elles sont exactement a la meme profondeur que les
	// faces et "clignotent" (z-fighting : le Z-buffer n'arrive
	// pas a decider qui est devant).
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

Les arêtes ne clignotent plus.

**On agrandit les arêtes de 0,2 %** : `ofScale(1.002f, ...)` multiplie leurs coordonnées par 1,002. Les arêtes sortent d'un cheveu des faces : elles sont toujours un peu plus proches de la caméra que les faces qu'elles bordent, le Z-buffer n'hésite plus. L'écart est trop petit pour se voir.

**`ofPushMatrix` / `ofPopMatrix`** limitent l'`ofScale` aux arêtes, comme au cours 13 : `ofPushMatrix` mémorise la matrice MODEL courante, `ofPopMatrix` la restaure. `ofScale` est une matrice de plus, multipliée à la matrice courante, comme les `ofRotateDeg` de 1A.

> **Essaie** : remplace 1.002 par 1.1. Puis par 0.998 : les arêtes rentrent dans le cube, que voit-on ? Remets 1.002.

## Exercices

1. **Lire avant de lancer** — dans la boucle des faces, on remplace `faces.addColor(COULEURS_FACES[f]);` par `faces.addColor(COULEURS_FACES[i]);`. Quelles couleurs reçoivent les quatre sommets de la face avant ? Et ceux de la face du haut ? À ton avis, comment la carte graphique colore-t-elle les pixels **entre** des sommets de couleurs différentes ? Réponds, puis lance.

2. **La boîte ouverte** — ne construis pas la face du haut (une condition dans la boucle des faces). Fais tourner le cube pour regarder dedans. Combien de sommets et d'indices contient maintenant le mesh ?

3. **Le pavé** — comme en 1B, rends le cube deux fois plus long sur X en ne touchant **que** `SOMMETS`. Pourquoi les faces suivent-elles, elles aussi ?

4. **La pyramide pleine** *(plus costaud)* — un mesh `pyramide` en `OF_PRIMITIVE_TRIANGLES` : une base carrée en y = −1 et une pointe en `(0, 1, 0)`. Quatre faces triangulaires (trois sommets chacune) et la base (quatre sommets, deux triangles), chaque face de sa couleur. Fais d'abord le dessin numéroté, puis compte : combien de sommets, combien d'indices ? Respecte le sens anti-horaire vu de l'extérieur.

## Ce qu'il faut retenir

- La carte graphique ne remplit que des **triangles** : un carré = deux triangles, a-b-c et a-c-d.
- `OF_PRIMITIVE_TRIANGLES` : les indices sont lus trois par trois.
- Les sommets d'une face se donnent dans le sens **anti-horaire vu de l'extérieur** : c'est ce qui désigne le devant.
- Un sommet = une position + des **attributs** (`addColor`) ; un coin partagé par trois faces de couleurs différentes devient trois sommets : 24 sommets pour le cube, et pas 8.
- `ofFloatColor` : des composantes entre 0 et 1.
- Le Z-buffer cache ce qui est derrière, quel que soit l'ordre du dessin ; deux surfaces à la même profondeur se battent (**z-fighting**) : on en décale une d'un cheveu (`ofScale(1.002f, ...)`, encadré par `ofPushMatrix` / `ofPopMatrix`).
