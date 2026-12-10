#include "ofApp.h"
#include "glm/gtc/matrix_transform.hpp"

// =============================================
// Etape 0C — Monde -> Vue (matrice VIEW)
// =============================================
// La matrice VIEW exprime le monde du point de vue de la camera :
// apres elle, la camera est a l'origine et regarde vers -Z.
//
//   sommet_vue = view * model * sommet_objet
//
// Il n'existe pas de "camera" dans la carte graphique.
// Deplacer la camera vers la droite revient a deplacer
// le MONDE ENTIER vers la gauche. La matrice view est donc
// l'INVERSE de la matrice qui place la camera dans le monde.
// glm::lookAt calcule directement cet inverse.
//
// Controles :
//   fleches gauche / droite : tourner autour de la scene
//   fleches haut / bas      : monter / descendre
//   W / S                   : avancer / reculer
//
// Observation : W / S ne changent RIEN a l'image !
// Notre affichage naif ignore z, donc la distance a la camera
// n'a aucun effet. C'est ce que va corriger la PROJECTION (0D).

static const glm::vec3 SOMMETS[8] = {
	{-1, -1,  1}, { 1, -1,  1}, {-1,  1,  1}, { 1,  1,  1},
	{-1, -1, -1}, { 1, -1, -1}, {-1,  1, -1}, { 1,  1, -1},
};

static const int ARETES[12][2] = {
	{0, 1}, {1, 3}, {3, 2}, {2, 0},
	{4, 5}, {5, 7}, {7, 6}, {6, 4},
	{0, 4}, {1, 5}, {2, 6}, {3, 7},
};

constexpr float ECHELLE = 50.0f;  // un peu plus petit : la scene est plus grande

static glm::vec2 versEcranNaif(const glm::vec3& p) {
	return glm::vec2(
		ofGetWidth() / 2.0f + p.x * ECHELLE,
		ofGetHeight() / 2.0f - p.y * ECHELLE
	);
}

static std::string formater(float v) {
	std::string s = ofToString(v, 2);
	while (s.size() < 6) {
		s = " " + s;
	}
	return s;
}

void ofApp::setup() {
	ofSetFrameRate(60);
	ofBackground(26, 26, 31);
}

void ofApp::update() {
	if (ofGetKeyPressed(OF_KEY_LEFT))  camAngle -= 1.0f;
	if (ofGetKeyPressed(OF_KEY_RIGHT)) camAngle += 1.0f;
	if (ofGetKeyPressed(OF_KEY_UP))    camHauteur += 0.05f;
	if (ofGetKeyPressed(OF_KEY_DOWN))  camHauteur -= 0.05f;
	if (ofGetKeyPressed('w') || ofGetKeyPressed('W')) camDistance -= 0.1f;
	if (ofGetKeyPressed('s') || ofGetKeyPressed('S')) camDistance += 0.1f;

	camHauteur = ofClamp(camHauteur, -6.0f, 6.0f);
	camDistance = ofClamp(camDistance, 5.0f, 20.0f);
}

void ofApp::draw() {
	// =========================================
	// MODEL : les deux cubes (comme en 0B)
	// =========================================
	glm::mat4 modelA(1.0f);
	modelA = glm::translate(modelA, glm::vec3(-2, 0, 0));

	glm::mat4 modelB(1.0f);
	modelB = glm::translate(modelB, glm::vec3(2.5f, 0, 0));
	modelB = glm::rotate(modelB, ofGetElapsedTimef(), glm::vec3(0, 1, 0));
	modelB = glm::scale(modelB, glm::vec3(0.5f));

	// =========================================
	// VIEW : ou est la camera, que regarde-t-elle ?
	// =========================================
	// La camera tourne en cercle autour de l'origine
	float a = glm::radians(camAngle);
	glm::vec3 cameraPos(
		sin(a) * camDistance,
		camHauteur,
		cos(a) * camDistance
	);

	glm::mat4 view = glm::lookAt(
		cameraPos,            // position de la camera
		glm::vec3(0, 0, 0),   // point regarde
		glm::vec3(0, 1, 0)    // le haut
	);

	// --- Dessin ---
	dessinerGrille(view);
	dessinerCube(modelA, view, ofColor(255));
	dessinerCube(modelB, view, ofColor(100, 180, 255));

	// --- Informations ---
	ofSetColor(200);
	ofDrawBitmapString("ETAPE 0C - Monde -> Vue (VIEW)", 20, 30);
	afficherMatrice("VIEW", view, 20, 60);

	// Preuve que view est l'inverse du placement de la camera :
	// inverse(view) ramene l'origine de la vue (la camera)
	// a sa position dans le monde.
	glm::vec4 retour = glm::inverse(view) * glm::vec4(0, 0, 0, 1);
	float y = ofGetHeight() - 64;
	ofDrawBitmapString("position camera         (" + formater(cameraPos.x) + " "
		+ formater(cameraPos.y) + " " + formater(cameraPos.z) + ")", 20, y);
	ofDrawBitmapString("inverse(view) * (0,0,0) (" + formater(retour.x) + " "
		+ formater(retour.y) + " " + formater(retour.z) + ")", 20, y + 14);
	ofDrawBitmapString("Fleches : tourner / monter.  W/S : distance (aucun effet ici !)",
		20, y + 42);
}

void ofApp::dessinerCube(const glm::mat4& model, const glm::mat4& view, const ofColor& couleur) {
	glm::vec2 ecran[8];
	for (int i = 0; i < 8; i++) {
		glm::vec4 monde = model * glm::vec4(SOMMETS[i], 1.0f);  // objet -> monde
		glm::vec4 vue = view * monde;                           // monde -> vue
		ecran[i] = versEcranNaif(glm::vec3(vue));               // vue -> ecran (naif)
	}

	ofSetColor(couleur);
	ofSetLineWidth(2);
	for (int i = 0; i < 12; i++) {
		glm::vec2 p1 = ecran[ARETES[i][0]];
		glm::vec2 p2 = ecran[ARETES[i][1]];
		ofDrawLine(p1.x, p1.y, p2.x, p2.y);
	}
}

void ofApp::dessinerGrille(const glm::mat4& view) {
	// Un sol en coordonnees MONDE (pas de matrice model) :
	// 11 lignes dans chaque direction, a y = -1.5
	ofSetColor(70);
	ofSetLineWidth(1);
	for (int i = -5; i <= 5; i++) {
		glm::vec2 a = versEcranNaif(glm::vec3(view * glm::vec4(i, -1.5f, -5, 1)));
		glm::vec2 b = versEcranNaif(glm::vec3(view * glm::vec4(i, -1.5f,  5, 1)));
		ofDrawLine(a.x, a.y, b.x, b.y);

		glm::vec2 c = versEcranNaif(glm::vec3(view * glm::vec4(-5, -1.5f, i, 1)));
		glm::vec2 d = versEcranNaif(glm::vec3(view * glm::vec4( 5, -1.5f, i, 1)));
		ofDrawLine(c.x, c.y, d.x, d.y);
	}
}

void ofApp::afficherMatrice(const std::string& nom, const glm::mat4& m, float x, float y) {
	ofSetColor(200);
	ofDrawBitmapString(nom, x, y);
	for (int ligne = 0; ligne < 4; ligne++) {
		std::string texte;
		for (int col = 0; col < 4; col++) {
			texte += formater(m[col][ligne]) + " ";
		}
		ofDrawBitmapString(texte, x, y + 16 + ligne * 14);
	}
}
