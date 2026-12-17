#pragma once
#include "ofMain.h"

// Etape 0E — Le trajet d'un sommet
// Les coordonnees du sommet 3 du cube A, dans chaque repere.

class ofApp : public ofBaseApp {
public:
	void setup() override;
	void update() override;
	void draw() override;
	void keyPressed(int key) override;

private:
	void dessinerCube(glm::mat4 model, glm::mat4 view, glm::mat4 projection,
		ofColor couleur);
	void dessinerGrille(glm::mat4 view, glm::mat4 projection);
	void afficherMatrice(std::string nom, glm::mat4 m, float x, float y);
	void afficherTrajet(glm::mat4 model, glm::mat4 view, glm::mat4 projection,
		float x, float y);

	float camAngle = 0.0f;
	float camHauteur = 3.0f;
	float camDistance = 8.0f;
	bool ortho = false;
};
