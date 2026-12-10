#pragma once
#include "ofMain.h"

// Etape 5 — Le jeu complet
// Vies, game over, HUD, redemarrage. Tout l'etat du jeu
// est regroupe dans une struct Jeu.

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
