#include "ofApp.h"

// =============================================
// Etape 1 — L'espace vide
// =============================================
// Concepts :
//   - ofCamera : projection perspective + point de vue
//   - Des points dans l'espace (std::vector<glm::vec3>)
//   - Un ofMesh en mode OF_PRIMITIVE_POINTS
//
// Resultat : un tunnel d'etoiles (effet "vitesse lumiere")

void ofApp::setup() {
	ofSetFrameRate(60);
	ofBackground(5, 3, 20);

	// Equivalent de gluPerspective(60, ratio, 0.1, 200)
	camera.setFov(60);
	camera.setNearClip(0.1f);
	camera.setFarClip(200.0f);

	// Camera un peu au-dessus et en arriere, qui regarde le fond
	camera.setPosition(0, 2, 12);
	camera.lookAt(glm::vec3(0, 0, -20));

	// 300 etoiles reparties dans un grand volume
	for (int i = 0; i < 300; i++) {
		etoiles.push_back(glm::vec3(
			ofRandom(-20, 20),
			ofRandom(-20, 20),
			ofRandom(-100, 0)
		));
	}
}

void ofApp::update() {
	frame++;
}

void ofApp::draw() {
	ofEnableDepthTest();
	camera.begin();

	dessinerEtoiles();

	camera.end();
	ofDisableDepthTest();
}

void ofApp::dessinerEtoiles() {
	float defilement = frame * 0.2f;

	// On reconstruit le mesh a chaque frame,
	// car la position des etoiles change.
	meshEtoiles.clear();
	meshEtoiles.setMode(OF_PRIMITIVE_POINTS);

	for (const glm::vec3& e : etoiles) {
		// L'etoile avance vers nous, puis se recycle au fond.
		// On veut z dans [-100, 0[.
		// Attention : en C++, fmod garde le signe (fmod(-30, 100) = -30),
		// alors qu'en Python (-30) % 100 = 70. On corrige a la main.
		float z = fmod(e.z + defilement, 100.0f);
		if (z < 0) {
			z += 100.0f;
		}
		z -= 100.0f;

		meshEtoiles.addVertex(glm::vec3(e.x, e.y, z));
	}

	ofSetColor(255);
	glPointSize(2.0f);
	meshEtoiles.draw();
}
