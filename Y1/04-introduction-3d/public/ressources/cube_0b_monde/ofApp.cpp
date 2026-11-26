#include "ofApp.h"
#include "glm/gtc/matrix_transform.hpp"

// =============================================
// Etape 0B — Objet -> Monde (matrice MODEL)
// =============================================
// La matrice MODEL (ou WORLD) place l'objet dans la scene :
//   - ou ?           translation  glm::translate
//   - oriente comment ? rotation  glm::rotate
//   - quelle taille ?  echelle    glm::scale
//
//   sommet_monde = model * sommet_objet
//
// Le meme objet (les memes 8 sommets) peut etre place plusieurs
// fois dans le monde : il suffit d'une matrice model par instance.
// Ici : cube A a gauche, cube B a droite, plus petit.
//
// ORDRE DES TRANSFORMATIONS
// model = T * R * S  s'applique au sommet de DROITE a GAUCHE :
//   d'abord l'echelle, puis la rotation, puis la translation.
// Exercice : inverser translate et rotate pour le cube B.
// Il ne tourne plus sur lui-meme, il tourne AUTOUR de l'origine.
//
// L'affichage est toujours naif (on ignore z), mais comme le cube
// tourne, ses sommets bougent en x et y : on voit enfin du volume.

static const glm::vec3 SOMMETS[8] = {
	{-1, -1,  1}, { 1, -1,  1}, {-1,  1,  1}, { 1,  1,  1},
	{-1, -1, -1}, { 1, -1, -1}, {-1,  1, -1}, { 1,  1, -1},
};

static const int ARETES[12][2] = {
	{0, 1}, {1, 3}, {3, 2}, {2, 0},
	{4, 5}, {5, 7}, {7, 6}, {6, 4},
	{0, 4}, {1, 5}, {2, 6}, {3, 7},
};

constexpr float ECHELLE = 80.0f;
constexpr int SOMMET_SUIVI = 3;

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

static std::string formater(const glm::vec4& v) {
	return "(" + formater(v.x) + " " + formater(v.y) + " "
		+ formater(v.z) + " " + formater(v.w) + ")";
}

void ofApp::setup() {
	ofSetFrameRate(60);
	ofBackground(26, 26, 31);
}

void ofApp::draw() {
	// =========================================
	// Cube A : a gauche, tourne avec la souris
	// =========================================
	float angleY = ofMap(ofGetMouseX(), 0, ofGetWidth(), -180, 180);
	float angleX = ofMap(ofGetMouseY(), 0, ofGetHeight(), -180, 180);

	glm::mat4 modelA(1.0f);  // identite : "ne fait rien"
	modelA = glm::translate(modelA, glm::vec3(-2, 0, 0));
	modelA = glm::rotate(modelA, glm::radians(angleY), glm::vec3(0, 1, 0));
	modelA = glm::rotate(modelA, glm::radians(angleX), glm::vec3(1, 0, 0));

	// =========================================
	// Cube B : a droite, deux fois plus petit,
	// tourne tout seul (angle en radians)
	// =========================================
	glm::mat4 modelB(1.0f);
	modelB = glm::translate(modelB, glm::vec3(2.5f, 0, 0));
	modelB = glm::rotate(modelB, ofGetElapsedTimef(), glm::vec3(0, 1, 0));
	modelB = glm::scale(modelB, glm::vec3(0.5f));

	// --- Axes du MONDE ---
	glm::vec2 origine = versEcranNaif(glm::vec3(0, 0, 0));
	glm::vec2 axeX = versEcranNaif(glm::vec3(1, 0, 0));
	glm::vec2 axeY = versEcranNaif(glm::vec3(0, 1, 0));
	ofSetLineWidth(2);
	ofSetColor(255, 0, 0);
	ofDrawLine(origine.x, origine.y, axeX.x, axeX.y);
	ofSetColor(0, 255, 0);
	ofDrawLine(origine.x, origine.y, axeY.x, axeY.y);

	// --- Les deux instances du meme cube ---
	dessinerCube(modelA, ofColor(255));
	dessinerCube(modelB, ofColor(100, 180, 255));

	// --- Informations ---
	ofSetColor(200);
	ofDrawBitmapString("ETAPE 0B - Objet -> Monde (MODEL)", 20, 30);
	afficherMatrice("MODEL du cube A", modelA, 20, 60);

	glm::vec4 local(SOMMETS[SOMMET_SUIVI], 1.0f);
	glm::vec4 monde = modelA * local;
	float y = ofGetHeight() - 50;
	ofSetColor(255, 200, 0);
	ofDrawBitmapString("Sommet " + ofToString(SOMMET_SUIVI) + " du cube A (cercle jaune)", 20, y);
	ofSetColor(200);
	ofDrawBitmapString("objet          " + formater(local), 20, y + 14);
	ofDrawBitmapString("monde = M * p  " + formater(monde), 20, y + 28);

	ofSetColor(255, 200, 0);
	glm::vec2 p = versEcranNaif(glm::vec3(monde));
	ofNoFill();
	ofDrawCircle(p.x, p.y, 8);
	ofFill();
}

void ofApp::dessinerCube(const glm::mat4& model, const ofColor& couleur) {
	glm::vec2 ecran[8];
	for (int i = 0; i < 8; i++) {
		// Objet -> Monde
		// On ajoute w = 1 : coordonnees homogenes.
		// C'est ce 1 qui permet a la matrice 4x4 de faire
		// aussi les translations.
		glm::vec4 monde = model * glm::vec4(SOMMETS[i], 1.0f);

		// Monde -> Ecran (naif)
		ecran[i] = versEcranNaif(glm::vec3(monde));
	}

	ofSetColor(couleur);
	ofSetLineWidth(2);
	for (int i = 0; i < 12; i++) {
		glm::vec2 a = ecran[ARETES[i][0]];
		glm::vec2 b = ecran[ARETES[i][1]];
		ofDrawLine(a.x, a.y, b.x, b.y);
	}
}

void ofApp::afficherMatrice(const std::string& nom, const glm::mat4& m, float x, float y) {
	ofSetColor(200);
	ofDrawBitmapString(nom, x, y);
	// glm range ses matrices par COLONNE : m[colonne][ligne]
	for (int ligne = 0; ligne < 4; ligne++) {
		std::string texte;
		for (int col = 0; col < 4; col++) {
			texte += formater(m[col][ligne]) + " ";
		}
		ofDrawBitmapString(texte, x, y + 16 + ligne * 14);
	}
	// La derniere colonne contient la translation (-2, 0, 0)
}
