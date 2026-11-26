#include "ofApp.h"
#include "glm/gtc/matrix_transform.hpp"

// =============================================
// Etape 0D — Vue -> Projection -> Ecran
// =============================================
// Le pipeline complet d'un sommet :
//
//   objet --MODEL--> monde --VIEW--> vue --PROJECTION--> clip
//   clip --division par w--> NDC --viewport--> pixels
//
// PROJECTION : prepare la conversion 3D -> 2D.
//   glm::perspective : les objets loin paraissent plus petits.
//   Le resultat est en coordonnees "clip" (x, y, z, w),
//   ou w vaut la distance du point a la camera.
//
// DIVISION PAR w : x / w, y / w, z / w.
//   C'est ICI que la perspective apparait : plus un point est
//   loin, plus w est grand, plus il se rapproche du centre.
//   Resultat : les NDC, entre -1 et 1 sur chaque axe.
//
// VIEWPORT : NDC [-1, 1] -> pixels [0, largeur] x [0, hauteur].
//
// Touche O : bascule en projection orthographique (glm::ortho).
// Avec les bonnes bornes, elle donne EXACTEMENT l'affichage
// "naif" des etapes 0A a 0C : on faisait deja de l'orthographique
// sans le savoir. En ortho, w vaut toujours 1.
//
// Maintenant W / S (distance de la camera) changent l'image
// en perspective, mais toujours pas en orthographique.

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
constexpr int SOMMET_SUIVI = 3;

// =============================================
// LES DERNIERES ETAPES DU PIPELINE
// =============================================

// Vue -> pixels. Renvoie false si le point est derriere la camera.
// (Un vrai GPU couperait le segment au bord du champ de vision :
//  c'est le "clipping". Ici, on ignore simplement le segment.)
static bool projeter(const glm::vec4& vue, const glm::mat4& projection, glm::vec2& pixel) {
	// La camera regarde vers -Z : un point devant elle a z < 0
	if (vue.z > -0.1f) {
		return false;
	}

	// 1. Projection : vue -> clip
	glm::vec4 clip = projection * vue;

	// 2. Division par w : clip -> NDC
	glm::vec3 ndc = glm::vec3(clip) / clip.w;

	// 3. Viewport : NDC -> pixels (Y inverse)
	pixel.x = (ndc.x + 1.0f) * 0.5f * ofGetWidth();
	pixel.y = (1.0f - ndc.y) * 0.5f * ofGetHeight();
	return true;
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
	dessinerCube(modelA, view, projection, ofColor(255), true);
	dessinerCube(modelB, view, projection, ofColor(100, 180, 255), false);

	// --- Informations ---
	ofSetColor(200);
	ofDrawBitmapString(std::string("ETAPE 0D - Projection : ")
		+ (ortho ? "ORTHOGRAPHIQUE" : "PERSPECTIVE"), 20, 20);
	afficherMatrice("MODEL (cube A)", modelA, 20, 44);
	afficherMatrice("VIEW", view, 290, 44);
	afficherMatrice("PROJECTION", projection, 560, 44);
	afficherTrajet(modelA, view, projection, 20, hauteur - 112);

	ofSetColor(150);
	ofDrawBitmapString("Souris : cube A   Fleches : camera   W/S : distance   O : ortho",
		20, hauteur - 12);
}

void ofApp::dessinerCube(const glm::mat4& model, const glm::mat4& view,
	const glm::mat4& projection, const ofColor& couleur, bool suivreSommet) {

	glm::vec2 ecran[8];
	bool visible[8];
	for (int i = 0; i < 8; i++) {
		glm::vec4 monde = model * glm::vec4(SOMMETS[i], 1.0f);  // objet -> monde
		glm::vec4 vue = view * monde;                           // monde -> vue
		visible[i] = projeter(vue, projection, ecran[i]);       // vue -> pixels
	}

	ofSetColor(couleur);
	ofSetLineWidth(2);
	for (int i = 0; i < 12; i++) {
		int ia = ARETES[i][0];
		int ib = ARETES[i][1];
		if (visible[ia] && visible[ib]) {
			ofDrawLine(ecran[ia].x, ecran[ia].y, ecran[ib].x, ecran[ib].y);
		}
	}

	// Cercle jaune sur le sommet suivi
	if (suivreSommet && visible[SOMMET_SUIVI]) {
		ofSetColor(255, 200, 0);
		ofNoFill();
		ofDrawCircle(ecran[SOMMET_SUIVI].x, ecran[SOMMET_SUIVI].y, 8);
		ofFill();
	}
}

void ofApp::dessinerGrille(const glm::mat4& view, const glm::mat4& projection) {
	ofSetColor(70);
	ofSetLineWidth(1);
	for (int i = -5; i <= 5; i++) {
		glm::vec2 a, b;
		if (projeter(view * glm::vec4(i, -1.5f, -5, 1), projection, a) &&
			projeter(view * glm::vec4(i, -1.5f,  5, 1), projection, b)) {
			ofDrawLine(a.x, a.y, b.x, b.y);
		}
		if (projeter(view * glm::vec4(-5, -1.5f, i, 1), projection, a) &&
			projeter(view * glm::vec4( 5, -1.5f, i, 1), projection, b)) {
			ofDrawLine(a.x, a.y, b.x, b.y);
		}
	}
}

// =============================================
// AFFICHAGE TEXTE
// =============================================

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
}

void ofApp::afficherTrajet(const glm::mat4& model, const glm::mat4& view,
	const glm::mat4& projection, float x, float y) {

	glm::vec4 objet(SOMMETS[SOMMET_SUIVI], 1.0f);
	glm::vec4 monde = model * objet;
	glm::vec4 vue = view * monde;
	glm::vec4 clip = projection * vue;
	glm::vec4 ndc = clip / clip.w;
	glm::vec2 pixel;
	bool visible = projeter(vue, projection, pixel);

	ofSetColor(255, 200, 0);
	ofDrawBitmapString("Trajet du sommet " + ofToString(SOMMET_SUIVI) + " du cube A", x, y);
	ofSetColor(200);
	ofDrawBitmapString("objet              " + formater(objet), x, y + 14);
	ofDrawBitmapString("monde  = M * objet " + formater(monde), x, y + 28);
	ofDrawBitmapString("vue    = V * monde " + formater(vue), x, y + 42);
	ofDrawBitmapString("clip   = P * vue   " + formater(clip), x, y + 56);
	ofDrawBitmapString("NDC    = clip / w  " + formater(ndc), x, y + 70);
	ofDrawBitmapString(visible
		? "pixel              (" + ofToString(pixel.x, 0) + ", " + ofToString(pixel.y, 0) + ")"
		: "pixel              (derriere la camera)", x, y + 84);
}
