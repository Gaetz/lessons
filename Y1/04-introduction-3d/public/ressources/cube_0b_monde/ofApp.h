#pragma once
#include "ofMain.h"

// Etape 0B — Objet -> Monde (matrice MODEL)
// Le meme cube place deux fois dans le monde,
// avec deux matrices model differentes.

class ofApp : public ofBaseApp {
public:
	void setup() override;
	void draw() override;

private:
	void dessinerCube(glm::mat4 model, ofColor couleur);
	void afficherMatrice(std::string nom, glm::mat4 m, float x, float y);
};
