# Cours 0D — La projection : de la vue aux pixels

> **Avant** : cours 0C (et 0B pour la souris) ; *Code et pixels*, cours 06 bis (`bool`, `&&`, `!`), 08 (une `struct` que la fonction renvoie), 11 (`keyPressed`), 16 (l'opérateur `? :`).
> **Comment travailler** : on part du programme de 0C, dans `ofApp.h` et `ofApp.cpp`, par versions successives. `cube_0d_projection/ofApp.h` / `cube_0d_projection/ofApp.cpp` : la référence téléchargeable de l'état final.

En 0C, la caméra pouvait s'approcher ou s'éloigner sans que rien ne change : notre affichage naïf oubliait `z`, donc la distance. Dans la réalité, ce qui est loin paraît **plus petit**. C'est le travail des trois dernières étapes du trajet d'un sommet, que cette étape range dans une seule fonction : la **projection**, la **division par w**, le **viewport**. Le trajet est alors complet :

```
objet --MODEL--> monde --VIEW--> vue --PROJECTION--> clip
clip --division par w--> NDC --viewport--> pixels
```

Les cubes ont enfin de la profondeur, la grille fuit vers l'horizon, et le programme affiche les trois matrices. La touche O bascule en projection **orthographique**, pour comparer. Cette étape s'occupe de l'**image** ; suivre un sommet repère par repère, avec ses vrais nombres, viendra en 0E.

![Les deux cubes en perspective au-dessus d'une grille qui fuit vers l'horizon, trois matrices affichées en haut](../img/0d-projection.png)

## 1. Étape 1 — la fonction `projeter`

Projeter un point donne **trois** réponses : son `x` et son `y` à l'écran, et s'il est **visible** (un point derrière la caméra ne l'est pas). Une fonction ne renvoie qu'une valeur : on range les trois dans une `struct`, comme la `Move` du cours 08. Dans `ofApp.cpp`, sous les constantes :

```cpp
// Le resultat de la projection d'un point : sa position a l'ecran,
// et s'il est visible (false s'il est derriere la camera).
struct PointEcran {
	glm::vec2 pixel;
	bool visible;
};
```

Juste dessous, sous `versEcranNaif` (on la garde encore un peu : elle disparaîtra à l'étape 2), la fonction qui fait les trois dernières étapes et renvoie un `PointEcran` :

```cpp
// Vue -> pixels.
// (Un vrai GPU couperait le segment au bord du champ de vision :
//  c'est le "clipping". Ici, on ignore simplement le segment.)
static PointEcran projeter(glm::vec4 vue, glm::mat4 projection) {
	PointEcran resultat;
	resultat.pixel = glm::vec2(0, 0);
	resultat.visible = false;

	// La camera regarde vers -Z : un point devant elle a z < 0
	if (vue.z > -0.1f) {
		return resultat;
	}

	// 1. Projection : vue -> clip
	glm::vec4 clip = projection * vue;

	// 2. Division par w : clip -> NDC
	glm::vec3 ndc = glm::vec3(clip) / clip.w;

	// 3. Viewport : NDC -> pixels (Y inverse)
	resultat.pixel.x = (ndc.x + 1.0f) * 0.5f * ofGetWidth();
	resultat.pixel.y = (1.0f - ndc.y) * 0.5f * ofGetHeight();
	resultat.visible = true;
	return resultat;
}
```

Rien ne change à l'écran : personne ne l'appelle encore. Elle prend un point dans l'espace **vue** (après MODEL et VIEW) et le conduit jusqu'au **pixel**, en trois temps :

1. **La projection** : `clip = projection * vue`. Une matrice de plus, la troisième. Le résultat est en coordonnées *clip* `(x, y, z, w)`, et cette fois **`w` ne vaut plus 1** : en perspective, il vaut la distance du point devant la caméra.
2. **La division par w** : on divise `x`, `y` et `z` par `w`. Plus un point est loin, plus `w` est grand, plus le résultat se rapproche de 0, c'est-à-dire du **centre** de l'écran. **La perspective naît ici.** Le résultat s'appelle les **NDC** (*normalized device coordinates*) : tout ce qui est visible tombe entre −1 et 1 sur chaque axe.
3. **Le viewport** : de [−1, 1] aux pixels de la fenêtre. `ndc.x + 1` va de 0 à 2, `* 0.5f` de 0 à 1, `* ofGetWidth()` de 0 à 800. Pour `y`, `1.0f - ndc.y` fait le retournement habituel : en NDC, `y` monte ; à l'écran, il descend.

**Pourquoi diviser par la distance ?** Vu de côté, deux poteaux de même hauteur, le second deux fois plus loin de l'œil que le premier :

```
                    |                  |
  oeil  ------------|------------------|------
                    |                  |
               distance d         distance 2d
```

Sur l'écran, l'image du second est **deux fois plus petite** : la taille apparente est divisée par la distance (Thalès, pour ceux qui s'en souviennent). Après la projection, `w` vaut cette distance : diviser par `w`, c'est exactement ce rétrécissement.

**Les points derrière la caméra.** La caméra regarde vers −Z : un point devant elle a un `z` négatif dans l'espace vue. Si `vue.z` est plus grand que −0,1, le point est derrière la caméra (ou collé à elle) : la fonction renvoie son résultat **invisible**, et l'appelant ne le dessinera pas. Une vraie carte graphique couperait le segment au bord du champ de vision (le *clipping*) ; ici, on se contente d'ignorer le segment.

**Le résultat, champ par champ.** `resultat` est rempli dès le début : position `(0, 0)`, invisible. Sans ces deux lignes, un point derrière la caméra repartirait avec un `pixel` au contenu imprévisible. Si le point est devant, la fin de la fonction écrit le vrai pixel et passe `visible` à `true`. C'est la règle de *Code et pixels* (cours 08) : la fonction **calcule et renvoie**, l'appelant se sert du résultat. Et les paramètres sont des **copies**, comme toujours : un `glm::vec4`, c'est quatre `float`, une `glm::mat4` seize ; la copie ne se voit pas.

> **Essaie** : sur papier, dans la fenêtre de 800 × 600. Un point dont les NDC valent `(0, 0)` : quel pixel ? Et `(1, 1)` ? Et `(-1, -1)` ?

## 2. Étape 2 — dessiner à travers `projeter`

Les deux fonctions de dessin reçoivent maintenant la matrice de projection. Le programme ne compilera de nouveau qu'à la **fin de l'étape 3**, quand `draw()` les appellera avec les bons paramètres.

Dans `ofApp.h`, remplace les déclarations de `dessinerCube` et `dessinerGrille` par :

```cpp
	void dessinerCube(glm::mat4 model, glm::mat4 view, glm::mat4 projection,
		ofColor couleur);
	void dessinerGrille(glm::mat4 view, glm::mat4 projection);
```

Dans `ofApp.cpp`, **supprime** `versEcranNaif`, que `projeter` remplace. (La référence change aussi le commentaire d'`ECHELLE`, `// pour la projection orthographique` : la valeur reste 50, on verra à l'étape 4 pourquoi elle sert encore.)

Remplace `dessinerCube` :

```cpp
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

Et `dessinerGrille` :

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

**`dessinerCube`** fait maintenant tout le trajet. `ecran` devient un tableau de **`PointEcran`** : pour chaque sommet, `projeter` renvoie à la fois le pixel et la visibilité. Une arête n'est dessinée que si **ses deux bouts** sont visibles : `&&`, « et » (cours 06 bis). Les deux bouts s'appellent de nouveau `a` et `b`, comme en 0B ; on lit leur position dans le champ `pixel`.

**`dessinerGrille`** : la même structure qu'en 0C (`a` et `b` pour une direction, `c` et `d` pour l'autre), mais chaque bout passe par `projeter`, et une ligne n'est tracée que si ses deux bouts sont devant la caméra. Seul le type change : `glm::vec2` devient `PointEcran`.

> **Essaie** : rien à lancer, le programme ne compile pas encore. Relis les deux fonctions et repère, dans chacune, les endroits où un segment peut ne **pas** être dessiné.

## 3. Étape 3 — la matrice PROJECTION

Dans `ofApp.h`, à la fin de la section `private`, sous les variables de la caméra :

```cpp
	bool ortho = false;
```

Elle retient la projection choisie ; on s'en sert vraiment à l'étape 4. Dans `ofApp.cpp`, remplace **tout** `draw()` :

```cpp
void ofApp::draw() {
	float largeur = ofGetWidth();
	float hauteur = ofGetHeight();

	// --- MODEL ---
	float angleY = ofMap(ofGetMouseX(), 0, largeur, -180, 180);
	float angleX = ofMap(ofGetMouseY(), 0, hauteur, -180, 180);

	glm::mat4 modelA(1.0f);
	modelA = glm::translate(modelA, glm::vec3(-2, 0, 0));
	modelA = glm::rotate(modelA, glm::radians(angleY), glm::vec3(0, 1, 0));
	modelA = glm::rotate(modelA, glm::radians(angleX), glm::vec3(1, 0, 0));

	glm::mat4 modelB(1.0f);
	modelB = glm::translate(modelB, glm::vec3(2.5f, 0, 0));
	modelB = glm::rotate(modelB, ofGetElapsedTimef(), glm::vec3(0, 1, 0));
	modelB = glm::scale(modelB, glm::vec3(0.5f));

	// --- VIEW ---
	float a = glm::radians(camAngle);
	glm::vec3 cameraPos(sin(a) * camDistance, camHauteur, cos(a) * camDistance);
	glm::mat4 view = glm::lookAt(cameraPos, glm::vec3(0, 0, 0), glm::vec3(0, 1, 0));

	// --- PROJECTION ---
	glm::mat4 projection;
	if (ortho) {
		// Bornes choisies pour retrouver l'affichage naif :
		// la moitie de l'ecran (en pixels) divisee par ECHELLE
		float demiL = largeur / 2.0f / ECHELLE;
		float demiH = hauteur / 2.0f / ECHELLE;
		projection = glm::ortho(-demiL, demiL, -demiH, demiH, 0.1f, 100.0f);
	} else {
		projection = glm::perspective(
			glm::radians(45.0f),   // champ de vision vertical
			largeur / hauteur,     // ratio de l'ecran
			0.1f, 100.0f           // plans proche et lointain
		);
	}

	// --- Dessin ---
	dessinerGrille(view, projection);
	dessinerCube(modelA, view, projection, ofColor(255));
	dessinerCube(modelB, view, projection, ofColor(100, 180, 255));

	// --- Informations ---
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

La perspective apparaît : les arêtes du fond sont plus courtes que celles de devant, la grille fuit vers l'horizon. Et **W / S changent enfin l'image** : en s'approchant, les cubes grossissent.

**Rien de neuf pour MODEL et VIEW** : on réassemble 0B et 0C. `largeur` et `hauteur` sont lues une fois au début, elles servent aussi à la projection. Le cube A retrouve ses **rotations à la souris**, comme en 0B (les deux lignes `angleY` / `angleX` et les deux `rotate` reviennent). VIEW, c'est le calcul de 0C écrit sur une ligne : tu peux garder ta version sur plusieurs lignes, c'est la même.

**La matrice de projection** est fabriquée par `glm::perspective`, avec quatre réglages :

- le **champ de vision vertical**, ici 45 degrés (converti en radians) : l'ouverture de l'objectif, de haut en bas ;
- le **ratio** de l'écran, largeur divisée par hauteur : sans lui, l'image serait étirée ;
- les **plans proche et lointain**, 0,1 et 100 : rien n'est censé être vu plus près que le premier ni plus loin que le second.

Le volume visible est une **pyramide tronquée** couchée, la pointe vers l'œil, coupée par les deux plans : on l'appelle le *frustum*. La branche `if (ortho)` est l'autre projection, celle de l'étape 4 : pour l'instant `ortho` vaut `false`, seule la branche `else` s'exécute. `glm::mat4 projection;` est déclarée avant le `if`, pour exister après.

**Les informations** : les **trois matrices** côte à côte en haut de l'écran, et le rappel des touches en bas. Pour le titre, `std::string("...")` est nécessaire : on ne peut pas coller avec `+` deux textes écrits entre guillemets, il faut d'abord en faire une `std::string`. `ortho ? "ORTHOGRAPHIQUE" : "PERSPECTIVE"` (cours 16) choisit le mot, comme le décalage des étiquettes en 0A.

> **Essaie** : W puis S, et compare avec 0C. Puis lis la **dernière ligne** de la matrice PROJECTION : `0 0 -1 0`. Multiplie-la par un point de la vue `(x, y, z, 1)` : que vaut le `w` de clip ? Pourquoi est-ce bien la distance devant la caméra ? Enfin, descends la caméra au ras du sol (flèche bas) et approche-toi au maximum (W) : des lignes de la grille disparaissent d'un coup. Un de leurs bouts est passé derrière la caméra.

## 4. Étape 4 — la projection orthographique

Dans `ofApp.h`, sous `draw()` dans la section `public` :

```cpp
	void keyPressed(int key) override;
```

Dans `ofApp.cpp`, entre `update()` et `draw()` :

```cpp
void ofApp::keyPressed(int key) {
	if (key == 'o' || key == 'O') {
		ortho = !ortho;
	}
}
```

La touche O bascule maintenant entre les deux projections ; le titre en haut à gauche dit laquelle est active.

![La même scène en projection orthographique : la grille garde des lignes parallèles](../img/0d-ortho.png)

- `keyPressed` (cours 11) est appelée **une fois** par appui, alors que `ofGetKeyPressed` reste vrai tant qu'on appuie. Avec `ofGetKeyPressed` dans `update()`, la projection basculerait à chaque frame tant que la touche est enfoncée.
- `ortho = !ortho` : le `!` inverse le booléen. Un appui bascule, le suivant revient.

**La projection orthographique** (`glm::ortho`, la branche `if` de l'étape 3) n'a pas de perspective : `w` y vaut **toujours 1**, la division par `w` ne change rien, et la distance n'a plus d'effet sur la taille. Le volume visible n'est plus une pyramide mais une **boîte** : les rayons sont parallèles.

Ses bornes ne sont pas choisies au hasard : la moitié de l'écran en pixels divisée par `ECHELLE`, soit le nombre d'unités visibles de chaque côté du centre. Avec elles, on retrouve **exactement** le calcul de 0C — 50 pixels par unité, l'origine de la vue au centre de la fenêtre, `z` sans effet — c'est-à-dire l'affichage naïf des étapes précédentes : on faisait de l'orthographique sans le savoir. C'est pour elle qu'`ECHELLE` reste à 50.

L'orthographique sert là où les distances doivent rester mesurables : plans d'architecte, vues de face, de dessus et de côté des logiciels 3D, jeux en vue isométrique.

> **Essaie** : sans bouger la souris ni la caméra, bascule avec O et compare : même caméra, seule la projection change. En orthographique, la grille ne fuit plus ; W et S n'ont de nouveau plus d'effet. Pourquoi ?

## Exercices

1. **Lire avant de lancer** — la caméra démarre à 8 unités de l'origine du monde, qu'elle regarde : dans l'espace vue, l'origine a donc `z = -8`. Avec la dernière ligne de PROJECTION, `0 0 -1 0`, que vaut son `w` de clip ? Et en orthographique, avec la dernière ligne de `glm::ortho` ? Tu pourras le vérifier en 0E, qui affiche le `w` d'un sommet.

2. **Le champ de vision** — passe le champ de vision de 45 à 90 degrés, puis à 20. Que deviennent les cubes, et la fuite de la grille ? Un grand champ, c'est un **grand-angle** ; un champ étroit, un **téléobjectif**. Cherche le réglage qui te paraît le plus naturel.

3. **Le plan lointain** — passe le plan lointain de 100 à 10, puis éloigne la caméra (S). Le cube est-il encore dessiné ? Au-delà du plan lointain, le `z` des NDC dépasse 1, et un vrai GPU ne dessinerait plus le point. Ajoute ce test à `projeter`, juste après le calcul des NDC : dans ce cas, le résultat repart **invisible**. Que voit-on maintenant en s'éloignant ?

4. **L'effet Vertigo** *(plus costaud)* — le *dolly zoom* du cinéma : la caméra recule pendant que l'objectif zoome, si bien que le sujet garde la même taille et que le décor, derrière, se déforme. Fais que le champ de vision dépende de `camDistance` : la hauteur visible à la distance `d` vaut `2 * d * tan(champ / 2)` ; garde-la constante, égale à sa valeur pour `d = 8` et un champ de 45 degrés, et tires-en le champ avec `atan`. Attention, `atan` renvoie des radians : pas de `glm::radians` sur le résultat. Puis tiens W et S.

## Ce qu'il faut retenir

- Le trajet complet d'un sommet : objet → **MODEL** → monde → **VIEW** → vue → **PROJECTION** → clip → **÷ w** → NDC → **viewport** → pixels.
- `glm::perspective(champ, ratio, proche, lointain)` : après elle, `w` vaut la distance devant la caméra.
- **La perspective naît de la division par w** : plus un point est loin, plus il se rapproche du centre.
- Les NDC vont de −1 à 1 ; le viewport les étire sur la fenêtre, en inversant `y`.
- `glm::ortho` : `w` reste à 1, pas de perspective, la distance ne change pas la taille. L'affichage naïf était déjà de l'orthographique.
- Un point derrière la caméra (`z` de vue ≥ 0) ne se projette pas : on ignore le segment ; le GPU, lui, le coupe (*clipping*).
- `keyPressed` : une fois par appui ; `ofGetKeyPressed` : tant qu'on appuie.
- Plusieurs résultats à rendre : une `struct` (`PointEcran`) que la fonction **renvoie**. Les paramètres, eux, restent des copies.

## Le code de l'étape

L'état final est dans [`cube_0d_projection/ofApp.h`](../cube_0d_projection/ofApp.h) et [`cube_0d_projection/ofApp.cpp`](../cube_0d_projection/ofApp.cpp) : la référence téléchargeable. `setup()`, `update()`, `formater` et `afficherMatrice` n'ont pas changé depuis 0C ; dans le `.h` de référence, les variables de la caméra ont simplement perdu leurs commentaires.
