#pragma once
#include "ofMain.h"

// Exercice 1A — La fenetre vide
// Projection perspective, camera, axes X/Y/Z, rotation a la souris.

class ofApp : public ofBaseApp {
public:
	void setup() override;
	void draw() override;

private:
	void dessinerAxes(float longueur);

	ofCamera camera;
};
