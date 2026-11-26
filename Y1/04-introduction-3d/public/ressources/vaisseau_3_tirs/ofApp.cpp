#include "ofApp.h"

// =============================================
// Etape 3 — Les tirs
// =============================================
// Concepts :
//   - std::vector : une liste dont la taille change
//   - Le pattern de base de tout jeu, a chaque frame :
//       1. mettre a jour chaque objet (deplacer)
//       2. nettoyer (supprimer ceux qui ne servent plus)
//   - ofRemove(liste, condition) : supprime tous les elements
//     pour lesquels la condition est vraie.
//     (C'est un raccourci pour l'idiome C++ erase + remove_if.)

constexpr float ZONE_DEPLACEMENT = 8.0f;
constexpr float VITESSE_TIR = 0.8f;  // unites par frame

static const std::vector<glm::vec3> VAISSEAU_CORPS = {
	{ 0.0f,  0.0f, -1.5f}, {-0.5f, -0.2f,  0.5f}, { 0.5f, -0.2f,  0.5f},
	{ 0.0f,  0.0f, -1.5f}, {-0.5f, -0.2f,  0.5f}, { 0.0f,  0.3f,  0.5f},
	{ 0.0f,  0.0f, -1.5f}, { 0.5f, -0.2f,  0.5f}, { 0.0f,  0.3f,  0.5f},
	{-0.5f, -0.2f,  0.5f}, { 0.5f, -0.2f,  0.5f}, { 0.0f,  0.3f,  0.5f},
};

static const std::vector<glm::vec3> VAISSEAU_AILES = {
	{-0.5f, -0.2f,  0.5f}, {-1.5f, -0.3f,  0.7f}, {-0.3f, -0.2f, -0.3f},
	{ 0.5f, -0.2f,  0.5f}, { 1.5f, -0.3f,  0.7f}, { 0.3f, -0.2f, -0.3f},
};

static ofMesh creerMeshTriangles(const std::vector<glm::vec3>& sommets) {
	ofMesh mesh;
	mesh.setMode(OF_PRIMITIVE_TRIANGLES);
	for (const glm::vec3& s : sommets) {
		mesh.addVertex(s);
	}
	return mesh;
}

// =============================================
// SETUP / UPDATE / DRAW
// =============================================

void ofApp::setup() {
	ofSetFrameRate(60);
	ofBackground(5, 3, 20);
	ofHideCursor();

	camera.setFov(60);
	camera.setNearClip(0.1f);
	camera.setFarClip(200.0f);

	for (int i = 0; i < 300; i++) {
		etoiles.push_back(glm::vec3(
			ofRandom(-20, 20), ofRandom(-20, 20), ofRandom(-100, 0)));
	}

	meshCorps = creerMeshTriangles(VAISSEAU_CORPS);
	meshAiles = creerMeshTriangles(VAISSEAU_AILES);
}

void ofApp::update() {
	frame++;

	// --- Vaisseau ---
	float cibleX = ofMap(ofGetMouseX(), 0, ofGetWidth(), -ZONE_DEPLACEMENT, ZONE_DEPLACEMENT);
	float cibleY = ofMap(ofGetMouseY(), 0, ofGetHeight(), ZONE_DEPLACEMENT, -ZONE_DEPLACEMENT);
	vaisseauPos = glm::mix(vaisseauPos, glm::vec3(cibleX, cibleY, 0), 0.08f);

	// --- Tirs ---
	// 1. Deplacer : chaque tir avance vers le fond (Z negatif).
	//    Le & est important : on modifie le tir DANS la liste,
	//    pas une copie.
	for (glm::vec3& t : tirs) {
		t.z -= VITESSE_TIR;
	}

	// 2. Nettoyer : supprimer les tirs trop loin
	ofRemove(tirs, [](const glm::vec3& t) {
		return t.z < -80.0f;
	});
}

void ofApp::mousePressed(int x, int y, int button) {
	// Nouveau tir : il part du vaisseau, un peu devant
	tirs.push_back(vaisseauPos + glm::vec3(0, 0, -1.0f));
}

void ofApp::draw() {
	ofEnableDepthTest();

	camera.setPosition(vaisseauPos.x * 0.3f, vaisseauPos.y * 0.3f + 2.0f, 12.0f);
	camera.lookAt(glm::vec3(0, 0, -20));

	camera.begin();
	dessinerEtoiles();
	dessinerVaisseau();
	dessinerTirs();
	camera.end();

	ofDisableDepthTest();
}

void ofApp::dessinerTirs() {
	// Chaque tir est un segment lumineux allonge vers l'arriere
	ofSetColor(0, 255, 77);
	ofSetLineWidth(3);
	for (const glm::vec3& t : tirs) {
		ofDrawLine(t, t + glm::vec3(0, 0, 0.8f));
	}
}

void ofApp::dessinerVaisseau() {
	ofPushMatrix();
	ofTranslate(vaisseauPos);
	ofRotateDeg(-vaisseauPos.x * 3.0f, 0, 0, 1);

	ofSetLineWidth(1.5f);
	ofSetColor(179, 204, 255);
	meshCorps.drawFaces();
	ofSetColor(102, 153, 255);
	meshCorps.drawWireframe();
	meshAiles.drawFaces();

	ofPopMatrix();
}

void ofApp::dessinerEtoiles() {
	float defilement = frame * 0.2f;
	meshEtoiles.clear();
	meshEtoiles.setMode(OF_PRIMITIVE_POINTS);
	for (const glm::vec3& e : etoiles) {
		float z = fmod(e.z + defilement, 100.0f);
		if (z < 0) {
			z += 100.0f;
		}
		meshEtoiles.addVertex(glm::vec3(e.x, e.y, z - 100.0f));
	}
	ofSetColor(255);
	glPointSize(2.0f);
	meshEtoiles.draw();
}
