#pragma once
#include "ofMain.h"

// Etape 0C — Monde -> Vue (matrice VIEW)
// Une camera qui tourne autour de la scene (fleches du clavier).

class ofApp : public ofBaseApp {
public:
	void setup() override;
	void update() override;
	void draw() override;

private:
	void dessinerCube(const glm::mat4& model, const glm::mat4& view, const ofColor& couleur);
	void dessinerGrille(const glm::mat4& view);
	void afficherMatrice(const std::string& nom, const glm::mat4& m, float x, float y);

	// Position de la camera, en coordonnees "orbite"
	float camAngle = 0.0f;     // degres, autour de l'axe Y
	float camHauteur = 3.0f;
	float camDistance = 8.0f;
};
