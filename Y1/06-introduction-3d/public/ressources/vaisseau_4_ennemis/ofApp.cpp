#include "ofApp.h"

// =============================================
// Etape 4 — Les ennemis et les collisions
// =============================================
// Concepts :
//   - Apparition reguliere d'ennemis (spawn)
//   - Collision par distance : deux objets se touchent si
//     la distance entre leurs centres est inferieure a un seuil
//     (collision sphere / sphere).
//       glm::distance(a, b) = sqrt((bx-ax)^2 + (by-ay)^2 + (bz-az)^2)

constexpr float ZONE_DEPLACEMENT = 8.0f;
constexpr float VITESSE_TIR = 0.8f;
constexpr float VITESSE_ENNEMI = 0.15f;
constexpr float DISTANCE_COLLISION = 1.2f;
constexpr int CADENCE_SPAWN = 25;  // frames entre deux ennemis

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

// Octaedre : 6 sommets, 8 faces triangulaires.
// Pensez a un diamant : une pyramide en haut, une en bas.
static std::vector<glm::vec3> sommetsOctaedre(float t) {
	glm::vec3 haut(0, t, 0), bas(0, -t, 0);
	glm::vec3 avant(0, 0, t), arriere(0, 0, -t);
	glm::vec3 gauche(-t, 0, 0), droite(t, 0, 0);
	return {
		// pyramide du haut
		haut, avant, droite,    haut, droite, arriere,
		haut, arriere, gauche,  haut, gauche, avant,
		// pyramide du bas
		bas, droite, avant,     bas, arriere, droite,
		bas, gauche, arriere,   bas, avant, gauche,
	};
}

static ofMesh creerMeshTriangles(const std::vector<glm::vec3>& sommets) {
	ofMesh mesh;
	mesh.setMode(OF_PRIMITIVE_TRIANGLES);
	for (const glm::vec3& s : sommets) {
		mesh.addVertex(s);
	}
	return mesh;
}

// =============================================
// SETUP / UPDATE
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
	meshEnnemi = creerMeshTriangles(sommetsOctaedre(0.5f));
}

void ofApp::update() {
	frame++;

	// --- Vaisseau ---
	float cibleX = ofMap(ofGetMouseX(), 0, ofGetWidth(), -ZONE_DEPLACEMENT, ZONE_DEPLACEMENT);
	float cibleY = ofMap(ofGetMouseY(), 0, ofGetHeight(), ZONE_DEPLACEMENT, -ZONE_DEPLACEMENT);
	vaisseauPos = glm::mix(vaisseauPos, glm::vec3(cibleX, cibleY, 0), 0.08f);

	// --- Tirs ---
	for (glm::vec3& t : tirs) {
		t.z -= VITESSE_TIR;
	}
	ofRemove(tirs, [](const glm::vec3& t) { return t.z < -80.0f; });

	// --- Apparition des ennemis, au loin, de temps en temps ---
	if (frame % CADENCE_SPAWN == 0) {
		ennemis.push_back(glm::vec3(
			ofRandom(-6, 6),
			ofRandom(-4, 4),
			ofRandom(-60, -40)
		));
	}

	// --- Les ennemis avancent vers le joueur (Z positif) ---
	for (glm::vec3& e : ennemis) {
		e.z += VITESSE_ENNEMI;
	}
	ofRemove(ennemis, [](const glm::vec3& e) { return e.z > 10.0f; });

	verifierCollisions();
}

void ofApp::verifierCollisions() {
	// On teste chaque tir contre chaque ennemi.
	// On ne supprime rien pendant les boucles (ca decalerait
	// les indices) : on MARQUE d'abord, on supprime ensuite.
	std::vector<bool> tirConsomme(tirs.size(), false);
	std::vector<bool> ennemiTouche(ennemis.size(), false);

	for (size_t i = 0; i < tirs.size(); i++) {
		for (size_t j = 0; j < ennemis.size(); j++) {
			if (ennemiTouche[j]) {
				continue;  // deja detruit par un autre tir
			}
			if (glm::distance(tirs[i], ennemis[j]) < DISTANCE_COLLISION) {
				tirConsomme[i] = true;
				ennemiTouche[j] = true;
				score += 100;
				break;  // un tir ne touche qu'un seul ennemi
			}
		}
	}

	// On reconstruit les listes avec seulement les survivants
	std::vector<glm::vec3> tirsRestants;
	for (size_t i = 0; i < tirs.size(); i++) {
		if (!tirConsomme[i]) {
			tirsRestants.push_back(tirs[i]);
		}
	}
	tirs = tirsRestants;

	std::vector<glm::vec3> ennemisRestants;
	for (size_t j = 0; j < ennemis.size(); j++) {
		if (!ennemiTouche[j]) {
			ennemisRestants.push_back(ennemis[j]);
		}
	}
	ennemis = ennemisRestants;
}

void ofApp::mousePressed(int x, int y, int button) {
	tirs.push_back(vaisseauPos + glm::vec3(0, 0, -1.0f));
}

// =============================================
// DRAW
// =============================================

void ofApp::draw() {
	ofEnableDepthTest();

	camera.setPosition(vaisseauPos.x * 0.3f, vaisseauPos.y * 0.3f + 2.0f, 12.0f);
	camera.lookAt(glm::vec3(0, 0, -20));

	camera.begin();
	dessinerEtoiles();
	dessinerVaisseau();
	dessinerTirs();
	dessinerEnnemis();
	camera.end();

	ofDisableDepthTest();

	// Texte en 2D par-dessus la scene (openFrameworks sait
	// afficher du texte, contrairement a OpenGL seul)
	ofSetColor(255);
	ofDrawBitmapString("SCORE: " + ofToString(score), 20, 30);
}

void ofApp::dessinerEnnemis() {
	for (const glm::vec3& e : ennemis) {
		ofPushMatrix();
		ofTranslate(e);
		// Rotation lente pour un effet visuel
		ofRotateDeg(frame * 2.0f, 0, 1, 0);
		ofRotateDeg(frame * 1.4f, 1, 0, 0);

		ofSetLineWidth(1.5f);
		ofSetColor(255, 51, 51);
		meshEnnemi.drawFaces();
		ofSetColor(255, 153, 153);
		meshEnnemi.drawWireframe();

		ofPopMatrix();
	}
}

void ofApp::dessinerTirs() {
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
