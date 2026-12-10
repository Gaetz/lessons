#include "ofApp.h"

// =============================================
// Etape 0A — L'espace objet (ou espace local)
// =============================================
// Un objet 3D est d'abord une liste de sommets, definis
// autour de SON PROPRE centre (0, 0, 0).
// Ces coordonnees ne disent rien de l'endroit ou se trouve
// l'objet dans la scene : c'est juste sa forme.
//
//     6--------7        Y
//    /|       /|        |
//   2--------3 |        |
//   | |      | |        +--- X
//   | 4------|-5       /
//   |/       |/       Z (vers nous)
//   0--------1
//
// Pour l'afficher, on utilise une conversion "naive" :
//   - on oublie z
//   - 1 unite = 80 pixels
//   - (0, 0) au centre de l'ecran, Y vers le haut
// Resultat : les faces avant et arriere se superposent,
// on ne voit qu'un carre. Il faut des transformations
// pour voir que c'est un cube : c'est l'objet des etapes suivantes.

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

static const int ARETES[12][2] = {
	{0, 1}, {1, 3}, {3, 2}, {2, 0},  // face avant
	{4, 5}, {5, 7}, {7, 6}, {6, 4},  // face arriere
	{0, 4}, {1, 5}, {2, 6}, {3, 7},  // liens avant-arriere
};

constexpr float ECHELLE = 80.0f;  // pixels par unite

// Conversion naive : coordonnees 3D -> pixels, en ignorant z.
// Attention : a l'ecran, Y va vers le BAS. On inverse donc y.
static glm::vec2 versEcranNaif(const glm::vec3& p) {
	return glm::vec2(
		ofGetWidth() / 2.0f + p.x * ECHELLE,
		ofGetHeight() / 2.0f - p.y * ECHELLE
	);
}

void ofApp::setup() {
	ofSetFrameRate(60);
	ofBackground(26, 26, 31);
}

void ofApp::draw() {
	// --- Axes ---
	glm::vec2 origine = versEcranNaif(glm::vec3(0, 0, 0));
	glm::vec2 axeX = versEcranNaif(glm::vec3(3, 0, 0));
	glm::vec2 axeY = versEcranNaif(glm::vec3(0, 3, 0));

	ofSetLineWidth(2);
	ofSetColor(255, 0, 0);
	ofDrawLine(origine.x, origine.y, axeX.x, axeX.y);
	ofSetColor(0, 255, 0);
	ofDrawLine(origine.x, origine.y, axeY.x, axeY.y);
	// L'axe Z pointe vers nous : on ne le voit que comme un point
	ofSetColor(0, 0, 255);
	ofDrawCircle(origine.x, origine.y, 4);

	// --- Convertir les 8 sommets en pixels ---
	glm::vec2 ecran[8];
	for (int i = 0; i < 8; i++) {
		ecran[i] = versEcranNaif(SOMMETS[i]);
	}

	// --- Aretes ---
	ofSetColor(255);
	for (int i = 0; i < 12; i++) {
		glm::vec2 a = ecran[ARETES[i][0]];
		glm::vec2 b = ecran[ARETES[i][1]];
		ofDrawLine(a.x, a.y, b.x, b.y);
	}

	// --- Sommets et leurs coordonnees ---
	for (int i = 0; i < 8; i++) {
		ofSetColor(255, 200, 0);
		ofDrawCircle(ecran[i].x, ecran[i].y, 4);

		std::string texte = ofToString(i) + " ("
			+ ofToString(SOMMETS[i].x, 0) + ", "
			+ ofToString(SOMMETS[i].y, 0) + ", "
			+ ofToString(SOMMETS[i].z, 0) + ")";

		// Les sommets avant et arriere tombent au meme pixel :
		// on decale le texte vers le haut (avant) ou le bas (arriere)
		float decalage = (SOMMETS[i].z > 0) ? -10.0f : 20.0f;
		ofDrawBitmapString(texte, ecran[i].x + 8, ecran[i].y + decalage);
	}

	// --- Explications ---
	ofSetColor(200);
	ofDrawBitmapString("ETAPE 0A - Espace objet", 20, 30);
	ofDrawBitmapString("Les sommets sont definis autour du centre de l'objet.", 20, 50);
	ofDrawBitmapString("Affichage naif : on ignore z -> on ne voit qu'un carre.", 20, 66);
}
