#include "ofApp.h"

// =============================================
// Exercice 1A — La fenetre vide
// =============================================
// Concepts :
//   - ofCamera : projection perspective + position de la camera
//   - ofEnableDepthTest : le Z-buffer
//   - ofRotateDeg : tourner la scene
//   - ofDrawLine en 3D : dessiner des segments
//
// Lien avec les etapes 0A a 0D : openFrameworks construit
// les memes matrices pour nous.
//   ofRotateDeg / ofTranslate / ofScale  -> matrice MODEL
//   camera.setPosition + camera.lookAt   -> matrice VIEW (glm::lookAt)
//   camera.setFov / setNearClip / ...    -> matrice PROJECTION (glm::perspective)
//   camera.begin() envoie VIEW et PROJECTION a OpenGL, et c'est
//   la carte graphique qui fait la division par w et le viewport.
//
// Note : openFrameworks efface l'ecran (couleur ET profondeur)
// automatiquement au debut de chaque frame. En pygame, on
// devait appeler glClear nous-memes.

void ofApp::setup() {
	ofSetFrameRate(60);
	ofBackground(26, 26, 31);

	// --- Projection perspective ---
	// Equivalent de gluPerspective(45, ratio, 0.1, 50).
	// Le ratio largeur/hauteur est calcule automatiquement.
	camera.setFov(45);
	camera.setNearClip(0.1f);
	camera.setFarClip(50.0f);

	// --- Position de la camera ---
	// En pygame on faisait glTranslatef(0, 0, -6) : on reculait le monde.
	// Ici on place une camera en z = 6 qui regarde l'origine.
	// C'est la meme chose : ofCamera calcule la matrice de vue,
	// qui est l'inverse de la transformation de la camera.
	camera.setPosition(0, 0, 6);
	camera.lookAt(glm::vec3(0, 0, 0));
}

void ofApp::draw() {
	ofEnableDepthTest();

	// Tout ce qui est dessine entre begin() et end()
	// passe par la projection et la vue de la camera.
	camera.begin();

	// --- Rotation interactive avec la souris ---
	// ofMap convertit une plage de valeurs en une autre :
	// [0, largeur] pixels  ->  [-180, 180] degres
	float angleY = ofMap(ofGetMouseX(), 0, ofGetWidth(), -180, 180);
	float angleX = ofMap(ofGetMouseY(), 0, ofGetHeight(), -180, 180);
	ofRotateDeg(angleY, 0, 1, 0);  // autour de l'axe Y
	ofRotateDeg(angleX, 1, 0, 0);  // autour de l'axe X

	dessinerAxes(3.0f);

	camera.end();
	ofDisableDepthTest();
}

void ofApp::dessinerAxes(float longueur) {
	// Convention : X = rouge, Y = vert, Z = bleu
	ofSetLineWidth(2);

	ofSetColor(255, 0, 0);
	ofDrawLine(glm::vec3(0, 0, 0), glm::vec3(longueur, 0, 0));

	ofSetColor(0, 255, 0);
	ofDrawLine(glm::vec3(0, 0, 0), glm::vec3(0, longueur, 0));

	ofSetColor(0, 0, 255);
	ofDrawLine(glm::vec3(0, 0, 0), glm::vec3(0, 0, longueur));
}
