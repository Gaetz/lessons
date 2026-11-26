#version 330

// Les 3 matrices, envoyees depuis le C++ (setUniformMatrix4f)
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

// Les attributs de chaque sommet, fournis par l'ofMesh.
// openFrameworks utilise ces noms par convention.
in vec4 position;
in vec4 color;

// Transmis au fragment shader
out vec4 vCouleur;

void main() {
	vCouleur = color;

	// Tout le pipeline de l'etape 1E, en une ligne.
	// On lit de droite a gauche : model, puis view, puis projection.
	// Le GPU fera ensuite lui-meme la division par w et le viewport.
	gl_Position = projection * view * model * position;
}
