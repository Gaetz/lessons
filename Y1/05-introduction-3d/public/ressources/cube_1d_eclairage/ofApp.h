#pragma once
#include "ofMain.h"

// Exercice 1D — Eclairage et rotation auto
// Normales par face + ofLight. Clic maintenu = rotation automatique.

class ofApp : public ofBaseApp {
public:
	void setup() override;
	void update() override;
	void draw() override;

private:
	void dessinerAxes(float longueur);

	ofCamera camera;
	ofLight lumiere;
	ofMesh faces;   // 24 sommets : position + couleur + normale
	ofMesh aretes;

	float angleAuto = 0.0f;
};
