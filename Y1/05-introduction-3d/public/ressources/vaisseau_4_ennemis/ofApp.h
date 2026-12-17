#pragma once
#include "ofMain.h"

// Etape 4 — Les ennemis et les collisions
// Ennemis qui arrivent du fond, collision tir/ennemi par distance, score.

class ofApp : public ofBaseApp {
public:
	void setup() override;
	void update() override;
	void draw() override;
	void mousePressed(int x, int y, int button) override;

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
