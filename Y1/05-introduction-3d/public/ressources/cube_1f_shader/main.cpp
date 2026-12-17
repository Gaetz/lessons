#include "ofMain.h"
#include "ofApp.h"

// main.cpp SPECIFIQUE a l'etape 1F.
// On demande OpenGL 3.3 (renderer programmable) :
// plus de pipeline fixe, tout passe par nos shaders.
int main() {
	ofGLWindowSettings settings;
	settings.setGLVersion(3, 3);
	settings.setSize(800, 600);
	settings.windowMode = OF_WINDOW;

	auto window = ofCreateWindow(settings);
	ofRunApp(window, std::make_shared<ofApp>());
	ofRunMainLoop();
}
