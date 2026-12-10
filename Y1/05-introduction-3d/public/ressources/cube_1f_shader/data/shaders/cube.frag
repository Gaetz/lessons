#version 330

// Couleur recue du vertex shader
// (interpolee entre les sommets du triangle)
in vec4 vCouleur;

// Couleur finale du pixel
out vec4 outputColor;

void main() {
	outputColor = vCouleur;
}
