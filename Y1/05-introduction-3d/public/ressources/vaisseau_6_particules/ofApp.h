#pragma once
#include "ofMain.h"

// Etape 6 — Finitions : particules
// Explosions rouges quand un ennemi est detruit,
// bleues quand le joueur est touche.

// Une particule : position, vitesse, duree de vie, couleur
struct Particule {
	glm::vec3 pos;
	glm::vec3 vit;
	int vie;
	ofFloatColor couleur;
};

struct Jeu {
	glm::vec3 vaisseauPos{0, 0, 0};
	std::vector<glm::vec3> tirs;
	std::vector<glm::vec3> ennemis;
	std::vector<glm::vec3> etoiles;
	std::vector<Particule> particules;  // NOUVEAU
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
