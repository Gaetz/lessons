#pragma once
#include "ofMain.h"

// Etape 2 — Le vaisseau
// glm::vec3, controle a la souris avec glm::mix (lerp),
// ofPushMatrix / ofPopMatrix.

class ofApp : public ofBaseApp {
public:
	void setup() override;
	void update() override;
	void draw() override;

private:
	void dessinerEtoiles();
	void dessinerVaisseau();

	ofCamera camera;
	std::vector<glm::vec3> etoiles;
	ofMesh meshEtoiles;
	int frame = 0;

	// Vaisseau
	glm::vec3 vaisseauPos{0, 0, 0};
	ofMesh meshCorps;
	ofMesh meshAiles;
};
