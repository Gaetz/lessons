#include "ofApp.h"

// =============================================
// Exercice 1C — Les faces du cube
// =============================================
// Concepts :
//   - Le GPU ne dessine que des TRIANGLES.
//     Un carre (quad) = 2 triangles.
//   - Ordre des sommets (winding order) : anti-horaire
//     vu de l'exterieur -> face avant.
//   - Un sommet = position + attributs (ici une couleur).
//     Le sommet 0 appartient a 3 faces de couleurs differentes :
//     on doit donc le DUPLIQUER, une fois par face.
//     -> 6 faces x 4 sommets = 24 sommets (et pas 8).
//   - Le depth buffer cache automatiquement les faces arriere.
//
// Resultat : un cube colore avec aretes blanches

//     6--------7        Y
//    /|       /|        |
//   2--------3 |        |
//   | |      | |        +--- X
//   | 4------|-5       /
//   |/       |/       Z
//   0--------1

static const glm::vec3 SOMMETS[8] = {
	{-1, -1,  1}, { 1, -1,  1}, {-1,  1,  1}, { 1,  1,  1},
	{-1, -1, -1}, { 1, -1, -1}, {-1,  1, -1}, { 1,  1, -1},
};

// Chaque face : 4 indices, sens anti-horaire vu de l'exterieur
static const int FACES[6][4] = {
	{0, 1, 3, 2},  // avant  (Z+)
	{5, 4, 6, 7},  // arriere (Z-)
	{1, 5, 7, 3},  // droite  (X+)
	{4, 0, 2, 6},  // gauche  (X-)
	{2, 3, 7, 6},  // haut    (Y+)
	{4, 5, 1, 0},  // bas     (Y-)
};

static const ofFloatColor COULEURS_FACES[6] = {
	{0.3f, 0.6f, 1.0f},  // avant  - bleu
	{1.0f, 0.3f, 0.3f},  // arriere - rouge
	{0.3f, 1.0f, 0.3f},  // droite - vert
	{1.0f, 1.0f, 0.3f},  // gauche - jaune
	{1.0f, 0.5f, 0.0f},  // haut   - orange
	{0.7f, 0.3f, 1.0f},  // bas    - violet
};

static const int ARETES[12][2] = {
	{0, 1}, {1, 3}, {3, 2}, {2, 0},
	{4, 5}, {5, 7}, {7, 6}, {6, 4},
	{0, 4}, {1, 5}, {2, 6}, {3, 7},
};

void ofApp::setup() {
	ofSetFrameRate(60);
	ofBackground(26, 26, 31);

	camera.setFov(45);
	camera.setNearClip(0.1f);
	camera.setFarClip(50.0f);
	camera.setPosition(0, 0, 6);
	camera.lookAt(glm::vec3(0, 0, 0));

	// --- Mesh des faces ---
	faces.setMode(OF_PRIMITIVE_TRIANGLES);
	for (int f = 0; f < 6; f++) {
		// Numero du premier sommet de cette face dans le mesh
		int base = faces.getNumVertices();

		// 4 sommets, tous de la couleur de la face
		for (int i = 0; i < 4; i++) {
			faces.addVertex(SOMMETS[FACES[f][i]]);
			faces.addColor(COULEURS_FACES[f]);
		}

		// Le quad a-b-c-d devient 2 triangles : a-b-c et a-c-d
		// (l'ordre anti-horaire est conserve)
		faces.addIndex(base + 0);
		faces.addIndex(base + 1);
		faces.addIndex(base + 2);

		faces.addIndex(base + 0);
		faces.addIndex(base + 2);
		faces.addIndex(base + 3);
	}

	// --- Mesh des aretes (comme en 1B) ---
	aretes.setMode(OF_PRIMITIVE_LINES);
	for (int i = 0; i < 8; i++) {
		aretes.addVertex(SOMMETS[i]);
	}
	for (int i = 0; i < 12; i++) {
		aretes.addIndex(ARETES[i][0]);
		aretes.addIndex(ARETES[i][1]);
	}
}

void ofApp::draw() {
	ofEnableDepthTest();
	camera.begin();

	float angleY = ofMap(ofGetMouseX(), 0, ofGetWidth(), -180, 180);
	float angleX = ofMap(ofGetMouseY(), 0, ofGetHeight(), -180, 180);
	ofRotateDeg(angleY, 0, 1, 0);
	ofRotateDeg(angleX, 1, 0, 0);

	dessinerAxes(3.0f);

	// Faces : le mesh a ses propres couleurs par sommet,
	// ofSetColor n'a donc pas d'effet sur lui.
	faces.draw();

	// Aretes : on les grossit tres legerement (0.2 %).
	// Sinon elles sont exactement a la meme profondeur que les
	// faces et "clignotent" (z-fighting : le Z-buffer n'arrive
	// pas a decider qui est devant).
	ofSetColor(255);
	ofSetLineWidth(2);
	ofPushMatrix();
	ofScale(1.002f, 1.002f, 1.002f);
	aretes.draw();
	ofPopMatrix();

	camera.end();
	ofDisableDepthTest();
}

void ofApp::dessinerAxes(float longueur) {
	ofSetLineWidth(2);
	ofSetColor(255, 0, 0);
	ofDrawLine(glm::vec3(0, 0, 0), glm::vec3(longueur, 0, 0));
	ofSetColor(0, 255, 0);
	ofDrawLine(glm::vec3(0, 0, 0), glm::vec3(0, longueur, 0));
	ofSetColor(0, 0, 255);
	ofDrawLine(glm::vec3(0, 0, 0), glm::vec3(0, 0, longueur));
}
