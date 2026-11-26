# Cours 0C — La vue : la matrice VIEW

> **Avant** : cours 0B ; *Code et pixels*, cours 06 (vitesse et delta time), 06 bis (`||`), 10 (`ofClamp`), 13 (un point sur un cercle avec `cos` et `sin`).
> **Comment travailler** : on part du programme de 0B, dans `ofApp.h` et `ofApp.cpp`, par versions successives. `cube_0c_vue/ofApp.h` / `cube_0c_vue/ofApp.cpp` : la référence téléchargeable de l'état final.

Après MODEL, les deux cubes sont posés dans le monde. Mais on les regarde **d'où** ? La matrice **VIEW** exprime tout le monde du point de vue d'une caméra : après elle, la caméra est à l'origine et regarde vers −Z. Et une surprise attend au passage : il n'existe **pas de caméra** dans une carte graphique. Dans cette étape, le cube A ne tourne plus ; c'est la caméra qu'on déplace, au clavier, autour des deux cubes et d'une grille posée au sol.

![Les deux cubes et une grille au sol vus d'en haut et de face, la matrice VIEW affichée en haut](../img/0c-vue.png)

## 1. Étape 1 — une caméra pilotée au clavier

Dans `ofApp.h`, `update()` revient, sous `setup()` :

```cpp
	void update() override;
```

Et à la fin de la section `private`, après les deux fonctions, la position de la caméra :

```cpp
	// Position de la camera, en coordonnees "orbite"
	float camAngle = 0.0f;     // degres, autour de l'axe Y
	float camHauteur = 3.0f;
	float camDistance = 8.0f;
```

Dans `ofApp.cpp`, entre `setup()` et `draw()` :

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

À l'écran, rien de neuf : les variables bougent, mais personne ne s'en sert encore.

**La caméra est décrite en orbite** autour de l'origine du monde : un **angle** autour de l'axe vertical Y (en degrés), une **hauteur**, une **distance**. Trois nombres qu'on règle au clavier, plutôt que trois coordonnées `x`, `y`, `z` : c'est la façon dont on tourne autour d'un objet dans un logiciel 3D. On en tirera la position à l'étape 2.

- `ofGetKeyPressed(touche)` est vrai **tant que** la touche est enfoncée : à chaque frame où on la tient, la variable avance d'un pas, et la caméra bouge en continu. `OF_KEY_LEFT`, `OF_KEY_RIGHT`, `OF_KEY_UP`, `OF_KEY_DOWN` sont les flèches.
- `||` : « ou » (cours 06 bis). `W` majuscule ou minuscule, pour que la touche marche même avec la majuscule verrouillée.
- `ofClamp(valeur, min, max)` (cours 10) garde la valeur entre deux bornes : la caméra ne monte pas plus haut que 6, ne s'approche pas à moins de 5, ne s'éloigne pas au-delà de 20.
- Les variables de la caméra sont initialisées avec `=` dans le `.h` : même sens que les accolades de *Code et pixels*.

Les pas sont comptés **par frame** (1 degré par frame) et non par seconde : contrairement à la règle du cours 06, il n'y a pas de delta time ici, et sur une machine qui afficherait moins de frames la caméra tournerait moins vite.

> **Essaie** : pour voir les variables vivre, ajoute provisoirement à la fin de `draw()` une ligne `ofDrawBitmapString(ofToString(camAngle), 20, 200);`. Tiens la flèche droite, puis gauche. Combien vaut `camAngle` si tu tiens la flèche droite pendant 90 frames ? Retire la ligne.

## 2. Étape 2 — la matrice VIEW

Dans `ofApp.h`, `dessinerCube` reçoit une matrice de plus. Remplace sa déclaration par :

```cpp
	void dessinerCube(const glm::mat4& model, const glm::mat4& view, const ofColor& couleur);
```

Dans `ofApp.cpp`, trois retouches en haut du fichier :

- la scène va être plus grande : `ECHELLE` passe de 80 à 50,

  ```cpp
  constexpr float ECHELLE = 50.0f;  // un peu plus petit : la scene est plus grande
  ```

- **supprime** `constexpr int SOMMET_SUIVI = 3;` ;
- **supprime** la version `glm::vec4` de `formater` (garde la version `float`).

Le sommet suivi et la seconde `formater` ne servent plus dans cette étape ; ils reviendront en 0D.

Remplace `dessinerCube` par sa nouvelle version :

```cpp
void ofApp::dessinerCube(const glm::mat4& model, const glm::mat4& view, const ofColor& couleur) {
	glm::vec2 ecran[8];
	for (int i = 0; i < 8; i++) {
		glm::vec4 monde = model * glm::vec4(SOMMETS[i], 1.0f);  // objet -> monde
		glm::vec4 vue = view * monde;                           // monde -> vue
		ecran[i] = versEcranNaif(glm::vec3(vue));               // vue -> ecran (naif)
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

Et remplace **tout** `draw()`. On le complétera aux étapes 3 et 4 ; pour l'instant, ferme-le par une accolade après `afficherMatrice` :

```cpp
void ofApp::draw() {
	// =========================================
	// MODEL : les deux cubes (comme en 0B)
	// =========================================
	glm::mat4 modelA(1.0f);
	modelA = glm::translate(modelA, glm::vec3(-2, 0, 0));

	glm::mat4 modelB(1.0f);
	modelB = glm::translate(modelB, glm::vec3(2.5f, 0, 0));
	modelB = glm::rotate(modelB, ofGetElapsedTimef(), glm::vec3(0, 1, 0));
	modelB = glm::scale(modelB, glm::vec3(0.5f));

	// =========================================
	// VIEW : ou est la camera, que regarde-t-elle ?
	// =========================================
	// La camera tourne en cercle autour de l'origine
	float a = glm::radians(camAngle);
	glm::vec3 cameraPos(
		sin(a) * camDistance,
		camHauteur,
		cos(a) * camDistance
	);

	glm::mat4 view = glm::lookAt(
		cameraPos,            // position de la camera
		glm::vec3(0, 0, 0),   // point regarde
		glm::vec3(0, 1, 0)    // le haut
	);

	// --- Dessin ---
	dessinerCube(modelA, view, ofColor(255));
	dessinerCube(modelB, view, ofColor(100, 180, 255));

	// --- Informations ---
	ofSetColor(200);
	ofDrawBitmapString("ETAPE 0C - Monde -> Vue (VIEW)", 20, 30);
	afficherMatrice("VIEW", view, 20, 60);
```

Les flèches gauche et droite font maintenant tourner la scène autour du centre de l'écran ; haut et bas font monter et descendre la caméra.

**Ce qui disparaît de 0B.** Le cube A ne garde que sa translation : plus de rotation, les deux lignes `angleY` / `angleX` et les deux `rotate` s'en vont, la souris ne sert plus. Le cube B, lui, est inchangé. Les axes du monde, le trajet du sommet suivi et le cercle jaune disparaissent aussi.

**La position de la caméra.** Elle tourne en cercle autour de l'origine : `sin(a) * camDistance` et `cos(a) * camDistance`, c'est le point sur un cercle du cours 13, couché dans le plan horizontal (`x` et `z`), à la hauteur `camHauteur`. Au départ, l'angle vaut 0 : la caméra est en `(0, 3, 8)`, devant la scène, un peu en hauteur.

**`glm::lookAt` fabrique la matrice VIEW** à partir de trois choses : la position de la caméra, le point qu'elle regarde (l'origine du monde), et la direction du **haut** (l'axe Y : la caméra ne penche pas sur le côté). Elle s'utilise comme une vraie caméra, mais ce qu'elle renvoie est surprenant :

**Il n'y a pas de caméra.** La carte graphique ne connaît pas de caméra : elle dessine toujours comme si l'œil était à l'origine, regardant vers −Z. Pour « déplacer la caméra » vers la droite, on déplace donc **le monde entier** vers la gauche ; pour la faire tourner dans un sens, on fait tourner le monde dans l'autre. La position relative est la même, l'image aussi. Vu de dessus :

```
  ce qu'on imagine :                ce que calcule VIEW :
  la caméra va à droite             le monde entier va à gauche

     [A]       [B]                  [A]       [B]   <-----

     cam ----->                        cam (immobile)
```

C'est le train à l'arrêt en gare : quand le train d'à côté démarre, on ne sait plus lequel des deux bouge. VIEW est donc l'**inverse** de la matrice qui placerait la caméra dans le monde ; `glm::lookAt` calcule directement cet inverse.

**`dessinerCube` a une ligne de plus** : `sommet_vue = view * monde`, c'est-à-dire `view * model * sommet_objet`, toujours lu de droite à gauche. C'est le point **vu par la caméra** qu'on affiche, toujours en oubliant `z`. Les variables `a` et `b` de la boucle des arêtes s'appellent maintenant `p1` et `p2` : simple changement de nom, la boucle fait la même chose.

> **Essaie** : tiens la flèche droite jusqu'à faire un demi-tour (180 frames) : où sont passés les cubes A et B ? Puis monte la caméra au maximum avec la flèche haut : que deviennent les faces du dessus des cubes ?

## 3. Étape 3 — un sol pour se repérer

Sans repère, une caméra qui tourne autour de deux cubes immobiles est difficile à lire. Ajoutons un sol. Dans `ofApp.h`, sous `dessinerCube` :

```cpp
	void dessinerGrille(const glm::mat4& view);
```

Dans `ofApp.cpp`, sous `dessinerCube` :

```cpp
void ofApp::dessinerGrille(const glm::mat4& view) {
	// Un sol en coordonnees MONDE (pas de matrice model) :
	// 11 lignes dans chaque direction, a y = -1.5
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

Et dans `draw()`, juste **avant** les deux `dessinerCube` :

```cpp
	dessinerGrille(view);
```

Une grille grise s'étend sous les cubes ; quand la caméra tourne, on voit le sol tourner.

- Le sol est donné **directement en coordonnées monde** : pas de matrice `model`, seulement `view`. Les deux bouts de chaque ligne sont des `glm::vec4` écrits à la main, avec leur `w = 1`.
- 11 lignes dans chaque direction, de −5 à 5 : `i` sert de `x` pour les lignes qui vont vers le fond, de `z` pour les lignes qui vont de gauche à droite. Toutes à la hauteur `y = -1.5`, sous les cubes (qui descendent jusqu'à −1).
- On dessine la grille **d'abord** : les cubes passent par-dessus. Gris 70 et trait fin, pour qu'elle reste discrète.

> **Essaie** : agrandis la grille (de −10 à 10, en changeant aussi les ±5). Puis remonte-la à `y = -1` : elle touche le bas du cube A.

## 4. Étape 4 — la preuve, et une énigme

À la fin de `draw()`, après `afficherMatrice`, les dernières lignes ; cette fois on ferme `draw()` pour de bon :

```cpp
	// Preuve que view est l'inverse du placement de la camera :
	// inverse(view) ramene l'origine de la vue (la camera)
	// a sa position dans le monde.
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

En bas de la fenêtre, deux lignes de coordonnées **identiques**, et le rappel des touches.

**La preuve.** Dans l'espace vue, la caméra est à l'origine `(0, 0, 0)`. `glm::inverse(view)` fait le chemin inverse de VIEW : de la vue vers le monde. Appliquée à l'origine de la vue, elle doit donc ramener… la position de la caméra dans le monde. La première ligne affiche `cameraPos`, la seconde le résultat de l'inverse : les deux coïncident, quel que soit l'endroit où tu emmènes la caméra.

**L'énigme.** Appuie sur W ou S : la distance change (la ligne `position camera` le montre)… mais l'image, **rien**. Pourquoi ? La caméra regarde l'origine ; l'approcher ou l'éloigner la fait glisser le long de sa propre ligne de visée. Dans l'espace vue, les points ne bougent donc que sur l'axe `z`, celui de la profondeur. Or notre affichage naïf ignore `z` : la distance à la caméra n'a aucun effet. Dans la réalité, ce qui s'éloigne rapetisse ; c'est ce que va ajouter la **projection**, à l'étape 0D.

> **Essaie** : fais le tour complet de la scène en vérifiant que les deux lignes restent égales. Puis lis la dernière colonne de la matrice VIEW au lancement : retrouves-tu, au signe près, la distance entre la caméra et l'origine (la longueur du vecteur `(0, 3, 8)`) ?

## Exercices

1. **Lire avant de lancer** — au lancement, `camAngle` vaut 0, `camHauteur` 3, `camDistance` 8 : où est la caméra ? Si tu tiens la flèche droite pendant 90 frames, que vaut `camAngle`, et où est alors la caméra ? Calcule `x` et `z` avec `sin` et `cos`, puis vérifie sur la ligne `position camera`.

2. **Regarder ailleurs** — la caméra vise l'origine du monde. Fais-lui viser le **centre du cube A** à la place : quel point donner à `glm::lookAt` ? Puis celui du cube B. Tourne autour : quel cube reste au centre de l'écran ?

3. **La tête en bas** — remplace le « haut » `(0, 1, 0)` de `glm::lookAt` par `(0, -1, 0)`. Prédis, puis lance. Que deviennent les flèches haut et bas à l'écran ?

4. **La vue de dessus** *(plus costaud)* — `ofClamp` empêche la caméra de monter au-delà de 6 : elle ne regarde jamais tout droit vers le bas. Remplace provisoirement `cameraPos` par un point juste au-dessus de l'origine, `(0, 10, 0)`. Que montre la matrice VIEW ? Pourquoi ? (Indice : compare la direction du regard et celle du « haut ».) Trouve un autre « haut » qui fonctionne, puis fais une touche, tenue enfoncée, qui passe en vue de dessus.

## Ce qu'il faut retenir

- La matrice **VIEW** exprime le monde du point de vue de la caméra : après elle, la caméra est à l'origine et regarde vers −Z.
- `sommet_vue = view * model * sommet_objet`, lu de droite à gauche.
- **Il n'y a pas de caméra** : la déplacer à droite, c'est déplacer le monde entier à gauche. VIEW est l'**inverse** de la matrice qui placerait la caméra.
- `glm::lookAt(position, cible, haut)` calcule directement cette matrice ; `glm::inverse(view)` ramène la caméra à sa place dans le monde.
- Une caméra en orbite : un angle, une hauteur, une distance ; la position avec `sin` et `cos`, comme un point sur un cercle.
- `ofGetKeyPressed` est vrai **tant que** la touche est enfoncée ; `ofClamp` garde une valeur entre deux bornes.
- Ignorer `z`, c'est ignorer la distance : il manque la projection.

## Le code de l'étape

L'état final est dans [`cube_0c_vue/ofApp.h`](../cube_0c_vue/ofApp.h) et [`cube_0c_vue/ofApp.cpp`](../cube_0c_vue/ofApp.cpp) : la référence téléchargeable. `SOMMETS`, `ARETES`, `versEcranNaif`, `formater(float)`, `setup()` et `afficherMatrice` n'ont pas changé depuis 0B (dans la référence, `afficherMatrice` a perdu ses deux commentaires : même code).
