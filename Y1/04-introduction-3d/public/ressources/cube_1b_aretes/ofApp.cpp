#include "ofApp.h"

// =============================================
// Exercice 1B — Les aretes du cube
// =============================================
// Concepts :
//   - Une forme 3D = une liste de sommets
//   - Indexation : on definit chaque sommet une fois,
//     puis on le reference par son numero
//   - ofMesh : un tableau de sommets + un tableau d'indices.
//     C'est l'equivalent d'un VBO + IBO (le "VAO" d'OpenGL moderne).
//   - OF_PRIMITIVE_LINES : les indices sont lus 2 par 2 -> segments
//
// Resultat : un cube en fil de fer (wireframe)

// =============================================
// DONNEES DU CUBE
// =============================================
//
//     6--------7        Y
//    /|       /|        |
//   2--------3 |        |
//   | |      | |        +--- X
//   | 4------|-5       /
//   |/       |/       Z
//   0--------1
//

static const glm::vec3 SOMMETS[8] = {
	{-1, -1,  1},  // 0 : avant bas gauche
	{ 1, -1,  1},  // 1 : avant bas droit
	{-1,  1,  1},  // 2 : avant haut gauche
	{ 1,  1,  1},  // 3 : avant haut droit
	{-1, -1, -1},  // 4 : arriere bas gauche
	{ 1, -1, -1},  // 5 : arriere bas droit
	{-1,  1, -1},  // 6 : arriere haut gauche
	{ 1,  1, -1},  // 7 : arriere haut droit
};

// Les 12 aretes : paires (indice_debut, indice_fin)
static const int ARETES[12][2] = {
	// face avant
	{0, 1}, {1, 3}, {3, 2}, {2, 0},
	// face arriere
	{4, 5}, {5, 7}, {7, 6}, {6, 4},
	// liens avant-arriere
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

	// --- Construction du mesh des aretes ---
	// On le construit UNE fois dans setup, pas a chaque frame.
	aretes.setMode(OF_PRIMITIVE_LINES);

	// 1. Les 8 sommets
	for (int i = 0; i < 8; i++) {
		aretes.addVertex(SOMMETS[i]);
	}

	// 2. Les 24 indices (12 aretes x 2 extremites)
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

	// Le mesh n'a pas de couleurs par sommet :
	// il utilise la couleur courante (ofSetColor)
	ofSetColor(255);
	ofSetLineWidth(2);
	aretes.draw();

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
