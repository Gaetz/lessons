#include "ofApp.h"

// =============================================
// Exercice 1D — Eclairage et rotation auto
// =============================================
// Concepts :
//   - Sans lumiere, un objet 3D parait plat.
//   - Normale : vecteur perpendiculaire a la face, pointant
//     vers l'exterieur. OpenGL compare la direction de la
//     lumiere et la normale pour calculer la luminosite.
//   - La normale est un ATTRIBUT DE SOMMET, comme la couleur.
//     C'est une raison de plus pour dupliquer les sommets
//     par face (24 sommets) : un coin du cube a 3 normales
//     differentes selon la face a laquelle il appartient.
//   - ofLight + ofEnableLighting
//
// Resultat : un cube eclaire avec ombres douces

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

static const int FACES[6][4] = {
	{0, 1, 3, 2},  // avant
	{5, 4, 6, 7},  // arriere
	{1, 5, 7, 3},  // droite
	{4, 0, 2, 6},  // gauche
	{2, 3, 7, 6},  // haut
	{4, 5, 1, 0},  // bas
};

// Une normale par face, perpendiculaire et vers l'exterieur
static const glm::vec3 NORMALES[6] = {
	{ 0,  0,  1},  // avant
	{ 0,  0, -1},  // arriere
	{ 1,  0,  0},  // droite
	{-1,  0,  0},  // gauche
	{ 0,  1,  0},  // haut
	{ 0, -1,  0},  // bas
};

static const ofFloatColor COULEURS_FACES[6] = {
	{0.3f, 0.6f, 1.0f}, {1.0f, 0.3f, 0.3f}, {0.3f, 1.0f, 0.3f},
	{1.0f, 1.0f, 0.3f}, {1.0f, 0.5f, 0.0f}, {0.7f, 0.3f, 1.0f},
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

	// --- Mesh des faces avec normales ---
	faces.setMode(OF_PRIMITIVE_TRIANGLES);
	for (int f = 0; f < 6; f++) {
		int base = faces.getNumVertices();
		for (int i = 0; i < 4; i++) {
			faces.addVertex(SOMMETS[FACES[f][i]]);
			faces.addColor(COULEURS_FACES[f]);
			faces.addNormal(NORMALES[f]);  // NOUVEAU
		}
		faces.addIndex(base + 0);
		faces.addIndex(base + 1);
		faces.addIndex(base + 2);
		faces.addIndex(base + 0);
		faces.addIndex(base + 2);
		faces.addIndex(base + 3);
	}

	// --- Mesh des aretes ---
	aretes.setMode(OF_PRIMITIVE_LINES);
	for (int i = 0; i < 8; i++) {
		aretes.addVertex(SOMMETS[i]);
	}
	for (int i = 0; i < 12; i++) {
		aretes.addIndex(ARETES[i][0]);
		aretes.addIndex(ARETES[i][1]);
	}

	// --- Lumiere ---
	// Lumiere ponctuelle (comme une ampoule) placee en haut,
	// a droite, devant. Assez loin pour eclairer le cube
	// presque comme le ferait le soleil.
	// (ofLight sait aussi faire des lumieres directionnelles
	//  avec setDirectional(), orientees via setOrientation.)
	lumiere.setPointLight();
	lumiere.setPosition(4, 6, 8);

	// Couleur principale de la lumiere (blanc)
	lumiere.setDiffuseColor(ofFloatColor(1.0f, 1.0f, 1.0f));

	// Lumiere ambiante faible : les faces a l'ombre
	// ne sont pas completement noires
	lumiere.setAmbientColor(ofFloatColor(0.2f, 0.2f, 0.2f));

	// Pas de reflet brillant, pour rester simple
	lumiere.setSpecularColor(ofFloatColor(0.0f, 0.0f, 0.0f));

	// Avec le renderer par defaut, ofEnableLighting() active
	// GL_COLOR_MATERIAL : la couleur de chaque sommet sert de
	// couleur de materiau.
}

void ofApp::update() {
	// Clic maintenu : rotation automatique
	if (ofGetMousePressed()) {
		angleAuto += 1.0f;
	}
}

void ofApp::draw() {
	ofEnableDepthTest();
	camera.begin();

	if (ofGetMousePressed()) {
		ofRotateDeg(angleAuto, 0, 1, 0);
		ofRotateDeg(angleAuto * 0.7f, 1, 0, 0);
	} else {
		float angleY = ofMap(ofGetMouseX(), 0, ofGetWidth(), -180, 180);
		float angleX = ofMap(ofGetMouseY(), 0, ofGetHeight(), -180, 180);
		ofRotateDeg(angleY, 0, 1, 0);
		ofRotateDeg(angleX, 1, 0, 0);
	}

	// --- Faces eclairees ---
	ofEnableLighting();
	lumiere.enable();
	faces.draw();
	lumiere.disable();
	ofDisableLighting();

	// --- Axes et aretes sans eclairage (couleurs pures) ---
	dessinerAxes(3.0f);

	ofSetColor(255);
	ofSetLineWidth(2);
	ofPushMatrix();
	ofScale(1.002f, 1.002f, 1.002f);  // evite le z-fighting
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
