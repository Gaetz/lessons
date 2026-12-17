#include "ofMain.h"
#include "ofApp.h"

// Point d'entree commun a toutes les etapes (cube et vaisseau).
//
// On garde le renderer OpenGL par defaut d'openFrameworks
// (OpenGL 2.1, pipeline fixe). Ca permet d'utiliser ofLight
// et les couleurs de sommets sans ecrire de shader,
// exactement comme dans la version pygame + PyOpenGL.
int main() {
	ofGLWindowSettings settings;
	settings.setSize(800, 600);
	settings.windowMode = OF_WINDOW;

	auto window = ofCreateWindow(settings);
	ofRunApp(window, std::make_shared<ofApp>());
	ofRunMainLoop();
}
