#pragma once
#include "ofMain.h"

// Exercice 1B — Les aretes du cube
// 8 sommets + 12 aretes indexees, stockes dans un ofMesh.

class ofApp : public ofBaseApp {
public:
	void setup() override;
	void draw() override;

private:
	void dessinerAxes(float longueur);

	ofCamera camera;
	ofMesh aretes;  // sommets + indices des 12 segments
};
