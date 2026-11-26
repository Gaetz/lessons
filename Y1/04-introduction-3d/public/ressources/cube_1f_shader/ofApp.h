#pragma once
#include "ofMain.h"

// Exercice 1F — Model, View, Projection dans un shader
// On calcule les 3 matrices en C++ et on les envoie au GPU.
// Le vertex shader fait : projection * view * model * position

class ofApp : public ofBaseApp {
public:
	void setup() override;
	void update() override;
	void draw() override;

private:
	ofShader shader;
	ofMesh faces;
	ofMesh aretes;
	ofMesh axes;

	float angleAuto = 0.0f;
};
