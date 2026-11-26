#include "ofApp.h"

// =============================================
// Etape 6 — Finitions : particules
// =============================================
// Concepts :
//   - Une particule = un petit objet tres simple :
//       position, vitesse, duree de vie, couleur.
//   - Chaque frame : position += vitesse, vie -= 1.
//     Quand vie atteint 0, on la supprime.
//     C'est le meme pattern que les tirs et les ennemis.
//   - Transparence : l'alpha diminue avec la vie restante,
//     la particule s'efface avant de disparaitre.

constexpr float ZONE_DEPLACEMENT = 8.0f;
constexpr float VITESSE_TIR = 0.8f;
constexpr float VITESSE_ENNEMI = 0.15f;
constexpr float DISTANCE_COLLISION = 1.2f;
constexpr int CADENCE_SPAWN = 25;

// Parametres des particules
constexpr int PARTICULES_PAR_EXPLOSION = 20;
constexpr int DUREE_VIE_PARTICULE = 40;  // frames
constexpr float VITESSE_PARTICULE = 0.15f;

// Couleurs (les memes que les modeles)
static const ofFloatColor COULEUR_ENNEMI(1.0f, 0.2f, 0.2f);
static const ofFloatColor COULEUR_AILES(0.4f, 0.6f, 1.0f);
static const ofFloatColor COULEUR_CORPS(0.7f, 0.8f, 1.0f);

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

static std::vector<glm::vec3> sommetsOctaedre(float t) {
	glm::vec3 haut(0, t, 0), bas(0, -t, 0);
	glm::vec3 avant(0, 0, t), arriere(0, 0, -t);
	glm::vec3 gauche(-t, 0, 0), droite(t, 0, 0);
	return {
		haut, avant, droite,    haut, droite, arriere,
		haut, arriere, gauche,  haut, gauche, avant,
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
// PARTICULES
// =============================================

// Direction aleatoire de longueur 1.
// On tire un point dans le cube [-1, 1]^3, on garde seulement
// ceux qui sont dans la sphere de rayon 1 (sinon les coins du
// cube seraient favorises), puis on normalise.
static glm::vec3 directionAleatoire() {
	while (true) {
		glm::vec3 v(ofRandom(-1, 1), ofRandom(-1, 1), ofRandom(-1, 1));
		float longueur = glm::length(v);
		if (longueur > 0.01f && longueur <= 1.0f) {
			return v / longueur;
		}
	}
}

void ofApp::creerExplosion(const glm::vec3& position, const ofFloatColor& couleur) {
	for (int i = 0; i < PARTICULES_PAR_EXPLOSION; i++) {
		// Vitesse legerement variable pour un effet plus naturel
		float facteur = ofRandom(0.5f, 1.5f);

		Particule p;
		p.pos = position;
		p.vit = directionAleatoire() * (VITESSE_PARTICULE * facteur);
		p.vie = DUREE_VIE_PARTICULE;
		p.couleur = couleur;
		jeu.particules.push_back(p);
	}
}

void ofApp::mettreAJourParticules() {
	for (Particule& p : jeu.particules) {
		p.pos += p.vit;
		p.vie--;
	}
	ofRemove(jeu.particules, [](const Particule& p) { return p.vie <= 0; });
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

	meshCorps = creerMeshTriangles(VAISSEAU_CORPS);
	meshAiles = creerMeshTriangles(VAISSEAU_AILES);
	meshEnnemi = creerMeshTriangles(sommetsOctaedre(0.5f));
}

void ofApp::update() {
	// Meme en game over, les particules continuent :
	// l'explosion finale se joue jusqu'au bout.
	mettreAJourParticules();

	if (jeu.gameOver) {
		return;
	}

	jeu.frame++;

	// --- Vaisseau ---
	float cibleX = ofMap(ofGetMouseX(), 0, ofGetWidth(), -ZONE_DEPLACEMENT, ZONE_DEPLACEMENT);
	float cibleY = ofMap(ofGetMouseY(), 0, ofGetHeight(), ZONE_DEPLACEMENT, -ZONE_DEPLACEMENT);
	jeu.vaisseauPos = glm::mix(jeu.vaisseauPos, glm::vec3(cibleX, cibleY, 0), 0.08f);

	// --- Tirs ---
	for (glm::vec3& t : jeu.tirs) {
		t.z -= VITESSE_TIR;
	}
	ofRemove(jeu.tirs, [](const glm::vec3& t) { return t.z < -80.0f; });

	// --- Ennemis ---
	if (jeu.frame % CADENCE_SPAWN == 0) {
		jeu.ennemis.push_back(glm::vec3(
			ofRandom(-6, 6), ofRandom(-4, 4), ofRandom(-60, -40)));
	}
	for (glm::vec3& e : jeu.ennemis) {
		e.z += VITESSE_ENNEMI;
	}
	ofRemove(jeu.ennemis, [](const glm::vec3& e) { return e.z > 10.0f; });

	verifierCollisions();
}

void ofApp::verifierCollisions() {
	// --- Tirs contre ennemis ---
	std::vector<bool> tirConsomme(jeu.tirs.size(), false);
	std::vector<bool> ennemiTouche(jeu.ennemis.size(), false);

	for (size_t i = 0; i < jeu.tirs.size(); i++) {
		for (size_t j = 0; j < jeu.ennemis.size(); j++) {
			if (ennemiTouche[j]) {
				continue;
			}
			if (glm::distance(jeu.tirs[i], jeu.ennemis[j]) < DISTANCE_COLLISION) {
				tirConsomme[i] = true;
				ennemiTouche[j] = true;
				jeu.score += 100;
				// NOUVEAU : explosion rouge a la place de l'ennemi
				creerExplosion(jeu.ennemis[j], COULEUR_ENNEMI);
				break;
			}
		}
	}

	std::vector<glm::vec3> tirsRestants;
	for (size_t i = 0; i < jeu.tirs.size(); i++) {
		if (!tirConsomme[i]) {
			tirsRestants.push_back(jeu.tirs[i]);
		}
	}
	jeu.tirs = tirsRestants;

	std::vector<glm::vec3> ennemisRestants;
	for (size_t j = 0; j < jeu.ennemis.size(); j++) {
		if (!ennemiTouche[j]) {
			ennemisRestants.push_back(jeu.ennemis[j]);
		}
	}
	jeu.ennemis = ennemisRestants;

	// --- Ennemis contre vaisseau ---
	std::vector<glm::vec3> ennemisApres;
	for (const glm::vec3& e : jeu.ennemis) {
		if (glm::distance(jeu.vaisseauPos, e) < DISTANCE_COLLISION * 1.5f) {
			jeu.vies--;
			// NOUVEAU : explosion bleue sur le vaisseau
			creerExplosion(jeu.vaisseauPos, COULEUR_AILES);
			if (jeu.vies <= 0) {
				jeu.gameOver = true;
				// Grande explosion finale (deux salves)
				creerExplosion(jeu.vaisseauPos, COULEUR_CORPS);
				creerExplosion(jeu.vaisseauPos, COULEUR_AILES);
			}
		} else {
			ennemisApres.push_back(e);
		}
	}
	jeu.ennemis = ennemisApres;
}

void ofApp::mousePressed(int x, int y, int button) {
	if (!jeu.gameOver) {
		jeu.tirs.push_back(jeu.vaisseauPos + glm::vec3(0, 0, -1.0f));
	}
}

void ofApp::keyPressed(int key) {
	if ((key == 'r' || key == 'R') && jeu.gameOver) {
		jeu = Jeu();
	}
}

// =============================================
// DRAW
// =============================================

void ofApp::draw() {
	ofEnableDepthTest();

	glm::vec3 pos = jeu.vaisseauPos;
	camera.setPosition(pos.x * 0.3f, pos.y * 0.3f + 2.0f, 12.0f);
	camera.lookAt(glm::vec3(0, 0, -20));

	camera.begin();
	dessinerEtoiles();
	if (!jeu.gameOver) {
		dessinerVaisseau();  // le vaisseau a explose
	}
	dessinerTirs();
	dessinerEnnemis();
	dessinerParticules();  // NOUVEAU (en dernier : elles sont transparentes)
	camera.end();

	ofDisableDepthTest();
	dessinerHud();
	if (jeu.gameOver) {
		dessinerGameOver();
	}
}

void ofApp::dessinerParticules() {
	meshParticules.clear();
	meshParticules.setMode(OF_PRIMITIVE_POINTS);

	for (const Particule& p : jeu.particules) {
		// Opacite proportionnelle a la vie restante :
		// 1.0 a la naissance, 0.0 a la mort
		ofFloatColor c = p.couleur;
		c.a = (float)p.vie / DUREE_VIE_PARTICULE;

		meshParticules.addVertex(p.pos);
		meshParticules.addColor(c);  // une couleur par sommet
	}

	// Le melange alpha est active par defaut dans openFrameworks
	glPointSize(3.0f);
	meshParticules.draw();
}

void ofApp::dessinerHud() {
	ofSetColor(255);
	ofDrawBitmapString("SCORE: " + ofToString(jeu.score), 20, 30);

	ofSetColor(179, 204, 255);
	for (int i = 0; i < jeu.vies; i++) {
		float x = ofGetWidth() - 30 - i * 25;
		float y = 30;
		ofDrawTriangle(x, y - 10, x - 7, y + 5, x + 7, y + 5);
	}
}

void ofApp::dessinerGameOver() {
	float cx = ofGetWidth() / 2.0f;
	float cy = ofGetHeight() / 2.0f;

	ofSetColor(0, 0, 0, 153);
	ofDrawRectangle(0, 0, ofGetWidth(), ofGetHeight());

	float t = 60;
	ofSetColor(255, 26, 26);
	ofSetLineWidth(8);
	ofDrawLine(cx - t, cy - t, cx + t, cy + t);
	ofDrawLine(cx - t, cy + t, cx + t, cy - t);

	ofDrawBitmapStringHighlight("GAME OVER - Score: " + ofToString(jeu.score),
		cx - 90, cy + 100);
	ofDrawBitmapStringHighlight("R pour recommencer", cx - 72, cy + 130);
}

void ofApp::dessinerEnnemis() {
	for (const glm::vec3& e : jeu.ennemis) {
		ofPushMatrix();
		ofTranslate(e);
		ofRotateDeg(jeu.frame * 2.0f, 0, 1, 0);
		ofRotateDeg(jeu.frame * 1.4f, 1, 0, 0);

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
	for (const glm::vec3& t : jeu.tirs) {
		ofDrawLine(t, t + glm::vec3(0, 0, 0.8f));
	}
}

void ofApp::dessinerVaisseau() {
	ofPushMatrix();
	ofTranslate(jeu.vaisseauPos);
	ofRotateDeg(-jeu.vaisseauPos.x * 3.0f, 0, 0, 1);

	ofSetLineWidth(1.5f);
	ofSetColor(179, 204, 255);
	meshCorps.drawFaces();
	ofSetColor(102, 153, 255);
	meshCorps.drawWireframe();
	meshAiles.drawFaces();

	ofPopMatrix();
}

void ofApp::dessinerEtoiles() {
	float defilement = jeu.frame * 0.2f;
	meshEtoiles.clear();
	meshEtoiles.setMode(OF_PRIMITIVE_POINTS);
	for (const glm::vec3& e : jeu.etoiles) {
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
