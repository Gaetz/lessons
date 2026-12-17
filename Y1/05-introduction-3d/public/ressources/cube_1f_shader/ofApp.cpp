#include "ofApp.h"
#include "glm/gtc/matrix_transform.hpp"

// =============================================
// Exercice 1F — Model, View, Projection dans un shader
// =============================================
// Meme calcul des matrices qu'en 1E, mais cette fois c'est le
// GPU qui transforme les sommets, dans le vertex shader :
//
//   gl_Position = projection * view * model * position;
//
// La division par w, le viewport et le Z-buffer sont faits
// automatiquement par le GPU apres le vertex shader.
// On retrouve donc les faces pleines (cachees correctement).
//
// - ofMesh : envoie les sommets au GPU (VBO + VAO)
// - ofShader : notre programme GPU (bin/data/shaders/)
// - setUniformMatrix4f : envoyer une matrice au shader

static const glm::vec3 SOMMETS[8] = {
	{-1, -1,  1}, { 1, -1,  1}, {-1,  1,  1}, { 1,  1,  1},
	{-1, -1, -1}, { 1, -1, -1}, {-1,  1, -1}, { 1,  1, -1},
};

static const int FACES[6][4] = {
	{0, 1, 3, 2}, {5, 4, 6, 7}, {1, 5, 7, 3},
	{4, 0, 2, 6}, {2, 3, 7, 6}, {4, 5, 1, 0},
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

	// Charge bin/data/shaders/cube.vert et cube.frag
	shader.load("shaders/cube.vert", "shaders/cube.frag");

	// --- Faces : 24 sommets colores, 36 indices (comme en 1C) ---
	faces.setMode(OF_PRIMITIVE_TRIANGLES);
	for (int f = 0; f < 6; f++) {
		int base = faces.getNumVertices();
		for (int i = 0; i < 4; i++) {
			faces.addVertex(SOMMETS[FACES[f][i]]);
			faces.addColor(COULEURS_FACES[f]);
		}
		faces.addIndex(base + 0);
		faces.addIndex(base + 1);
		faces.addIndex(base + 2);
		faces.addIndex(base + 0);
		faces.addIndex(base + 2);
		faces.addIndex(base + 3);
	}

	// --- Aretes ---
	// Notre shader lit la couleur de chaque sommet :
	// il faut donc donner une couleur (blanche) a chaque sommet.
	aretes.setMode(OF_PRIMITIVE_LINES);
	for (int i = 0; i < 8; i++) {
		aretes.addVertex(SOMMETS[i]);
		aretes.addColor(ofFloatColor(1.0f, 1.0f, 1.0f));
	}
	for (int i = 0; i < 12; i++) {
		aretes.addIndex(ARETES[i][0]);
		aretes.addIndex(ARETES[i][1]);
	}

	// --- Axes : 3 segments colores ---
	axes.setMode(OF_PRIMITIVE_LINES);
	axes.addVertex(glm::vec3(0, 0, 0)); axes.addColor(ofFloatColor(1, 0, 0));
	axes.addVertex(glm::vec3(3, 0, 0)); axes.addColor(ofFloatColor(1, 0, 0));
	axes.addVertex(glm::vec3(0, 0, 0)); axes.addColor(ofFloatColor(0, 1, 0));
	axes.addVertex(glm::vec3(0, 3, 0)); axes.addColor(ofFloatColor(0, 1, 0));
	axes.addVertex(glm::vec3(0, 0, 0)); axes.addColor(ofFloatColor(0, 0, 1));
	axes.addVertex(glm::vec3(0, 0, 3)); axes.addColor(ofFloatColor(0, 0, 1));

	// Note : en OpenGL 3.3, l'epaisseur des lignes est fixee a 1 pixel
	// (glLineWidth > 1 n'est pas garanti). C'est normal.
}

void ofApp::update() {
	if (ofGetMousePressed()) {
		angleAuto += 1.0f;
	}
}

void ofApp::draw() {
	float largeur = ofGetWidth();
	float hauteur = ofGetHeight();

	// =========================================
	// 1. MODEL : rotation de l'objet
	// =========================================
	glm::mat4 model(1.0f);
	if (ofGetMousePressed()) {
		model = glm::rotate(model, glm::radians(angleAuto), glm::vec3(0, 1, 0));
		model = glm::rotate(model, glm::radians(angleAuto * 0.7f), glm::vec3(1, 0, 0));
	} else {
		float angleY = ofMap(ofGetMouseX(), 0, largeur, -180, 180);
		float angleX = ofMap(ofGetMouseY(), 0, hauteur, -180, 180);
		model = glm::rotate(model, glm::radians(angleY), glm::vec3(0, 1, 0));
		model = glm::rotate(model, glm::radians(angleX), glm::vec3(1, 0, 0));
	}

	// =========================================
	// 2. VIEW : la camera
	// =========================================
	glm::mat4 view = glm::lookAt(
		glm::vec3(0, 0, 6), glm::vec3(0, 0, 0), glm::vec3(0, 1, 0));

	// =========================================
	// 3. PROJECTION : perspective
	// =========================================
	glm::mat4 projection = glm::perspective(
		glm::radians(45.0f), largeur / hauteur, 0.1f, 50.0f);

	// =========================================
	// Envoi au GPU et dessin
	// =========================================
	ofEnableDepthTest();
	shader.begin();

	// Les 3 matrices sont envoyees SEPAREMENT.
	// La multiplication se fait dans le vertex shader.
	shader.setUniformMatrix4f("model", model);
	shader.setUniformMatrix4f("view", view);
	shader.setUniformMatrix4f("projection", projection);

	axes.draw();
	faces.draw();

	// Aretes legerement agrandies pour eviter le z-fighting.
	// Avant on faisait ofScale ; ici on modifie simplement
	// la matrice model : model * echelle.
	glm::mat4 modelAretes = glm::scale(model, glm::vec3(1.002f));
	shader.setUniformMatrix4f("model", modelAretes);
	aretes.draw();

	shader.end();
	ofDisableDepthTest();

	ofSetColor(200);
	ofDrawBitmapString("gl_Position = projection * view * model * position", 20, 30);
}
