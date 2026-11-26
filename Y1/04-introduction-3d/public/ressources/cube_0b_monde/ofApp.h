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
	void dessinerCube(const glm::mat4& model, const ofColor& couleur);
	void afficherMatrice(const std::string& nom, const glm::mat4& m, float x, float y);
};
