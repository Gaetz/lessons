# Cours V6 — Les particules

> **Avant** : cours V5 ; Code et pixels, cours 01 (division entière), 06 bis (`while`) et 15 (`(float)`).
> **Comment travailler** : tu pars de ton programme du cours V5, dans `ofApp.h` et `ofApp.cpp`. `vaisseau_6_particules/ofApp.h` / `ofApp.cpp` : la référence téléchargeable de l'état final. La référence a perdu en route quelques commentaires (dans la classe, `keyPressed()`, le HUD, l'écran de fin) : seul le code compte, garde les tiens.

Un ennemi détruit éclate en un nuage de points rouges ; le vaisseau touché lâche une gerbe bleue ; au game over, il explose pour de bon. Une explosion, ce n'est qu'une vingtaine de petits objets très simples, les **particules** : chacune a une position, une vitesse, une durée de vie et une couleur. Et pour les faire vivre, aucune idée neuve : c'est le schéma des tirs et des ennemis — ajouter, mettre à jour, nettoyer — plus une **transparence** qui suit la vie restante.

![Le vaisseau vient d'être touché : un nuage de points bleus autour de lui, plus que deux vies en haut à droite](../img/v6-particules.png)

Sur l'image, le vaisseau vient d'être percuté : explosion bleue autour de lui, deux vies restantes. Au loin, les points rouges presque effacés d'un ennemi détruit un peu plus tôt.

## 1. Étape 1 — une particule

Dans `ofApp.h`, **avant** `struct Jeu` :

```cpp
// Une particule : position, vitesse, duree de vie, couleur
struct Particule {
	glm::vec3 pos;
	glm::vec3 vit;
	int vie;
	ofFloatColor couleur;
};
```

Dans `struct Jeu`, une liste de plus, sous `etoiles` :

```cpp
	std::vector<glm::vec3> etoiles;
	std::vector<Particule> particules;  // NOUVEAU
	int score = 0;
```

Dans la classe `ofApp`, la partie `private` devient :

```cpp
private:
	void verifierCollisions();
	void creerExplosion(const glm::vec3& position, const ofFloatColor& couleur);
	void mettreAJourParticules();

	void dessinerEtoiles();
	void dessinerVaisseau();
	void dessinerTirs();
	void dessinerEnnemis();
	void dessinerParticules();
	void dessinerHud();
	void dessinerGameOver();

	Jeu jeu;

	ofCamera camera;
	ofMesh meshEtoiles;
	ofMesh meshCorps;
	ofMesh meshAiles;
	ofMesh meshEnnemi;
	ofMesh meshParticules;
};
```

Dans `ofApp.cpp`, sous `CADENCE_SPAWN` :

```cpp
// Parametres des particules
constexpr int PARTICULES_PAR_EXPLOSION = 20;
constexpr int DUREE_VIE_PARTICULE = 40;  // frames
constexpr float VITESSE_PARTICULE = 0.15f;

// Couleurs (les memes que les modeles)
static const ofFloatColor COULEUR_ENNEMI(1.0f, 0.2f, 0.2f);
static const ofFloatColor COULEUR_AILES(0.4f, 0.6f, 1.0f);
static const ofFloatColor COULEUR_CORPS(0.7f, 0.8f, 1.0f);
```

Le programme tourne comme au cours V5 : tout est déclaré, rien n'est encore utilisé.

Une `struct` de quatre champs : **où** est la particule, dans quelle **direction** et à quelle vitesse elle va (`vit`, un vecteur : chaque frame, on l'ajoutera à la position), **combien de temps** il lui reste (`vie`, en frames), et de quelle **couleur** elle est.

`ofFloatColor` est une couleur dont les composantes vont de 0 à 1, alpha compris — plus pratique que 0 à 255 pour calculer une transparence. Les trois couleurs sont celles des modèles, écrites de 0 à 1 : le rouge des ennemis `(255, 51, 51)` devient `(1.0, 0.2, 0.2)`, le bleu des ailes `(102, 153, 255)` devient `(0.4, 0.6, 1.0)` — `102 / 255` donne `0.4`.

La liste des particules fait partie de l'**état** : `jeu = Jeu();` la videra, et une partie neuve ne démarre pas au milieu d'une explosion.

Côté `ofApp`, trois fonctions annoncées et un mesh de plus, `meshParticules` : comme `meshEtoiles`, il sera reconstruit à chaque frame.

> **Essaie** : convertis la couleur du corps `(179, 204, 255)` en 0 à 1 à la main, et compare avec `COULEUR_CORPS`.

## 2. Étape 2 — une direction au hasard

Dans `ofApp.cpp`, sous `creerMeshTriangles` :

```cpp
// =============================================
// PARTICULES
// =============================================

// Direction aleatoire de longueur 1.
// On tire un point dans le cube [-1, 1]^3, on garde seulement
// ceux qui sont dans la sphere de rayon 1 (sinon les coins du
// cube seraient favorises), puis on normalise.
static glm::vec3 directionAleatoire() {
	while (true) {
		glm::vec3 v(ofRandom(-1, 1), ofRandom(-1, 1), ofRandom(-1, 1));
		float longueur = glm::length(v);
		if (longueur > 0.01f && longueur <= 1.0f) {
			return v / longueur;
		}
	}
}
```

Chaque particule d'une explosion part dans sa propre direction. Il faut donc tirer au hasard une **direction** : un vecteur qui peut pointer n'importe où, mais toujours de longueur 1.

La méthode : on tire un point au hasard dans un cube, de −1 à 1 sur chaque axe. On ne le garde **que s'il tombe dans la sphère** de rayon 1 ; sinon, on recommence. Pourquoi ne pas garder tous les points du cube ? Parce que le cube a des coins, qui dépassent de la sphère : il y a plus de place vers les coins, donc plus de directions tirées vers eux, et les explosions seraient plus denses dans ces huit directions-là. La sphère, elle, n'a pas de direction privilégiée.

Puis `v / longueur` : le même sens, mais une longueur de 1. On dit qu'on **normalise** le vecteur. Le `0.01f` évite de diviser par une longueur presque nulle.

`while (true)` (cours 06 bis) a l'air de tourner sans fin, mais le `return` en sort dès qu'un tirage convient — en pratique, très vite.

> **Essaie** : appelle `directionAleatoire()` quelques fois dans `setup()` et affiche `glm::length` du résultat dans la console. Que vaut-elle à chaque fois ?

## 3. Étape 3 — créer les explosions

Sous `directionAleatoire()`, ajoute :

```cpp
void ofApp::creerExplosion(const glm::vec3& position, const ofFloatColor& couleur) {
	for (int i = 0; i < PARTICULES_PAR_EXPLOSION; i++) {
		// Vitesse legerement variable pour un effet plus naturel
		float facteur = ofRandom(0.5f, 1.5f);

		Particule p;
		p.pos = position;
		p.vit = directionAleatoire() * (VITESSE_PARTICULE * facteur);
		p.vie = DUREE_VIE_PARTICULE;
		p.couleur = couleur;
		jeu.particules.push_back(p);
	}
}
```

Puis déclenche-les dans `verifierCollisions()`. Dans la boucle des tirs contre les ennemis, juste après `jeu.score += 100;` et avant le `break` :

```cpp
				// NOUVEAU : explosion rouge a la place de l'ennemi
				creerExplosion(jeu.ennemis[j], COULEUR_ENNEMI);
```

Et dans la boucle des ennemis contre le vaisseau, le `if` devient :

```cpp
		if (glm::distance(jeu.vaisseauPos, e) < DISTANCE_COLLISION * 1.5f) {
			jeu.vies--;
			// NOUVEAU : explosion bleue sur le vaisseau
			creerExplosion(jeu.vaisseauPos, COULEUR_AILES);
			if (jeu.vies <= 0) {
				jeu.gameOver = true;
				// Grande explosion finale (deux salves)
				creerExplosion(jeu.vaisseauPos, COULEUR_CORPS);
				creerExplosion(jeu.vaisseauPos, COULEUR_AILES);
			}
		} else {
```

Rien ne se voit encore : les particules naissent, mais personne ne les dessine.

`creerExplosion` fabrique 20 particules, qui partent toutes du **même point**, chacune dans sa direction. Leur vitesse est `VITESSE_PARTICULE`, multipliée par un `facteur` tiré entre 0.5 et 1.5 : des particules un peu plus lentes, d'autres un peu plus rapides, et le nuage paraît plus naturel qu'une sphère parfaite. Chacune naît avec toute sa vie, 40 frames.

Les déclenchements : un ennemi détruit donne une explosion **rouge** à sa place ; le vaisseau touché, une explosion **bleue** ; et au game over, deux salves de plus, aux couleurs du corps et des ailes.

> **Essaie** : affiche `jeu.particules.size()` dans la console à la fin d'`update()`, et détruis quelques ennemis. De combien la liste grandit-elle à chaque fois ? Diminue-t-elle ?

## 4. Étape 4 — avancer, vieillir, disparaître

Ajoute, sous `creerExplosion` :

```cpp
void ofApp::mettreAJourParticules() {
	for (Particule& p : jeu.particules) {
		p.pos += p.vit;
		p.vie--;
	}
	ofRemove(jeu.particules, [](const Particule& p) { return p.vie <= 0; });
}
```

Et appelle-la tout en haut d'`update()`, **avant** le test du game over :

```cpp
void ofApp::update() {
	// Meme en game over, les particules continuent :
	// l'explosion finale se joue jusqu'au bout.
	mettreAJourParticules();

	if (jeu.gameOver) {
		return;
	}
```

Le reste d'`update()` ne change pas.

Chaque frame, chaque particule avance de sa vitesse et perd une frame de vie ; à 0, elle est supprimée. Tu reconnais le schéma des tirs et des ennemis : mettre à jour (avec le `&`, pour modifier la particule de la liste), puis nettoyer avec `ofRemove`.

La place de l'appel compte. Au game over, le `return` arrête tout le reste ; mais les particules, mises à jour **avant** lui, continuent : l'explosion finale se joue jusqu'au bout sur la scène figée.

Comme tout le reste du module, la vie se compte en **frames** : 40 frames, c'est deux tiers de seconde à 60 images par seconde, mais plus longtemps sur une machine plus lente.

> **Essaie** : garde l'affichage de l'étape 3 : la liste diminue-t-elle, maintenant ? Combien de frames après une explosion revient-elle à 0 ?

## 5. Étape 5 — dessiner les particules

Ajoute la fonction de dessin :

```cpp
void ofApp::dessinerParticules() {
	meshParticules.clear();
	meshParticules.setMode(OF_PRIMITIVE_POINTS);

	for (const Particule& p : jeu.particules) {
		// Opacite proportionnelle a la vie restante :
		// 1.0 a la naissance, 0.0 a la mort
		ofFloatColor c = p.couleur;
		c.a = (float)p.vie / DUREE_VIE_PARTICULE;

		meshParticules.addVertex(p.pos);
		meshParticules.addColor(c);  // une couleur par sommet
	}

	// Le melange alpha est active par defaut dans openFrameworks
	glPointSize(3.0f);
	meshParticules.draw();
}
```

Et dans `draw()`, entre `begin` et `end` :

```cpp
	camera.begin();
	dessinerEtoiles();
	if (!jeu.gameOver) {
		dessinerVaisseau();  // le vaisseau a explose
	}
	dessinerTirs();
	dessinerEnnemis();
	dessinerParticules();  // NOUVEAU (en dernier : elles sont transparentes)
	camera.end();
```

Les explosions apparaissent, et s'effacent doucement.

C'est le mesh de points des étoiles du cours V1, avec une chose en plus : une **couleur par sommet**. `addColor` donne sa couleur au dernier sommet ajouté ; le mesh les dessine chacun de la sienne, sans `ofSetColor`.

L'alpha suit la vie restante : `vie / DUREE_VIE_PARTICULE` vaut 1 à la naissance et 0 à la mort. La particule **s'efface** au lieu de disparaître d'un coup. Le `(float)` est indispensable : `vie` et `DUREE_VIE_PARTICULE` sont deux `int`, et sans lui ce serait une division entière (cours 01), qui vaudrait 0 presque tout le temps. Le mélange alpha est actif par défaut dans openFrameworks : rien d'autre à faire pour la transparence.

Dans `draw()`, les particules sont dessinées en **dernier**, parce qu'elles sont transparentes : elles doivent se poser par-dessus ce qui est déjà à l'écran. Et en game over, plus de vaisseau : il a explosé.

> **Essaie** : retire le `(float)` et regarde les explosions. Puis remets-le, et passe `glPointSize` à 6.

## Exercices

1. **Lire avant de lancer** — au moment du game over, combien de particules naissent d'un coup sur le vaisseau ? Une particule a encore 10 frames de vie : quel est son alpha ? Et si deux ennemis percutent le vaisseau dans la même frame alors qu'il ne lui reste qu'une vie, combien de salves finales part-il ? Relis l'étape 3 avant de répondre.

2. **La gravité** — les particules retombent : dans `mettreAJourParticules()`, diminue un peu `p.vit.y` à chaque frame. Les explosions deviennent des gerbes.

3. **Des étincelles** — chaque tir lâche, en partant, une petite gerbe verte de quelques particules. Ajoute à `creerExplosion` un troisième paramètre, le nombre de particules, avec une valeur par défaut (cours 06 quater) : les appels existants n'ont pas à changer.

4. **Le réacteur** *(plus costaud)* — tant que la partie dure, le vaisseau émet à chaque frame une particule bleue vers l'arrière : sa vitesse va vers les z positifs, avec un peu de hasard, et sa vie est courte. Elle naît à l'arrière du vaisseau (le z de l'arrière est dans le modèle du cours V2). Écris une fonction à part plutôt que de détourner `creerExplosion`.

## Ce qu'il faut retenir

- Une particule : position, vitesse, durée de vie, couleur — une `struct` de quatre champs.
- Une explosion : N particules au même point, chacune dans sa direction, à des vitesses un peu différentes.
- Une direction aléatoire uniforme : tirer dans le cube, garder ce qui est dans la sphère, normaliser (`v / longueur`).
- Le même schéma que les tirs et les ennemis : ajouter, mettre à jour (`pos += vit`, `vie--`), nettoyer.
- L'alpha suit la vie restante : `(float)vie / DUREE` — sans le `(float)`, division entière.
- Une couleur par sommet avec `addColor` ; les objets transparents se dessinent en dernier.
- Ce qui doit continuer en game over se met à jour avant le `return`.
