#include "ofApp.h"

// =============================================
// Etape 2 — Le vaisseau
// =============================================
// Concepts :
//   - glm::vec3 : un vecteur 3D (x, y, z).
//     En Python on l'avait ecrit a la main (classe Vec3).
//     En C++ on utilise glm, la bibliotheque de maths fournie
//     avec openFrameworks. Les operations sont les memes :
//       a + b, a - b, a * 2.0f
//       glm::length(v)       -> longueur
//       glm::distance(a, b)  -> distance entre deux points
//       glm::mix(a, b, t)    -> interpolation lineaire (lerp)
//   - Un mesh de triangles sans indices : 3 sommets = 1 triangle
//   - ofPushMatrix / ofPopMatrix : isoler une transformation

constexpr float ZONE_DEPLACEMENT = 8.0f;

// =============================================
// DONNEES DU VAISSEAU
// =============================================
// La pointe est orientee vers Z negatif (vers le fond).
// Y est vers le haut.

static const std::vector<glm::vec3> VAISSEAU_CORPS = {
	// Dessous
	{ 0.0f,  0.0f, -1.5f}, {-0.5f, -0.2f,  0.5f}, { 0.5f, -0.2f,  0.5f},
	// Flanc gauche
	{ 0.0f,  0.0f, -1.5f}, {-0.5f, -0.2f,  0.5f}, { 0.0f,  0.3f,  0.5f},
	// Flanc droit
	{ 0.0f,  0.0f, -1.5f}, { 0.5f, -0.2f,  0.5f}, { 0.0f,  0.3f,  0.5f},
	// Base arriere
	{-0.5f, -0.2f,  0.5f}, { 0.5f, -0.2f,  0.5f}, { 0.0f,  0.3f,  0.5f},
};

static const std::vector<glm::vec3> VAISSEAU_AILES = {
	// Aile gauche
	{-0.5f, -0.2f,  0.5f}, {-1.5f, -0.3f,  0.7f}, {-0.3f, -0.2f, -0.3f},
	// Aile droite
	{ 0.5f, -0.2f,  0.5f}, { 1.5f, -0.3f,  0.7f}, { 0.3f, -0.2f, -0.3f},
};

// Construit un mesh de triangles a partir d'une liste de sommets.
// Sans indices : les sommets sont lus 3 par 3.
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

	// --- Deplacer le vaisseau vers la souris ---
	// Convertir pixels ecran -> coordonnees 3D.
	// Attention : Y ecran va vers le BAS, Y 3D va vers le HAUT.
	// D'ou l'inversion des bornes pour Y.
	float cibleX = ofMap(ofGetMouseX(), 0, ofGetWidth(), -ZONE_DEPLACEMENT, ZONE_DEPLACEMENT);
	float cibleY = ofMap(ofGetMouseY(), 0, ofGetHeight(), ZONE_DEPLACEMENT, -ZONE_DEPLACEMENT);
	glm::vec3 cible(cibleX, cibleY, 0);

	// Interpolation : on fait 8 % du chemin a chaque frame
	// -> mouvement fluide qui ralentit en arrivant
	vaisseauPos = glm::mix(vaisseauPos, cible, 0.08f);
}

void ofApp::draw() {
	ofEnableDepthTest();

	// La camera suit legerement le vaisseau
	camera.setPosition(vaisseauPos.x * 0.3f, vaisseauPos.y * 0.3f + 2.0f, 12.0f);
	camera.lookAt(glm::vec3(0, 0, -20));

	camera.begin();
	dessinerEtoiles();
	dessinerVaisseau();
	camera.end();

	ofDisableDepthTest();
}

void ofApp::dessinerVaisseau() {
	// ofPushMatrix sauvegarde la transformation courante.
	// Tout ce qu'on fait jusqu'a ofPopMatrix n'affecte
	// pas le reste de la scene.
	ofPushMatrix();
	ofTranslate(vaisseauPos);

	// Incliner le vaisseau quand il se deplace lateralement
	ofRotateDeg(-vaisseauPos.x * 3.0f, 0, 0, 1);

	ofSetLineWidth(1.5f);

	ofSetColor(179, 204, 255);
	meshCorps.drawFaces();
	ofSetColor(102, 153, 255);
	meshCorps.drawWireframe();  // les aretes des triangles

	ofSetColor(102, 153, 255);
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
