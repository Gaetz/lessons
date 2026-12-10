# Cours V5 — Le jeu complet

> **Avant** : cours V4 ; Code et pixels, cours 08 (`struct`).
> **Comment travailler** : tu pars de ton programme du cours V4, dans `ofApp.h` et `ofApp.cpp`. `vaisseau_5_jeu_complet/ofApp.h` / `ofApp.cpp` : la référence téléchargeable de l'état final. La référence a perdu en route quelques commentaires (octaèdre, réglages) : seul le code compte, garde les tiens. Le cours a six étapes ; à l'étape 2, le programme cesse de compiler, et l'étape 3 le répare — c'est voulu.

Il manque encore au jeu de quoi perdre. Ce cours ajoute trois **vies**, une collision entre les ennemis et le vaisseau, un **game over** qui fige la partie, un **HUD** (l'affichage du score et des vies par-dessus la scène) et la touche R pour recommencer. Pour que recommencer tienne en une ligne, on commence par ranger : tout ce qui change pendant une partie part dans une `struct Jeu`.

![Écran de game over : voile sombre sur la scène, grand X rouge, GAME OVER - Score: 2000 et R pour recommencer](../img/v5-jeu.png)

Sur l'image, le joueur a perdu ses trois vies : la scène est figée sous le voile, les vies ont disparu en haut à droite.

## 1. Étape 1 — l'état dans une `struct`

Dans `ofApp.h`, **avant** la classe `ofApp` :

```cpp
// Tout ce qui doit etre remis a zero quand on recommence.
// Pour recommencer : jeu = Jeu();
struct Jeu {
	glm::vec3 vaisseauPos{0, 0, 0};
	std::vector<glm::vec3> tirs;
	std::vector<glm::vec3> ennemis;
	std::vector<glm::vec3> etoiles;
	int score = 0;
	int vies = 3;
	bool gameOver = false;
	int frame = 0;

	Jeu() {
		for (int i = 0; i < 300; i++) {
			etoiles.push_back(glm::vec3(
				ofRandom(-20, 20), ofRandom(-20, 20), ofRandom(-100, 0)));
		}
	}
};
```

Le programme tourne comme avant : la `struct` existe, personne ne s'en sert encore.

C'est l'**état** du jeu : tout ce qui change pendant une partie, et qu'il faut remettre à zéro pour en recommencer une. Tu reconnais les variables d'`ofApp` — position du vaisseau, tirs, ennemis, étoiles, score, compteur de frames — plus deux nouvelles : `vies` et `gameOver`.

Les `struct` ont été vues au cours 08 de Code et pixels. La seule nouveauté est `Jeu() { ... }` : le **constructeur**, une fonction qui porte le nom de la `struct`, sans type de retour, exécutée **chaque fois qu'on crée un `Jeu`**. Il remplit les étoiles : c'est la boucle qui était dans `setup()`.

> **Essaie** : avant de continuer, fais la liste de toutes les variables d'`ofApp` et range chacune dans une colonne : « change pendant la partie » ou « créée une fois, ne change plus ».

## 2. Étape 2 — `ofApp` ne garde que les ressources

Dans `ofApp.h`, la classe devient :

```cpp
class ofApp : public ofBaseApp {
public:
	void setup() override;
	void update() override;
	void draw() override;
	void mousePressed(int x, int y, int button) override;
	void keyPressed(int key) override;

private:
	void verifierCollisions();

	void dessinerEtoiles();
	void dessinerVaisseau();
	void dessinerTirs();
	void dessinerEnnemis();
	void dessinerHud();
	void dessinerGameOver();

	// L'etat du jeu (change pendant la partie)
	Jeu jeu;

	// Les ressources (ne changent pas pendant la partie)
	ofCamera camera;
	ofMesh meshEtoiles;
	ofMesh meshCorps;
	ofMesh meshAiles;
	ofMesh meshEnnemi;
};
```

Écris tout, **sauf pour l'instant la ligne `keyPressed`** : comme `mousePressed` au cours V3, une fonction marquée `override` doit avoir un corps, et celui-ci n'arrivera qu'à l'étape 6.

`etoiles`, `frame`, `vaisseauPos`, `tirs`, `ennemis` et `score` **quittent** la classe : ils sont tous dans `jeu`. Restent les **ressources** — la caméra et les meshes, créés une fois, qui ne changent pas pendant la partie. Deux fonctions de dessin sont annoncées pour l'étape 5.

Dans `ofApp.cpp`, `setup()` perd sa boucle des étoiles, puisque le constructeur de `Jeu` s'en charge :

```cpp
void ofApp::setup() {
	ofSetFrameRate(60);
	ofBackground(5, 3, 20);
	ofHideCursor();

	camera.setFov(60);
	camera.setNearClip(0.1f);
	camera.setFarClip(200.0f);

	meshCorps = creerMeshTriangles(VAISSEAU_CORPS);
	meshAiles = creerMeshTriangles(VAISSEAU_AILES);
	meshEnnemi = creerMeshTriangles(sommetsOctaedre(0.5f));
}
```

Lance la compilation : elle échoue, avec une longue liste d'erreurs. C'est normal, et c'est même utile : le compilateur signale **chaque endroit** où le code parle encore de `frame`, `tirs` ou `score`, qui n'existent plus dans `ofApp`. Cette liste est le programme de l'étape 3.

> **Essaie** : lis les premières erreurs. Que dit exactement le message ? Sur quelles lignes tombe-t-il ?

## 3. Étape 3 — `jeu.` devant l'état

L'état est rangé dans `jeu` : on écrit donc `jeu.frame`, `jeu.tirs`, `jeu.vaisseauPos`… Les fonctions de dessin ne changent que par ce préfixe. Voici leurs lignes modifiées ; le reste de chaque fonction est celui du cours V4 :

```cpp
// dessinerEtoiles()
	float defilement = jeu.frame * 0.2f;
	// ...
	for (const glm::vec3& e : jeu.etoiles) {

// dessinerVaisseau()
	ofTranslate(jeu.vaisseauPos);
	ofRotateDeg(-jeu.vaisseauPos.x * 3.0f, 0, 0, 1);

// dessinerTirs()
	for (const glm::vec3& t : jeu.tirs) {

// dessinerEnnemis()
	for (const glm::vec3& e : jeu.ennemis) {
		// ...
		ofRotateDeg(jeu.frame * 2.0f, 0, 1, 0);
		ofRotateDeg(jeu.frame * 1.4f, 1, 0, 0);
```

Remplace `update()` :

```cpp
void ofApp::update() {
	if (jeu.gameOver) {
		return;
	}

	jeu.frame++;

	// --- Vaisseau ---
	float cibleX = ofMap(ofGetMouseX(), 0, ofGetWidth(), -ZONE_DEPLACEMENT, ZONE_DEPLACEMENT);
	float cibleY = ofMap(ofGetMouseY(), 0, ofGetHeight(), ZONE_DEPLACEMENT, -ZONE_DEPLACEMENT);
	jeu.vaisseauPos = glm::mix(jeu.vaisseauPos, glm::vec3(cibleX, cibleY, 0), 0.08f);

	// --- Tirs ---
	for (glm::vec3& t : jeu.tirs) {
		t.z -= VITESSE_TIR;
	}
	ofRemove(jeu.tirs, [](const glm::vec3& t) { return t.z < -80.0f; });

	// --- Ennemis ---
	if (jeu.frame % CADENCE_SPAWN == 0) {
		jeu.ennemis.push_back(glm::vec3(
			ofRandom(-6, 6), ofRandom(-4, 4), ofRandom(-60, -40)));
	}
	for (glm::vec3& e : jeu.ennemis) {
		e.z += VITESSE_ENNEMI;
	}
	ofRemove(jeu.ennemis, [](const glm::vec3& e) { return e.z > 10.0f; });

	verifierCollisions();
}
```

Remplace `verifierCollisions()` — le marquage et la reconstruction du cours V4, préfixés :

```cpp
void ofApp::verifierCollisions() {
	// --- Tirs contre ennemis (comme a l'etape 4) ---
	std::vector<bool> tirConsomme(jeu.tirs.size(), false);
	std::vector<bool> ennemiTouche(jeu.ennemis.size(), false);

	for (size_t i = 0; i < jeu.tirs.size(); i++) {
		for (size_t j = 0; j < jeu.ennemis.size(); j++) {
			if (ennemiTouche[j]) {
				continue;
			}
			if (glm::distance(jeu.tirs[i], jeu.ennemis[j]) < DISTANCE_COLLISION) {
				tirConsomme[i] = true;
				ennemiTouche[j] = true;
				jeu.score += 100;
				break;
			}
		}
	}

	std::vector<glm::vec3> tirsRestants;
	for (size_t i = 0; i < jeu.tirs.size(); i++) {
		if (!tirConsomme[i]) {
			tirsRestants.push_back(jeu.tirs[i]);
		}
	}
	jeu.tirs = tirsRestants;

	std::vector<glm::vec3> ennemisRestants;
	for (size_t j = 0; j < jeu.ennemis.size(); j++) {
		if (!ennemiTouche[j]) {
			ennemisRestants.push_back(jeu.ennemis[j]);
		}
	}
	jeu.ennemis = ennemisRestants;
}
```

Remplace `mousePressed()` :

```cpp
void ofApp::mousePressed(int x, int y, int button) {
	if (!jeu.gameOver) {
		jeu.tirs.push_back(jeu.vaisseauPos + glm::vec3(0, 0, -1.0f));
	}
}
```

Enfin, dans `draw()`, le compilateur signale encore `vaisseauPos` (deux fois, dans `camera.setPosition`) et `score` : ajoute `jeu.` devant pour l'instant. L'étape 5 réécrira `draw()` en entier.

Lance : c'est exactement le jeu du cours V4. Rien n'a changé à l'écran — tout a changé dans le rangement.

Deux nouveautés seulement, qui préparent la suite. En tête d'`update()`, `return` sort de la fonction **tout de suite** : en game over, plus rien ne bouge, ni le vaisseau, ni les tirs, ni les ennemis, ni même les étoiles (le compteur `jeu.frame` s'arrête). Et `mousePressed()` refuse de tirer en game over. Pour l'instant, `jeu.gameOver` reste à `false` : rien ne le fait changer. Dans `update()`, l'apparition des ennemis tient maintenant sur deux lignes : mêmes valeurs qu'au cours V4.

> **Essaie** : oublie volontairement un `jeu.` quelque part, compile, et lis l'erreur : le compilateur te dit le nom qu'il ne trouve pas et la ligne.

## 4. Étape 4 — ennemi contre vaisseau

Complète `verifierCollisions()` : ce bloc va **à la fin**, juste après `jeu.ennemis = ennemisRestants;` et avant l'accolade qui ferme la fonction :

```cpp
	// --- Ennemis contre vaisseau ---
	// Un ennemi qui percute le vaisseau disparait et coute une vie.
	std::vector<glm::vec3> ennemisApres;
	for (const glm::vec3& e : jeu.ennemis) {
		if (glm::distance(jeu.vaisseauPos, e) < DISTANCE_COLLISION * 1.5f) {
			jeu.vies--;
			if (jeu.vies <= 0) {
				jeu.gameOver = true;
			}
		} else {
			ennemisApres.push_back(e);
		}
	}
	jeu.ennemis = ennemisApres;
```

Laisse-toi percuter trois fois : le jeu **se fige**. Rien ne l'annonce encore à l'écran, l'étape 5 s'en charge.

C'est le même test de distance qu'au cours V4, avec un seuil **une fois et demie** plus grand : le vaisseau est plus gros qu'un tir. Un ennemi qui percute le vaisseau coûte une vie, et surtout, il **n'est pas recopié** dans `ennemisApres` : il disparaît. Les autres, ceux du `else`, sont gardés.

Cette fois, pas besoin de marquer d'abord : on ne parcourt qu'**une** liste, et on la reconstruit dans la même boucle.

Quand il n'y a plus de vies, `gameOver` passe à `true`. La fonction finit son travail, et c'est à la frame suivante que le `return` en tête d'`update()` arrête tout.

> **Essaie** : affiche `jeu.vies` dans la console à chaque choc (`std::cout`, cours 04), et vérifie le compte. Puis passe `vies` à 1 dans la `struct` pour tester le game over plus vite.

## 5. Étape 5 — la 2D par-dessus la 3D

Remplace `draw()` :

```cpp
void ofApp::draw() {
	ofEnableDepthTest();

	glm::vec3 pos = jeu.vaisseauPos;
	camera.setPosition(pos.x * 0.3f, pos.y * 0.3f + 2.0f, 12.0f);
	camera.lookAt(glm::vec3(0, 0, -20));

	camera.begin();
	dessinerEtoiles();
	dessinerVaisseau();
	dessinerTirs();
	dessinerEnnemis();
	camera.end();

	// --- 2D par-dessus la 3D ---
	ofDisableDepthTest();
	dessinerHud();
	if (jeu.gameOver) {
		dessinerGameOver();
	}
}
```

Ajoute les deux fonctions de dessin 2D :

```cpp
void ofApp::dessinerHud() {
	// Score en haut a gauche
	ofSetColor(255);
	ofDrawBitmapString("SCORE: " + ofToString(jeu.score), 20, 30);

	// Vies : petits triangles en haut a droite
	ofSetColor(179, 204, 255);
	for (int i = 0; i < jeu.vies; i++) {
		float x = ofGetWidth() - 30 - i * 25;
		float y = 30;
		// Y vers le bas : la pointe est en y - 10
		ofDrawTriangle(x, y - 10, x - 7, y + 5, x + 7, y + 5);
	}
}
```

```cpp
void ofApp::dessinerGameOver() {
	float cx = ofGetWidth() / 2.0f;
	float cy = ofGetHeight() / 2.0f;

	// Voile noir semi-transparent (alpha = 153 / 255 = 60 %)
	ofSetColor(0, 0, 0, 153);
	ofDrawRectangle(0, 0, ofGetWidth(), ofGetHeight());

	// Grand X rouge
	float t = 60;
	ofSetColor(255, 26, 26);
	ofSetLineWidth(8);
	ofDrawLine(cx - t, cy - t, cx + t, cy + t);
	ofDrawLine(cx - t, cy + t, cx + t, cy - t);

	// Texte
	ofDrawBitmapStringHighlight("GAME OVER - Score: " + ofToString(jeu.score),
		cx - 90, cy + 100);
	ofDrawBitmapStringHighlight("R pour recommencer", cx - 72, cy + 130);
}
```

Les vies s'affichent en haut à droite et disparaissent une à une ; à la troisième, l'écran de fin.

Dans `draw()`, `pos` est un nom court pour `jeu.vaisseauPos`, rien de plus. Le score quitte `draw()` pour `dessinerHud()`. Et après `camera.end()`, on est revenu au repère 2D de Code et pixels : (0, 0) en haut à gauche, Y vers le **bas**, en pixels.

Le **HUD** (*head-up display*, l'affichage tête haute des avions) : le score, comme au cours V4, puis un petit triangle par vie, de la couleur du corps du vaisseau. Ils partent du bord droit et vont vers la gauche, un tous les 25 pixels. Comme Y va vers le bas, la pointe est **en haut**, en `y - 10`. `ofDrawTriangle` prend trois points en pixels : la géométrie 2D de Code et pixels.

L'écran de fin se dessine en trois couches. D'abord un voile noir sur toute la fenêtre, avec un alpha de 153 sur 255 : la scène figée reste visible dessous. Puis un grand X rouge et épais : les deux diagonales d'un carré de 120 pixels centré sur l'écran. Enfin le texte : `ofDrawBitmapStringHighlight` écrit en blanc sur un fond noir, lisible sur n'importe quoi.

> **Essaie** : passe l'alpha du voile à 255, puis à 50. Puis dessine les vies en cercles au lieu de triangles.

## 6. Étape 6 — recommencer

Dans `ofApp.h`, ajoute maintenant la ligne mise de côté à l'étape 2, sous `mousePressed` :

```cpp
	void keyPressed(int key) override;
```

Et dans `ofApp.cpp` :

```cpp
void ofApp::keyPressed(int key) {
	if ((key == 'r' || key == 'R') && jeu.gameOver) {
		jeu = Jeu();  // nouvelle partie = nouvel etat
	}
}
```

Perds, appuie sur R : une partie neuve.

La touche R, minuscule ou majuscule (`||`, « ou »), et seulement en game over (`&&`, « et ») — cours 06 bis. Puis toute la magie tient dans `jeu = Jeu();` : on crée un `Jeu` **tout neuf** — son constructeur s'exécute, score à 0, trois vies, d'autres étoiles — et on le met à la place de l'ancien. La caméra et les meshes, eux, ne bougent pas.

C'est tout l'intérêt d'avoir séparé l'**état** des **ressources** : sans la `struct`, il aurait fallu remettre à zéro chaque variable à la main, une par une, sans en oublier.

> **Essaie** : retire `&& jeu.gameOver` et appuie sur R en pleine partie. Remets-le.

## Exercices

1. **Lire avant de lancer** — la fenêtre fait 800 pixels de large. Avec trois vies, quel est le x de la pointe de chacun des trois triangles ? Que se passe-t-il si on clique pendant le game over ? Si on appuie sur R pendant la partie ?

2. **Une vie de plus** — tous les 1000 points, le joueur gagne une vie. Où placer le test, sachant que le score n'augmente qu'à un seul endroit du code ?

3. **Le meilleur score** — affiche le meilleur score de la session dans le HUD et sur l'écran de fin. Il doit survivre à R : faut-il le ranger dans `Jeu` ou dans `ofApp` ? Pourquoi ?

4. **Le bug des vies** *(plus costaud)* — relis l'étape 4 : que vaut `jeu.vies` si **deux** ennemis percutent le vaisseau dans la même frame alors qu'il ne lui reste qu'une vie ? Est-ce visible à l'écran avec le HUD actuel ? Affiche les vies en chiffres pour le vérifier (fais apparaître les ennemis bien plus souvent pour provoquer la situation), puis corrige la fonction pour que les vies ne passent jamais sous zéro.

## Ce qu'il faut retenir

- Séparer l'**état** (ce qui change pendant la partie, dans une `struct`) des **ressources** (caméra, meshes, créés une fois).
- Recommencer = recréer l'état : `jeu = Jeu();`. Le **constructeur** de la `struct` s'exécute à chaque création.
- Après un déménagement, le compilateur liste chaque endroit à corriger : ses erreurs sont une liste de tâches.
- `return` en tête d'`update()` : en game over, plus rien ne bouge.
- Une seule liste à filtrer : on la reconstruit dans la même boucle, sans marquer.
- Le HUD se dessine après `camera.end()`, en pixels, Y vers le bas ; l'alpha d'`ofSetColor` fait un voile.
