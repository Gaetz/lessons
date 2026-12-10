#pragma once
#include "ofMain.h"

// Etape 1 — L'espace vide
// Un champ d'etoiles qui defile vers la camera.

class ofApp : public ofBaseApp {
public:
	void setup() override;
	void update() override;
	void draw() override;

private:
	void dessinerEtoiles();

	ofCamera camera;
	std::vector<glm::vec3> etoiles;
	ofMesh meshEtoiles;
	int frame = 0;
};
