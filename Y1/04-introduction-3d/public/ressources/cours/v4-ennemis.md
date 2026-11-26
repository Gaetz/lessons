# Cours V4 — Ennemis et collisions

> **Avant** : cours V3 ; Code et pixels, cours 12 (distance), 13 (`%`) et 06 bis (`break`, `continue`).
> **Comment travailler** : tu pars de ton programme du cours V3, dans `ofApp.h` et `ofApp.cpp`. `vaisseau_4_ennemis/ofApp.h` / `ofApp.cpp` : la référence téléchargeable de l'état final. Le cours est long : sept étapes, et le programme tourne à la fin de chacune — sauf au milieu de l'étape 6, où c'est dit.

Des diamants rouges arrivent du fond en tournant sur eux-mêmes. Un tir qui passe assez près en détruit un, et le score grimpe de 100. Toute la question du cours tient en une phrase : quand deux objets se **touchent**-ils ? Réponse des jeux vidéo : quand la **distance entre leurs centres** est sous un seuil. C'est la collision **sphère contre sphère** — grossière, rapide, et invisible à l'œil quand ça va vite.

![Octaèdres rouges qui arrivent du fond, le vaisseau à droite, SCORE: 1300 en haut à gauche](../img/v4-ennemis.png)

Sur l'image, le joueur vise l'ennemi le plus proche et tire régulièrement.

## 1. Étape 1 — les déclarations

Dans `ofApp.h`, la partie `private` devient :

```cpp
private:
	void verifierCollisions();

	void dessinerEtoiles();
	void dessinerVaisseau();
	void dessinerTirs();
	void dessinerEnnemis();

	ofCamera camera;
	std::vector<glm::vec3> etoiles;
	ofMesh meshEtoiles;
	int frame = 0;

	glm::vec3 vaisseauPos{0, 0, 0};
	ofMesh meshCorps;
	ofMesh meshAiles;

	std::vector<glm::vec3> tirs;

	// NOUVEAU
	std::vector<glm::vec3> ennemis;
	ofMesh meshEnnemi;
	int score = 0;
};
```

Dans `ofApp.cpp`, les réglages du haut deviennent (les trois dernières lignes sont nouvelles) :

```cpp
constexpr float ZONE_DEPLACEMENT = 8.0f;
constexpr float VITESSE_TIR = 0.8f;
constexpr float VITESSE_ENNEMI = 0.15f;
constexpr float DISTANCE_COLLISION = 1.2f;
constexpr int CADENCE_SPAWN = 25;  // frames entre deux ennemis
```

`ennemis` est une liste de positions, exactement comme `tirs`. Mais il n'y a qu'**un seul** `meshEnnemi` : le même modèle sera dessiné autant de fois qu'il y a d'ennemis. Et un `score`, à zéro.

Les réglages : la vitesse des ennemis (par frame, comme celle des tirs), le seuil de collision, et une apparition toutes les 25 frames. *Spawn* est le mot du jeu vidéo pour l'apparition d'un objet.

Le programme tourne comme au cours V3 : deux fonctions sont déclarées sans être écrites, mais personne ne les appelle encore.

> **Essaie** : relis les trois réglages nouveaux et devine, avant la suite, à quoi ressemblera le jeu si `CADENCE_SPAWN` vaut 5.

## 2. Étape 2 — l'ennemi : un octaèdre

Dans `ofApp.cpp`, sous `VAISSEAU_AILES` et avant `creerMeshTriangles` :

```cpp
// Octaedre : 6 sommets, 8 faces triangulaires.
// Pensez a un diamant : une pyramide en haut, une en bas.
static std::vector<glm::vec3> sommetsOctaedre(float t) {
	glm::vec3 haut(0, t, 0), bas(0, -t, 0);
	glm::vec3 avant(0, 0, t), arriere(0, 0, -t);
	glm::vec3 gauche(-t, 0, 0), droite(t, 0, 0);
	return {
		// pyramide du haut
		haut, avant, droite,    haut, droite, arriere,
		haut, arriere, gauche,  haut, gauche, avant,
		// pyramide du bas
		bas, droite, avant,     bas, arriere, droite,
		bas, gauche, arriere,   bas, avant, gauche,
	};
}
```

Et dans `setup()`, après la ligne de `meshAiles` :

```cpp
	meshEnnemi = creerMeshTriangles(sommetsOctaedre(0.5f));
```

L'octaèdre a **6 sommets**, un au bout de chaque demi-axe, qu'on nomme pour s'y retrouver : haut, bas, avant, arrière, gauche, droite. Et **8 faces** : deux pyramides à base carrée collées par la base, un diamant. `t` règle la taille : avec 0.5, l'ennemi va de −0.5 à 0.5 sur chaque axe, une unité de large.

Au cours V2, la liste de sommets était écrite à la main. Ici, elle est **calculée** par une fonction, qui renvoie un `std::vector` construit directement entre accolades — 8 triangles de 3 sommets. Mais la fabrique de mesh est la même : `creerMeshTriangles` ne voit pas la différence.

Le programme tourne : le mesh existe, personne ne le dessine encore.

> **Essaie** : vérifie sur la liste que chacun des 6 sommets appartient à exactement 4 triangles. Fais un croquis du diamant pour t'aider.

## 3. Étape 3 — faire apparaître les ennemis

Dans `update()`, après le nettoyage des tirs :

```cpp
	ofRemove(tirs, [](const glm::vec3& t) { return t.z < -80.0f; });

	// --- Apparition des ennemis, au loin, de temps en temps ---
	if (frame % CADENCE_SPAWN == 0) {
		ennemis.push_back(glm::vec3(
			ofRandom(-6, 6),
			ofRandom(-4, 4),
			ofRandom(-60, -40)
		));
	}
```

La référence écrit le `ofRemove` des tirs sur une seule ligne : c'est le même code que celui du cours V3, garde ta version.

Ajoute la fonction de dessin :

```cpp
void ofApp::dessinerEnnemis() {
	for (const glm::vec3& e : ennemis) {
		ofPushMatrix();
		ofTranslate(e);
		// Rotation lente pour un effet visuel
		ofRotateDeg(frame * 2.0f, 0, 1, 0);
		ofRotateDeg(frame * 1.4f, 1, 0, 0);

		ofSetLineWidth(1.5f);
		ofSetColor(255, 51, 51);
		meshEnnemi.drawFaces();
		ofSetColor(255, 153, 153);
		meshEnnemi.drawWireframe();

		ofPopMatrix();
	}
}
```

Et appelle-la dans `draw()`, après `dessinerTirs();`.

Lance : des diamants rouges apparaissent au loin, l'un après l'autre, et tournent sur eux-mêmes… sans avancer. Ils s'accumulent.

`frame % CADENCE_SPAWN` est le reste de la division de `frame` par 25 (cours 13) : il vaut 0 une frame sur 25. Une fois sur 25, donc, un ennemi naît, tiré au hasard dans un pavé loin dans le fond : x entre −6 et 6, y entre −4 et 4, z entre −60 et −40.

`dessinerEnnemis()` reprend le geste de `dessinerVaisseau()`, dans une boucle. Pour chaque ennemi, on **place** le même mesh à sa position, entre `ofPushMatrix` et `ofPopMatrix`, puis on le fait tourner sur lui-même : deux rotations, autour de Y puis de X, dont l'angle grandit avec `frame`. Faces rouges, arêtes rose clair. **Un mesh, N dessins** : la géométrie est la même pour tous, seule la transformation change. C'est ce que font les moteurs avec les objets répétés.

> **Essaie** : passe `CADENCE_SPAWN` à 5, puis remets 25. Et retire `ofPushMatrix` / `ofPopMatrix` : que deviennent les ennemis suivants, et pourquoi ?

## 4. Étape 4 — avancer, disparaître

Toujours dans `update()`, après le bloc d'apparition :

```cpp
	// --- Les ennemis avancent vers le joueur (Z positif) ---
	for (glm::vec3& e : ennemis) {
		e.z += VITESSE_ENNEMI;
	}
	ofRemove(ennemis, [](const glm::vec3& e) { return e.z > 10.0f; });
```

Les ennemis foncent sur toi. C'est le schéma des tirs du cours V3, dans l'autre sens : ils avancent vers les z **positifs**, vers le joueur, et sont supprimés une fois passés derrière le vaisseau (au-delà de z = 10 ; la caméra est en z = 12).

Pour l'instant, les tirs traversent les ennemis, et les ennemis traversent le vaisseau : personne ne regarde si deux objets se touchent.

> **Essaie** : double `VITESSE_ENNEMI`, puis divise-la par deux. Laquelle rend le jeu le plus agréable à regarder ?

## 5. Étape 5 — le score, en 2D

Remplace `draw()` :

```cpp
void ofApp::draw() {
	ofEnableDepthTest();

	camera.setPosition(vaisseauPos.x * 0.3f, vaisseauPos.y * 0.3f + 2.0f, 12.0f);
	camera.lookAt(glm::vec3(0, 0, -20));

	camera.begin();
	dessinerEtoiles();
	dessinerVaisseau();
	dessinerTirs();
	dessinerEnnemis();
	camera.end();

	ofDisableDepthTest();

	// Texte en 2D par-dessus la scene (openFrameworks sait
	// afficher du texte, contrairement a OpenGL seul)
	ofSetColor(255);
	ofDrawBitmapString("SCORE: " + ofToString(score), 20, 30);
}
```

`SCORE: 0` s'affiche en haut à gauche — et y reste, pour l'instant.

C'est le moment annoncé au cours V1 : après `camera.end()` et sans test de profondeur, on revient au repère 2D de Code et pixels, **en pixels**, (0, 0) en haut à gauche. Ce qu'on y dessine se pose par-dessus la scène 3D. `ofDrawBitmapString(texte, x, y)` écrit du texte à l'écran ; `ofToString(score)` transforme le nombre en texte, qu'on colle à `"SCORE: "` avec le `+` des chaînes (cours 04).

> **Essaie** : affiche aussi le nombre d'ennemis en vol, `ennemis.size()`, sur une deuxième ligne.

## 6. Étape 6 — la collision : marquer

Écris le début de la fonction de collision, sous `update()` :

```cpp
void ofApp::verifierCollisions() {
	// On teste chaque tir contre chaque ennemi.
	// On ne supprime rien pendant les boucles (ca decalerait
	// les indices) : on MARQUE d'abord, on supprime ensuite.
	std::vector<bool> tirConsomme(tirs.size(), false);
	std::vector<bool> ennemiTouche(ennemis.size(), false);

	for (size_t i = 0; i < tirs.size(); i++) {
		for (size_t j = 0; j < ennemis.size(); j++) {
			if (ennemiTouche[j]) {
				continue;  // deja detruit par un autre tir
			}
			if (glm::distance(tirs[i], ennemis[j]) < DISTANCE_COLLISION) {
				tirConsomme[i] = true;
				ennemiTouche[j] = true;
				score += 100;
				break;  // un tir ne touche qu'un seul ennemi
			}
		}
	}
```

La fonction n'est pas finie : **ferme-la provisoirement par une accolade** `}`, l'étape 7 écrira la suite juste avant. Et appelle-la à la toute fin d'`update()`, une fois que tout a bougé :

```cpp
	verifierCollisions();
```

Le cœur de tout, c'est cette ligne :

```cpp
			if (glm::distance(tirs[i], ennemis[j]) < DISTANCE_COLLISION) {
```

On ne regarde pas la forme du diamant : seulement la **distance entre le tir et le centre** de l'ennemi, comparée à un seuil.

```
       raté : d > seuil                    touché : d < seuil

               .-----.                             .-----.
             /         \                         /         \
            |     E-----|-------t               |     E--t  |
             \         /                         \         /
               '-----'                             '-----'

     E : le centre de l'ennemi            t : la position du tir
     le cercle : tous les points à moins de DISTANCE_COLLISION de E
```

Tout ce qui est dans le cercle — une **sphère**, en 3D — est touché. `glm::distance`, c'est Pythagore en 3D : la fonction distance du cours 12 de Code et pixels, avec un `dz` en plus.

Autour, deux boucles imbriquées testent **chaque tir contre chaque ennemi**. Et on ne supprime rien pendant ces boucles : retirer un élément d'un `vector` qu'on parcourt décale les indices de tous les suivants, et on sauterait l'élément d'après. On se contente de **marquer**, dans deux listes de `bool` de même taille que `tirs` et `ennemis` : `std::vector<bool> tirConsomme(tirs.size(), false)` crée une liste de `tirs.size()` cases, toutes à `false`. (`size_t` est le type des tailles et des indices de `vector` : un entier jamais négatif.)

Deux sorties de boucle, vues au cours 06 bis :

- `continue` passe à l'ennemi suivant : celui-ci a déjà été détruit par un autre tir ;
- `break` quitte la boucle des ennemis : un tir ne touche qu'**un** ennemi.

> **Essaie** : lance le programme dans cet état et tire sur un ennemi. Le score peut grimper de plus de 100 pour un seul tir, et l'ennemi survit. Pourquoi ? (Indice : rien n'a été supprimé, et la frame suivante refait le test.)

## 7. Étape 7 — reconstruire les listes

Retire l'accolade provisoire de l'étape 6 et termine la fonction :

```cpp
	// On reconstruit les listes avec seulement les survivants
	std::vector<glm::vec3> tirsRestants;
	for (size_t i = 0; i < tirs.size(); i++) {
		if (!tirConsomme[i]) {
			tirsRestants.push_back(tirs[i]);
		}
	}
	tirs = tirsRestants;

	std::vector<glm::vec3> ennemisRestants;
	for (size_t j = 0; j < ennemis.size(); j++) {
		if (!ennemiTouche[j]) {
			ennemisRestants.push_back(ennemis[j]);
		}
	}
	ennemis = ennemisRestants;
}
```

Les ennemis touchés disparaissent avec le tir qui les a eus, et chaque ennemi vaut 100 points, une seule fois.

Une fois les marques posées, on recopie les **survivants** dans une liste neuve : `!tirConsomme[i]` se lit « le tir *i* n'a **pas** été consommé ». Puis la nouvelle liste remplace l'ancienne, d'un coup. Les deux moitiés se ressemblent, c'est normal : c'est le même travail, pour deux listes.

Les ennemis, eux, traversent toujours le vaisseau sans dommage : c'est pour le cours V5.

> **Essaie** : passe `DISTANCE_COLLISION` à 3, puis à 0.3. Avec quelle valeur le jeu est-il trop facile ? Impossible ?

## Exercices

1. **Lire avant de lancer** — à 60 images par seconde, combien d'ennemis apparaissent par seconde ? Un ennemi né en z = −50 : combien de frames lui faut-il pour atteindre le vaisseau, en z = 0 ? Un tir et un ennemi qui se foncent dessus : de combien leur distance diminue-t-elle à chaque frame ?

2. **La difficulté monte** — plus le score est haut, plus les ennemis apparaissent souvent. Remplace `CADENCE_SPAWN` dans `update()` par une variable `int cadence` calculée à partir de `score`, sans jamais descendre sous 5 (`std::max`).

3. **Les points selon la distance** — un ennemi abattu de loin rapporte plus qu'un ennemi abattu à bout portant. Calcule les points à partir du z de l'ennemi touché, avec `ofMap` ; attention, `score` est un `int`.

4. **Le tir trop rapide** *(plus costaud)* — passe `VITESSE_TIR` à 4 et tire droit sur les ennemis : certains tirs passent au travers sans les toucher. Explique pourquoi avec les nombres du code (vitesses, seuil). Puis propose une correction — par exemple, tester aussi le point situé à mi-chemin entre la position du tir et sa position à la frame précédente.

## Ce qu'il faut retenir

- Collision sphère contre sphère : deux objets se touchent si `glm::distance` entre leurs centres est sous un seuil.
- `frame % N == 0` : vrai une frame sur N — une apparition régulière.
- Un seul mesh, dessiné N fois à N positions entre `ofPushMatrix` et `ofPopMatrix`.
- Chaque tir contre chaque ennemi : deux boucles imbriquées ; `continue` saute un tour, `break` sort de la boucle.
- Ne jamais supprimer d'un `vector` pendant qu'on le parcourt avec des indices : **marquer**, puis **reconstruire** avec les survivants.
- Après `camera.end()`, on dessine en pixels par-dessus la 3D : `ofDrawBitmapString`, `ofToString`.
