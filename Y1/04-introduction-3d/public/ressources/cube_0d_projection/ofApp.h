#pragma once
#include "ofMain.h"

// Etape 0D — Vue -> Projection -> Ecran (matrice PROJECTION)
// Perspective, division par w, viewport. Touche O : orthographique.

class ofApp : public ofBaseApp {
public:
	void setup() override;
	void update() override;
	void draw() override;
	void keyPressed(int key) override;

private:
	void dessinerCube(const glm::mat4& model, const glm::mat4& view,
		const glm::mat4& projection, const ofColor& couleur, bool suivreSommet);
	void dessinerGrille(const glm::mat4& view, const glm::mat4& projection);
	void afficherMatrice(const std::string& nom, const glm::mat4& m, float x, float y);
	void afficherTrajet(const glm::mat4& model, const glm::mat4& view,
		const glm::mat4& projection, float x, float y);

	float camAngle = 0.0f;
	float camHauteur = 3.0f;
	float camDistance = 8.0f;
	bool ortho = false;
};
