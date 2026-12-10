# Cours 0D — La projection : de la vue aux pixels

> **Avant** : cours 0C (et 0B pour la souris et le sommet suivi) ; *Code et pixels*, cours 06 bis (`bool`, `&&`, `!`), 11 (`keyPressed`), 16 (l'opérateur `? :`).
> **Comment travailler** : on part du programme de 0C, dans `ofApp.h` et `ofApp.cpp`, par versions successives. `cube_0d_projection/ofApp.h` / `cube_0d_projection/ofApp.cpp` : la référence téléchargeable de l'état final.

En 0C, la caméra pouvait s'approcher ou s'éloigner sans que rien ne change : notre affichage naïf oubliait `z`, donc la distance. Dans la réalité, ce qui est loin paraît **plus petit**. C'est le travail des trois dernières étapes du trajet d'un sommet, que cette étape range dans une seule fonction : la **projection**, la **division par w**, le **viewport**. Le trajet est alors complet :

```
objet --MODEL--> monde --VIEW--> vue --PROJECTION--> clip
clip --division par w--> NDC --viewport--> pixels
```

Les cubes ont enfin de la profondeur, la grille fuit vers l'horizon, et le programme affiche les trois matrices et toutes les étapes du trajet d'un sommet. La touche O bascule en projection **orthographique**, pour comparer.

![Les deux cubes en perspective au-dessus d'une grille qui fuit vers l'horizon, trois matrices affichées en haut, le trajet d'un sommet en bas](../img/0d-projection.png)

## 1. Étape 1 — la fonction `projeter`

Dans `ofApp.cpp`, sous `versEcranNaif` (on la garde encore un peu : elle disparaîtra à l'étape 2), la fonction qui fait les trois dernières étapes :

```cpp
// Vue -> pixels. Renvoie false si le point est derriere la camera.
// (Un vrai GPU couperait le segment au bord du champ de vision :
//  c'est le "clipping". Ici, on ignore simplement le segment.)
static bool projeter(const glm::vec4& vue, const glm::mat4& projection, glm::vec2& pixel) {
	// La camera regarde vers -Z : un point devant elle a z < 0
	if (vue.z > -0.1f) {
		return false;
	}

	// 1. Projection : vue -> clip
	glm::vec4 clip = projection * vue;

	// 2. Division par w : clip -> NDC
	glm::vec3 ndc = glm::vec3(clip) / clip.w;

	// 3. Viewport : NDC -> pixels (Y inverse)
	pixel.x = (ndc.x + 1.0f) * 0.5f * ofGetWidth();
	pixel.y = (1.0f - ndc.y) * 0.5f * ofGetHeight();
	return true;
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

**Les points derrière la caméra.** La caméra regarde vers −Z : un point devant elle a un `z` négatif dans l'espace vue. Si `vue.z` est plus grand que −0,1, le point est derrière la caméra (ou collé à elle) : on renvoie `false` et l'appelant ne le dessinera pas. Une vraie carte graphique couperait le segment au bord du champ de vision (le *clipping*) ; ici, on se contente d'ignorer le segment.

**Deux sorties.** La fonction renvoie un `bool` (le point est-il visible ?) et remplit le pixel. `glm::vec2& pixel`, sans `const` : grâce au `&`, `pixel` n'est pas une copie mais la variable de l'appelant elle-même, et la fonction écrit **dedans**. Les paramètres de *Code et pixels* étaient des copies (cours 08) ; celui-ci est un moyen de rendre un deuxième résultat.

> **Essaie** : sur papier, dans la fenêtre de 800 × 600. Un point dont les NDC valent `(0, 0)` : quel pixel ? Et `(1, 1)` ? Et `(-1, -1)` ?

## 2. Étape 2 — dessiner à travers `projeter`

Les deux fonctions de dessin reçoivent maintenant la matrice de projection. Le programme ne compilera de nouveau qu'à la **fin de l'étape 3**, quand `draw()` les appellera avec les bons paramètres.

Dans `ofApp.h`, remplace les déclarations de `dessinerCube` et `dessinerGrille` par :

```cpp
	void dessinerCube(const glm::mat4& model, const glm::mat4& view,
		const glm::mat4& projection, const ofColor& couleur, bool suivreSommet);
	void dessinerGrille(const glm::mat4& view, const glm::mat4& projection);
```

Dans `ofApp.cpp` : **supprime** `versEcranNaif`, que `projeter` remplace, et remets le sommet suivi de 0B sous `ECHELLE` :

```cpp
constexpr int SOMMET_SUIVI = 3;
```

(La référence change aussi le commentaire d'`ECHELLE`, `// pour la projection orthographique` : la valeur reste 50, on verra à l'étape 4 pourquoi elle sert encore.)

Remplace `dessinerCube` :

```cpp
void ofApp::dessinerCube(const glm::mat4& model, const glm::mat4& view,
	const glm::mat4& projection, const ofColor& couleur, bool suivreSommet) {

	glm::vec2 ecran[8];
	bool visible[8];
	for (int i = 0; i < 8; i++) {
		glm::vec4 monde = model * glm::vec4(SOMMETS[i], 1.0f);  // objet -> monde
		glm::vec4 vue = view * monde;                           // monde -> vue
		visible[i] = projeter(vue, projection, ecran[i]);       // vue -> pixels
	}

	ofSetColor(couleur);
	ofSetLineWidth(2);
	for (int i = 0; i < 12; i++) {
		int ia = ARETES[i][0];
		int ib = ARETES[i][1];
		if (visible[ia] && visible[ib]) {
			ofDrawLine(ecran[ia].x, ecran[ia].y, ecran[ib].x, ecran[ib].y);
		}
	}

	// Cercle jaune sur le sommet suivi
	if (suivreSommet && visible[SOMMET_SUIVI]) {
		ofSetColor(255, 200, 0);
		ofNoFill();
		ofDrawCircle(ecran[SOMMET_SUIVI].x, ecran[SOMMET_SUIVI].y, 8);
		ofFill();
	}
}
```

Et `dessinerGrille` :

```cpp
void ofApp::dessinerGrille(const glm::mat4& view, const glm::mat4& projection) {
	ofSetColor(70);
	ofSetLineWidth(1);
	for (int i = -5; i <= 5; i++) {
		glm::vec2 a, b;
		if (projeter(view * glm::vec4(i, -1.5f, -5, 1), projection, a) &&
			projeter(view * glm::vec4(i, -1.5f,  5, 1), projection, b)) {
			ofDrawLine(a.x, a.y, b.x, b.y);
		}
		if (projeter(view * glm::vec4(-5, -1.5f, i, 1), projection, a) &&
			projeter(view * glm::vec4( 5, -1.5f, i, 1), projection, b)) {
			ofDrawLine(a.x, a.y, b.x, b.y);
		}
	}
}
```

**`dessinerCube`** fait maintenant tout le trajet. `projeter` remplace `versEcranNaif` : elle remplit `ecran[i]` **et** dit si le sommet est devant la caméra ; le tableau `visible[8]` garde cette réponse pour chaque sommet. Une arête n'est dessinée que si **ses deux bouts** sont visibles : `&&`, « et » (cours 06 bis). Les variables de la boucle des arêtes changent encore de nom (`ia`, `ib` : les **indices** des deux sommets) et la boucle lit directement `ecran[ia]` : même travail qu'avant.

Le **cercle jaune** de 0B revient, cette fois sur le sommet **projeté**. Le paramètre `suivreSommet` dit si ce cube-là porte le cercle : on passera `true` pour le cube A, `false` pour le cube B.

**`dessinerGrille`** : les mêmes lignes qu'en 0C, mais chaque bout passe par `projeter`, et une ligne n'est tracée que si ses deux bouts sont devant la caméra. `glm::vec2 a, b;` déclare les deux variables d'un coup ; `projeter` les remplit. Le `&&` s'arrête au premier `false` : si le premier bout est derrière la caméra, le second n'est même pas calculé.

> **Essaie** : rien à lancer, le programme ne compile pas encore. Relis les deux fonctions et repère, dans chacune, les endroits où un segment peut ne **pas** être dessiné.

## 3. Étape 3 — la matrice PROJECTION

Dans `ofApp.h`, à la fin de la section `private`, sous les variables de la caméra :

```cpp
	bool ortho = false;
```

Elle retient la projection choisie ; on s'en sert vraiment à l'étape 4. Dans `ofApp.cpp`, remplace **tout** `draw()` (l'étape 5 y ajoutera une ligne) :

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
	dessinerCube(modelA, view, projection, ofColor(255), true);
	dessinerCube(modelB, view, projection, ofColor(100, 180, 255), false);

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

## 5. Étape 5 — le trajet complet d'un sommet

Dernière pièce : afficher toutes les étapes du trajet du sommet 3. Dans `ofApp.h`, sous `afficherMatrice` :

```cpp
	void afficherTrajet(const glm::mat4& model, const glm::mat4& view,
		const glm::mat4& projection, float x, float y);
```

Dans `ofApp.cpp`, la version `glm::vec4` de `formater` revient, identique à 0B, sous la version `float` :

```cpp
static std::string formater(const glm::vec4& v) {
	return "(" + formater(v.x) + " " + formater(v.y) + " "
		+ formater(v.z) + " " + formater(v.w) + ")";
}
```

Tout en bas du fichier, sous `afficherMatrice` :

```cpp
void ofApp::afficherTrajet(const glm::mat4& model, const glm::mat4& view,
	const glm::mat4& projection, float x, float y) {

	glm::vec4 objet(SOMMETS[SOMMET_SUIVI], 1.0f);
	glm::vec4 monde = model * objet;
	glm::vec4 vue = view * monde;
	glm::vec4 clip = projection * vue;
	glm::vec4 ndc = clip / clip.w;
	glm::vec2 pixel;
	bool visible = projeter(vue, projection, pixel);

	ofSetColor(255, 200, 0);
	ofDrawBitmapString("Trajet du sommet " + ofToString(SOMMET_SUIVI) + " du cube A", x, y);
	ofSetColor(200);
	ofDrawBitmapString("objet              " + formater(objet), x, y + 14);
	ofDrawBitmapString("monde  = M * objet " + formater(monde), x, y + 28);
	ofDrawBitmapString("vue    = V * monde " + formater(vue), x, y + 42);
	ofDrawBitmapString("clip   = P * vue   " + formater(clip), x, y + 56);
	ofDrawBitmapString("NDC    = clip / w  " + formater(ndc), x, y + 70);
	ofDrawBitmapString(visible
		? "pixel              (" + ofToString(pixel.x, 0) + ", " + ofToString(pixel.y, 0) + ")"
		: "pixel              (derriere la camera)", x, y + 84);
}
```

Et dans `draw()`, sous les trois `afficherMatrice` :

```cpp
	afficherTrajet(modelA, view, projection, 20, hauteur - 112);
```

En bas à gauche, en jaune puis en gris, la carte du trajet d'un sommet, ligne par ligne, avec les vrais nombres.

- Une variable **par étape** du trajet : on garde chaque résultat intermédiaire pour l'afficher. La colonne de gauche se lit de haut en bas : objet, monde, vue, clip, NDC, pixel. C'est tout le pipeline.
- `ndc = clip / clip.w` : ici on divise le `glm::vec4` entier, `w` compris, qui devient donc 1.
- `projeter` refait le calcul jusqu'au pixel, et dit si le sommet est visible : sinon, la dernière ligne l'annonce.
- La dernière instruction utilise `? :` pour choisir entre deux textes, écrite sur trois lignes pour rester lisible.

Regarde les colonnes : le `w` vaut 1 en objet, en monde et en vue ; en clip, il vaut la distance (le `z` de la vue, sans le signe moins) ; en NDC, il revient à 1. Et les `x` et `y` des NDC sont petits, entre −1 et 1.

> **Essaie** : appuie sur O. En orthographique, le `w` de clip reste à 1. Reviens en perspective et éloigne la caméra avec S : le `w` de clip grandit, les NDC rétrécissent vers 0, le cube rapetisse. C'est la division par `w`, en direct.

## Exercices

1. **Lire avant de lancer** — dans l'espace vue, le sommet suivi a `z = -8`. Avec la dernière ligne de PROJECTION, `0 0 -1 0`, que vaut le `w` de clip ? Et en orthographique ? Vérifie avec le trajet affiché : au lancement, le `z` de vue du sommet suivi est tout proche de −8.

2. **Le champ de vision** — passe le champ de vision de 45 à 90 degrés, puis à 20. Que deviennent les cubes, et la fuite de la grille ? Un grand champ, c'est un **grand-angle** ; un champ étroit, un **téléobjectif**. Cherche le réglage qui te paraît le plus naturel.

3. **Le plan lointain** — passe le plan lointain de 100 à 10, puis éloigne la caméra (S) en regardant le `z` des NDC du sommet suivi. Quand dépasse-t-il 1 ? Le cube est-il encore dessiné ? Un vrai GPU ne le dessinerait plus : ajoute ce test à `projeter`, juste après le calcul des NDC.

4. **L'effet Vertigo** *(plus costaud)* — le *dolly zoom* du cinéma : la caméra recule pendant que l'objectif zoome, si bien que le sujet garde la même taille et que le décor, derrière, se déforme. Fais que le champ de vision dépende de `camDistance` : la hauteur visible à la distance `d` vaut `2 * d * tan(champ / 2)` ; garde-la constante, égale à sa valeur pour `d = 8` et un champ de 45 degrés, et tires-en le champ avec `atan`. Attention, `atan` renvoie des radians : pas de `glm::radians` sur le résultat. Puis tiens W et S.

## Ce qu'il faut retenir

- Le trajet complet d'un sommet : objet → **MODEL** → monde → **VIEW** → vue → **PROJECTION** → clip → **÷ w** → NDC → **viewport** → pixels.
- `glm::perspective(champ, ratio, proche, lointain)` : après elle, `w` vaut la distance devant la caméra.
- **La perspective naît de la division par w** : plus un point est loin, plus il se rapproche du centre.
- Les NDC vont de −1 à 1 ; le viewport les étire sur la fenêtre, en inversant `y`.
- `glm::ortho` : `w` reste à 1, pas de perspective, la distance ne change pas la taille. L'affichage naïf était déjà de l'orthographique.
- Un point derrière la caméra (`z` de vue ≥ 0) ne se projette pas : on ignore le segment ; le GPU, lui, le coupe (*clipping*).
- `keyPressed` : une fois par appui ; `ofGetKeyPressed` : tant qu'on appuie.
- Un paramètre `glm::vec2& pixel` sans `const` : la fonction écrit dans la variable de l'appelant.

## Le code de l'étape

L'état final est dans [`cube_0d_projection/ofApp.h`](../cube_0d_projection/ofApp.h) et [`cube_0d_projection/ofApp.cpp`](../cube_0d_projection/ofApp.cpp) : la référence téléchargeable. `setup()`, `update()`, `formater(float)` et `afficherMatrice` n'ont pas changé depuis 0C ; dans le `.h` de référence, les variables de la caméra ont simplement perdu leurs commentaires.
