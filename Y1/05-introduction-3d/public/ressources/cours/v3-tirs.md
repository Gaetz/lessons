# Cours V3 — Les tirs

> **Avant** : cours V2 ; Code et pixels, cours 04 (`std::vector`, `push_back`) et 06 (vitesse).
> **Comment travailler** : tu pars de ton programme du cours V2, dans `ofApp.h` et `ofApp.cpp`. `vaisseau_3_tirs/ofApp.h` / `ofApp.cpp` : la référence téléchargeable de l'état final. La référence a perdu en route quelques commentaires (listes de sommets, `update()`, `dessinerVaisseau()`) : seul le code compte, garde les tiens.

Un clic, et un trait vert part du vaisseau vers le fond du tunnel. Derrière ce geste se cache le schéma de base de **tout jeu vidéo**, à chaque frame : **mettre à jour** chaque objet, puis **nettoyer** ceux qui ne servent plus. L'outil : un `std::vector` dont la taille change sans arrêt — un clic **ajoute**, le temps **déplace**, la distance **supprime**.

![Le vaisseau à gauche, une traînée de tirs verts qui file vers le fond](../img/v3-tirs.png)

Sur l'image, le joueur clique en balayant l'écran : chaque tir garde la position x, y du vaisseau au moment du clic, d'où la traînée courbe.

## 1. Étape 1 — tirer

Dans `ofApp.h`, la classe devient :

```cpp
class ofApp : public ofBaseApp {
public:
	void setup() override;
	void update() override;
	void draw() override;
	void mousePressed(int x, int y, int button) override;

private:
	void dessinerEtoiles();
	void dessinerVaisseau();
	void dessinerTirs();

	ofCamera camera;
	std::vector<glm::vec3> etoiles;
	ofMesh meshEtoiles;
	int frame = 0;

	glm::vec3 vaisseauPos{0, 0, 0};
	ofMesh meshCorps;
	ofMesh meshAiles;

	std::vector<glm::vec3> tirs;  // NOUVEAU : position de chaque tir
};
```

Dans `ofApp.cpp`, sous `ZONE_DEPLACEMENT` :

```cpp
constexpr float VITESSE_TIR = 0.8f;  // unites par frame
```

Ajoute les deux fonctions :

```cpp
void ofApp::mousePressed(int x, int y, int button) {
	// Nouveau tir : il part du vaisseau, un peu devant
	tirs.push_back(vaisseauPos + glm::vec3(0, 0, -1.0f));
}
```

```cpp
void ofApp::dessinerTirs() {
	// Chaque tir est un segment lumineux allonge vers l'arriere
	ofSetColor(0, 255, 77);
	ofSetLineWidth(3);
	for (const glm::vec3& t : tirs) {
		ofDrawLine(t, t + glm::vec3(0, 0, 0.8f));
	}
}
```

Dans `draw()`, un appel de plus, entre `begin` et `end` :

```cpp
	camera.begin();
	dessinerEtoiles();
	dessinerVaisseau();
	dessinerTirs();
	camera.end();
```

Enfin, dans `dessinerVaisseau()`, supprime le second `ofSetColor(102, 153, 255);`, celui qui précède `meshAiles.drawFaces();` : la couleur était déjà la bonne, rien ne change à l'écran.

Lance et clique : des traits verts apparaissent… et restent suspendus dans l'espace, là où le vaisseau était. C'est normal, rien ne les fait encore avancer.

`tirs` est une liste de positions, une par tir en vol, **vide au départ**. `mousePressed` est une fonction d'openFrameworks, comme `setup` ou `draw` : elle est appelée à chaque clic. Ses paramètres `x`, `y`, `button` (où et avec quel bouton on a cliqué) ne servent pas ici : le tir part du vaisseau, pas de la souris. Il naît une unité devant lui, vers le fond : `vaisseauPos + glm::vec3(0, 0, -1.0f)`. Comme elle est marquée `override`, elle doit être déclarée **et** écrite : une déclaration sans corps, et le programme refuse de se construire.

Un tir n'est qu'un point ; on le dessine comme un **segment** vert, de 0.8 de long et 3 pixels d'épaisseur, tourné vers l'arrière (vers les z positifs) : une traînée lumineuse.

> **Essaie** : clique plusieurs fois en déplaçant la souris, puis tourne autour de tes tirs suspendus en bougeant le vaisseau : la caméra qui suit montre bien qu'ils sont en 3D.

## 2. Étape 2 — mettre à jour : les tirs avancent

Remplace `update()` :

```cpp
void ofApp::update() {
	frame++;

	// --- Vaisseau ---
	float cibleX = ofMap(ofGetMouseX(), 0, ofGetWidth(), -ZONE_DEPLACEMENT, ZONE_DEPLACEMENT);
	float cibleY = ofMap(ofGetMouseY(), 0, ofGetHeight(), ZONE_DEPLACEMENT, -ZONE_DEPLACEMENT);
	vaisseauPos = glm::mix(vaisseauPos, glm::vec3(cibleX, cibleY, 0), 0.08f);

	// --- Tirs ---
	// 1. Deplacer : chaque tir avance vers le fond (Z negatif).
	//    Le & est important : on modifie le tir DANS la liste,
	//    pas une copie.
	for (glm::vec3& t : tirs) {
		t.z -= VITESSE_TIR;
	}
}
```

Les tirs filent vers le fond. Deux changements :

- la variable `cible` disparaît : le `glm::vec3` est construit directement dans l'appel à `glm::mix`. Même calcul, une ligne de moins ;
- une boucle fait avancer chaque tir de `VITESSE_TIR` vers les z négatifs.

Regarde le `&` de la boucle. Au cours V1, `const glm::vec3& e` lisait l'étoile de la liste sans la recopier. Ici, pas de `const` : `glm::vec3& t` est **le tir de la liste lui-même**, et `t.z -= VITESSE_TIR` modifie la liste. Sans le `&`, `t` serait une **copie** : on ferait avancer la copie, qui disparaît à la fin du tour de boucle, et le vrai tir ne bougerait pas.

`VITESSE_TIR` est en unités **par frame** : à 30 images par seconde, les tirs iraient deux fois moins vite qu'à 60. C'est la question du delta time (Code et pixels, cours 06), laissée de côté dans ce module.

> **Essaie** : retire le `&` de la boucle, et constate que les tirs ne bougent plus. Remets-le.

## 3. Étape 3 — nettoyer

Complète `update()`, après la boucle des tirs :

```cpp
	// 2. Nettoyer : supprimer les tirs trop loin
	ofRemove(tirs, [](const glm::vec3& t) {
		return t.z < -80.0f;
	});
```

À l'écran, rien ne change : les tirs disparaissaient déjà dans le lointain. Mais avant cette étape, ils continuaient d'exister, invisibles, toujours plus loin : la liste grandissait à chaque clic, et chaque frame déplaçait de plus en plus de tirs que personne ne voit.

`ofRemove(liste, condition)` supprime de la liste **tous les éléments** qui vérifient la condition. La condition s'écrit d'une façon nouvelle, une **lambda** : une petite fonction sans nom, écrite sur place. Ne t'attarde pas sur la syntaxe, lis-la comme une phrase : « supprime les tirs `t` dont le z est inférieur à −80 ». (`ofRemove` est un raccourci d'openFrameworks pour un idiome C++ plus long, `erase` + `remove_if`.)

Voilà le schéma complet, qui reviendra pour les ennemis et les particules :

1. **ajouter** quand il le faut (ici : au clic) ;
2. **mettre à jour** chaque objet, à chaque frame ;
3. **nettoyer** ceux qui ne servent plus.

> **Essaie** : affiche la taille de la liste à la fin d'`update()` — `std::cout << tirs.size() << std::endl;` (cours 04) — et mitraille. Puis mets le `ofRemove` en commentaire et recommence.

## Exercices

1. **Lire avant de lancer** — un tir naît en z = −1 et avance de `VITESSE_TIR` par frame ; il est supprimé dès que z passe sous −80. Combien de frames vit-il ? Combien de secondes, à 60 images par seconde ? Et à 30 ?

2. **Tir double** — chaque clic tire deux traits, un sous chaque aile (les bouts d'aile sont en x = ±1.5 dans le modèle du cours V2). Pourquoi les tirs ne partent-ils plus exactement du bout des ailes quand le vaisseau penche ?

3. **Munitions limitées** — pas plus de 10 tirs en vol en même temps : un clic de trop ne fait rien. Une condition suffit. Puis comment vérifies-tu que ça marche ?

4. **Rafale** *(plus costaud)* — tant que le bouton est enfoncé, le vaisseau tire tout seul, un tir toutes les 6 frames. Il te faudra un `bool` partagé, `mouseReleased` en plus de `mousePressed` (déclarée dans le `.h`, écrite dans le `.cpp`), et dans `update()` le `%` du cours 13 sur `frame`.

## Ce qu'il faut retenir

- Le schéma de tout jeu, à chaque frame : ajouter, **mettre à jour**, puis **nettoyer**.
- Un `std::vector` peut grandir (`push_back`) et rétrécir (`ofRemove`) pendant tout le programme.
- `mousePressed` est appelée à chaque clic ; une fonction `override` déclarée doit aussi être écrite.
- `for (glm::vec3& t : tirs)` : le `&` donne accès à l'élément **de la liste** ; sans lui, on modifie une copie.
- `ofRemove(liste, condition)` supprime tous les éléments qui vérifient la condition ; la condition est une lambda, à lire comme une phrase.
- Les vitesses de ce module sont en unités par frame.
