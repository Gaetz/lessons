#pragma once
#include "ofMain.h"

// Etape 3 — Les tirs
// Une liste dynamique de projectiles : ajouter, deplacer, nettoyer.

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
