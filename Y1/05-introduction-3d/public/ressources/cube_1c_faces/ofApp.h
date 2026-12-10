#pragma once
#include "ofMain.h"

// Exercice 1C — Les faces du cube
// 6 faces colorees (12 triangles) + les aretes par dessus.

class ofApp : public ofBaseApp {
public:
	void setup() override;
	void draw() override;

private:
	void dessinerAxes(float longueur);

	ofCamera camera;
	ofMesh faces;   // 24 sommets colores, 36 indices
	ofMesh aretes;  // 8 sommets, 24 indices
};
