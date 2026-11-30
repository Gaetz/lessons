#include "ofApp.h"
#include "glm/gtc/matrix_transform.hpp"

// =============================================
// Etape 0E — Le trajet d'un sommet
// =============================================
// Le dessin est celui de 0D : on n'y touche pas.
// On ajoute un affichage qui suit UN sommet (le 3 du cube A)
// et donne ses coordonnees dans chaque repere :
//
//   objet --MODEL--> monde --VIEW--> vue --PROJECTION--> clip
//   clip --division par w--> NDC --viewport--> pixels
//
// Le w de chaque ligne raconte la perspective : 1 jusqu'a la vue,
// la distance a la camera en clip, de nouveau 1 en NDC.

static const glm::vec3 SOMMETS[8] = {
	{-1, -1,  1}, { 1, -1,  1}, {-1,  1,  1}, { 1,  1,  1},
	{-1, -1, -1}, { 1, -1, -1}, {-1,  1, -1}, { 1,  1, -1},
};

static const int ARETES[12][2] = {
	{0, 1}, {1, 3}, {3, 2}, {2, 0},
	{4, 5}, {5, 7}, {7, 6}, {6, 4},
	{0, 4}, {1, 5}, {2, 6}, {3, 7},
};

constexpr float ECHELLE = 50.0f;  // pour la projection orthographique
constexpr int SOMMET_SUIVI = 3;   // le sommet dont on affiche le trajet

// =============================================
// LES DERNIERES ETAPES DU PIPELINE
// =============================================

// Le resultat de la projection d'un point : sa position a l'ecran,
// et s'il est visible (false s'il est derriere la camera).
struct PointEcran {
	glm::vec2 pixel;
	bool visible;
};

// Vue -> pixels.
// (Un vrai GPU couperait le segment au bord du champ de vision :
//  c'est le "clipping". Ici, on ignore simplement le segment.)
static PointEcran projeter(glm::vec4 vue, glm::mat4 projection) {
	PointEcran resultat;
	resultat.pixel = glm::vec2(0, 0);
	resultat.visible = false;

	// La camera regarde vers -Z : un point devant elle a z < 0
	if (vue.z > -0.1f) {
		return resultat;
	}

	// 1. Projection : vue -> clip
	glm::vec4 clip = projection * vue;

	// 2. Division par w : clip -> NDC
	glm::vec3 ndc = glm::vec3(clip) / clip.w;

	// 3. Viewport : NDC -> pixels (Y inverse)
	resultat.pixel.x = (ndc.x + 1.0f) * 0.5f * ofGetWidth();
	resultat.pixel.y = (1.0f - ndc.y) * 0.5f * ofGetHeight();
	resultat.visible = true;
	return resultat;
}

static std::string formater(float v) {
	std::string s = ofToString(v, 2);
	while (s.size() < 6) {
		s = " " + s;
	}
	return s;
}

static std::string formater(glm::vec4 v) {
	return "(" + formater(v.x) + " " + formater(v.y) + " "
		+ formater(v.z) + " " + formater(v.w) + ")";
}

// =============================================
// SETUP / UPDATE
// =============================================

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

void ofApp::keyPressed(int key) {
	if (key == 'o' || key == 'O') {
		ortho = !ortho;
	}
}

// =============================================
// DRAW
// =============================================

void ofApp::draw() {
	float largeur = ofGetWidth();
	float hauteur = ofGetHeight();

	// --- MODEL ---
	float angleY = ofMap(ofGetMouseX(), 0, largeur, -180, 180);
	float angleX = ofMap(ofGetMouseY(), 0, hauteur, -180, 180);

	glm::mat4 modelA(1.0f);
	modelA = glm::translate(modelA, glm::vec3(-2, 0, 0));
	modelA = glm::rotate(modelA, glm::radians(angleY), glm::vec3(0, 1, 0));
	modelA = glm::rotate(modelA, glm::radians(angleX), glm::vec3(1, 0, 0));

	glm::mat4 modelB(1.0f);
	modelB = glm::translate(modelB, glm::vec3(2.5f, 0, 0));
	modelB = glm::rotate(modelB, ofGetElapsedTimef(), glm::vec3(0, 1, 0));
	modelB = glm::scale(modelB, glm::vec3(0.5f));

	// --- VIEW ---
	float a = glm::radians(camAngle);
	glm::vec3 cameraPos(sin(a) * camDistance, camHauteur, cos(a) * camDistance);
	glm::mat4 view = glm::lookAt(cameraPos, glm::vec3(0, 0, 0), glm::vec3(0, 1, 0));

	// --- PROJECTION ---
	glm::mat4 projection;
	if (ortho) {
		// Bornes choisies pour retrouver l'affichage naif :
		// la moitie de l'ecran (en pixels) divisee par ECHELLE
		float demiL = largeur / 2.0f / ECHELLE;
		float demiH = hauteur / 2.0f / ECHELLE;
		projection = glm::ortho(-demiL, demiL, -demiH, demiH, 0.1f, 100.0f);
	} else {
		projection = glm::perspective(
			glm::radians(45.0f),   // champ de vision vertical
			largeur / hauteur,     // ratio de l'ecran
			0.1f, 100.0f           // plans proche et lointain
		);
	}

	// --- Dessin ---
	dessinerGrille(view, projection);
	dessinerCube(modelA, view, projection, ofColor(255));
	dessinerCube(modelB, view, projection, ofColor(100, 180, 255));

	// --- Informations ---
	ofSetColor(200);
	ofDrawBitmapString(std::string("ETAPE 0E - Trajet d'un sommet : ")
		+ (ortho ? "ORTHOGRAPHIQUE" : "PERSPECTIVE"), 20, 20);
	afficherMatrice("MODEL (cube A)", modelA, 20, 44);
	afficherMatrice("VIEW", view, 290, 44);
	afficherMatrice("PROJECTION", projection, 560, 44);
	afficherTrajet(modelA, view, projection, 20, hauteur - 112);

	ofSetColor(150);
	ofDrawBitmapString("Souris : cube A   Fleches : camera   W/S : distance   O : ortho",
		20, hauteur - 12);
}

void ofApp::dessinerCube(glm::mat4 model, glm::mat4 view, glm::mat4 projection,
	ofColor couleur) {

	PointEcran ecran[8];
	for (int i = 0; i < 8; i++) {
		glm::vec4 monde = model * glm::vec4(SOMMETS[i], 1.0f);  // objet -> monde
		glm::vec4 vue = view * monde;                           // monde -> vue
		ecran[i] = projeter(vue, projection);                   // vue -> pixels
	}

	ofSetColor(couleur);
	ofSetLineWidth(2);
	for (int i = 0; i < 12; i++) {
		PointEcran a = ecran[ARETES[i][0]];
		PointEcran b = ecran[ARETES[i][1]];
		if (a.visible && b.visible) {
			ofDrawLine(a.pixel.x, a.pixel.y, b.pixel.x, b.pixel.y);
		}
	}
}

void ofApp::dessinerGrille(glm::mat4 view, glm::mat4 projection) {
	ofSetColor(70);
	ofSetLineWidth(1);
	for (int i = -5; i <= 5; i++) {
		PointEcran a = projeter(view * glm::vec4(i, -1.5f, -5, 1), projection);
		PointEcran b = projeter(view * glm::vec4(i, -1.5f,  5, 1), projection);
		if (a.visible && b.visible) {
			ofDrawLine(a.pixel.x, a.pixel.y, b.pixel.x, b.pixel.y);
		}

		PointEcran c = projeter(view * glm::vec4(-5, -1.5f, i, 1), projection);
		PointEcran d = projeter(view * glm::vec4( 5, -1.5f, i, 1), projection);
		if (c.visible && d.visible) {
			ofDrawLine(c.pixel.x, c.pixel.y, d.pixel.x, d.pixel.y);
		}
	}
}

// =============================================
// AFFICHAGE TEXTE
// =============================================

void ofApp::afficherMatrice(std::string nom, glm::mat4 m, float x, float y) {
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
}

// =============================================
// LE TRAJET D'UN SOMMET
// =============================================

void ofApp::afficherTrajet(glm::mat4 model, glm::mat4 view, glm::mat4 projection,
	float x, float y) {

	// Le calcul de dessinerCube, pour un seul sommet,
	// en gardant le resultat de chaque etape
	glm::vec4 objet(SOMMETS[SOMMET_SUIVI], 1.0f);
	glm::vec4 monde = model * objet;
	glm::vec4 vue = view * monde;
	glm::vec4 clip = projection * vue;
	glm::vec4 ndc = clip / clip.w;
	PointEcran ecran = projeter(vue, projection);

	// Un cercle jaune autour du sommet, a l'ecran
	if (ecran.visible) {
		ofSetColor(255, 200, 0);
		ofNoFill();
		ofDrawCircle(ecran.pixel.x, ecran.pixel.y, 8);
		ofFill();
	}

	// Ses coordonnees dans chaque repere
	ofSetColor(255, 200, 0);
	ofDrawBitmapString("Trajet du sommet " + ofToString(SOMMET_SUIVI) + " du cube A",
		x, y);
	ofSetColor(200);
	ofDrawBitmapString("objet              " + formater(objet), x, y + 14);
	ofDrawBitmapString("monde  = M * objet " + formater(monde), x, y + 28);
	ofDrawBitmapString("vue    = V * monde " + formater(vue), x, y + 42);
	ofDrawBitmapString("clip   = P * vue   " + formater(clip), x, y + 56);
	ofDrawBitmapString("NDC    = clip / w  " + formater(ndc), x, y + 70);
	if (ecran.visible) {
		std::string pixel = "(" + ofToString(ecran.pixel.x, 0) + ", "
			+ ofToString(ecran.pixel.y, 0) + ")";
		ofDrawBitmapString("pixel              " + pixel, x, y + 84);
	} else {
		ofDrawBitmapString("pixel              (derriere la camera)", x, y + 84);
	}
}
