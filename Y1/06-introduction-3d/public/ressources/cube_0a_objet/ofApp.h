#pragma once
#include "ofMain.h"

// Etape 0A — L'espace objet
// Les 8 sommets du cube, definis autour de son propre centre.
// Affichage "naif" : on ignore z.

class ofApp : public ofBaseApp {
public:
	void setup() override;
	void draw() override;
};
