# Cours 0E — Le trajet d'un sommet

> **Avant** : cours 0D (et 0B pour le sommet suivi et `formater`) ; *Code et pixels*, cours 06 quater (la surcharge : deux fonctions de même nom).
> **Comment travailler** : on part du programme de 0D, dans `ofApp.h` et `ofApp.cpp`, par versions successives. `cube_0e_trajet/ofApp.h` / `cube_0e_trajet/ofApp.cpp` : la référence téléchargeable de l'état final.

En 0D, l'image est complète : les cubes en perspective, la grille qui fuit, les trois matrices. Mais les calculs restent cachés dans `dessinerCube` : huit sommets passent de l'objet au pixel sans qu'on voie un seul nombre intermédiaire. Cette étape **ne touche pas au dessin**. Elle ajoute un affichage qui suit **un** sommet, le 3 du cube A, et donne ses coordonnées dans chaque repère :

```
objet --MODEL--> monde --VIEW--> vue --PROJECTION--> clip
clip --division par w--> NDC --viewport--> pixels
```

C'est la carte du début du module, avec les vrais nombres. Un cercle jaune entoure le sommet à l'écran ; en bas à gauche, six lignes : objet, monde, vue, clip, NDC, pixel.

![La scène de 0D, un sommet du cube A cerclé de jaune, et en bas à gauche ses coordonnées dans les six repères](../img/0e-trajet.png)

## 1. Étape 1 — préparer l'affichage

Trois choses reviennent de 0B. Dans `ofApp.h`, sous `afficherMatrice` :

```cpp
	void afficherTrajet(glm::mat4 model, glm::mat4 view, glm::mat4 projection,
		float x, float y);
```

Dans `ofApp.cpp`, sous `ECHELLE`, le numéro du sommet suivi :

```cpp
constexpr int SOMMET_SUIVI = 3;   // le sommet dont on affiche le trajet
```

Et sous `formater(float)`, la version qui affiche un `glm::vec4` entier :

```cpp
static std::string formater(glm::vec4 v) {
	return "(" + formater(v.x) + " " + formater(v.y) + " "
		+ formater(v.z) + " " + formater(v.w) + ")";
}
```

Rien ne change à l'écran, et le programme ne compile pas encore : `afficherTrajet` est annoncée dans le `.h` mais pas encore écrite. C'est l'étape 2.

- `SOMMET_SUIVI` : le sommet 3, le coin `(1, 1, 1)`, comme en 0B. Une constante plutôt qu'un 3 écrit partout : on change de sommet en changeant une ligne.
- Deux fonctions `formater`, même nom, paramètres différents : C++ choisit celle qui correspond au type passé (la **surcharge**, cours 06 quater). La version `glm::vec4` appelle quatre fois la version `float`, une par coordonnée.
- `afficherTrajet` reçoit les **trois matrices**, et la position du texte à l'écran : elle refera le trajet pour un seul sommet.

## 2. Étape 2 — `afficherTrajet`

Tout en bas d'`ofApp.cpp`, sous `afficherMatrice` :

```cpp
void ofApp::afficherTrajet(glm::mat4 model, glm::mat4 view, glm::mat4 projection,
	float x, float y) {

	// Le calcul de dessinerCube, pour un seul sommet,
	// en gardant le resultat de chaque etape
	glm::vec4 objet(SOMMETS[SOMMET_SUIVI], 1.0f);
	glm::vec4 monde = model * objet;
	glm::vec4 vue = view * monde;
	glm::vec4 clip = projection * vue;
	glm::vec4 ndc = clip / clip.w;
	PointEcran ecran = projeter(vue, projection);

	// Un cercle jaune autour du sommet, a l'ecran
	if (ecran.visible) {
		ofSetColor(255, 200, 0);
		ofNoFill();
		ofDrawCircle(ecran.pixel.x, ecran.pixel.y, 8);
		ofFill();
	}

	// Ses coordonnees dans chaque repere
	ofSetColor(255, 200, 0);
	ofDrawBitmapString("Trajet du sommet " + ofToString(SOMMET_SUIVI) + " du cube A",
		x, y);
	ofSetColor(200);
	ofDrawBitmapString("objet              " + formater(objet), x, y + 14);
	ofDrawBitmapString("monde  = M * objet " + formater(monde), x, y + 28);
	ofDrawBitmapString("vue    = V * monde " + formater(vue), x, y + 42);
	ofDrawBitmapString("clip   = P * vue   " + formater(clip), x, y + 56);
	ofDrawBitmapString("NDC    = clip / w  " + formater(ndc), x, y + 70);
	if (ecran.visible) {
		std::string pixel = "(" + ofToString(ecran.pixel.x, 0) + ", "
			+ ofToString(ecran.pixel.y, 0) + ")";
		ofDrawBitmapString("pixel              " + pixel, x, y + 84);
	} else {
		ofDrawBitmapString("pixel              (derriere la camera)", x, y + 84);
	}
}
```

Puis dans `draw()`, deux changements. Le titre prend le nom de l'étape :

```cpp
	ofDrawBitmapString(std::string("ETAPE 0E - Trajet d'un sommet : ")
		+ (ortho ? "ORTHOGRAPHIQUE" : "PERSPECTIVE"), 20, 20);
```

Et sous les trois `afficherMatrice`, l'appel :

```cpp
	afficherTrajet(modelA, view, projection, 20, hauteur - 112);
```

En bas à gauche, en jaune puis en gris, la carte du trajet d'un sommet, ligne par ligne ; à l'écran, un cercle jaune sur un coin du cube A.

**Le calcul.** C'est celui de `dessinerCube`, pour un seul sommet : mais au lieu d'enchaîner les multiplications, on garde **une variable par repère**, pour pouvoir l'afficher. Les six lignes du haut de la fonction se lisent comme la carte : objet, monde, vue, clip, NDC, pixel. `ndc = clip / clip.w` divise le `glm::vec4` entier, `w` compris, qui devient donc 1. Pour le pixel, `projeter` refait le calcul depuis la vue et renvoie son `PointEcran` : la position et la visibilité.

**Le cercle** n'est dessiné que si le sommet est visible ; il se place avec le `pixel` du `PointEcran`, exactement comme les arêtes dans `dessinerCube`. Comme `afficherTrajet` est appelée après les deux `dessinerCube`, le cercle se dessine **par-dessus** le cube.

**Le texte** : une ligne tous les 14 pixels. Le `if` final choisit entre le pixel et « derrière la caméra » ; le texte du pixel est d'abord préparé dans une `std::string`, pour garder des lignes courtes. `ofToString(valeur, 0)` : zéro chiffre après la virgule, un pixel est entier. `hauteur - 112`, c'est la place de sept lignes de 14 pixels au-dessus du rappel des touches.

Rien d'autre ne change : `dessinerCube`, `dessinerGrille`, `projeter` et le reste de `draw()` sont ceux de 0D. Le suivi est **à côté** du dessin, pas dedans.

## 3. Lire le trajet

Regarde la colonne de droite, le `w` :

- il vaut **1** en objet, en monde et en vue : MODEL et VIEW ne le touchent pas ;
- en **clip**, il vaut la distance devant la caméra : le `z` de la vue, sans le signe moins ;
- en **NDC**, il revient à 1, puisqu'on a divisé par lui. Et les `x` et `y` des NDC sont petits, entre −1 et 1.

Les nombres de l'image ci-dessus, au lancement (souris au point de départ de l'image) : le sommet est à `z = -8.17` dans la vue, et son `w` de clip vaut `8.17`.

> **Essaie** : appuie sur O. En orthographique, le `w` de clip reste à 1. Reviens en perspective et éloigne la caméra avec S : le `w` de clip grandit, les NDC rétrécissent vers 0, le cube rapetisse. C'est la division par `w`, en direct.

## Exercices

1. **Lire avant de lancer** — dans l'espace vue, le sommet suivi a `z = -8`. Avec la dernière ligne de PROJECTION, `0 0 -1 0`, que vaut le `w` de clip ? Et en orthographique ? Vérifie avec le trajet affiché : selon la position de la souris, le `z` de vue du sommet suivi est proche de −8.

2. **Un autre sommet** — passe `SOMMET_SUIVI` à 4, le coin opposé `(-1, -1, -1)`. Quelles lignes changent, lesquelles gardent leur `w` ? Tourne le cube A avec la souris jusqu'à ce que le sommet 4 soit plus près de la caméra que le 3 : comment le lis-tu dans la ligne `clip` ?

3. **Le cube B** — affiche aussi le trajet du sommet 3 du cube B, en bas à droite de la fenêtre. Un second appel à `afficherTrajet` suffit-il ? Que faut-il lui passer, et où placer le texte pour qu'il ne chevauche pas le premier ? Le titre jaune dit toujours « du cube A » : ajoute un paramètre pour le nom du cube.

4. **Le sommet le plus proche** *(plus costaud)* — au lieu d'un sommet fixe, entoure en jaune le sommet du cube A **le plus proche de la caméra**. Calcule le `w` de clip des huit sommets dans une boucle, garde l'indice du plus petit (le même principe qu'un minimum dans un tableau), et suis ce sommet-là. Fais tourner le cube : le cercle saute d'un coin à l'autre.

## Ce qu'il faut retenir

- Le trajet d'un sommet se lit repère par repère : objet, monde, vue, clip, NDC, pixel. Chaque ligne est la précédente, multipliée par une matrice ou divisée par `w`.
- `w` vaut 1 jusqu'à la vue, la distance devant la caméra en clip, de nouveau 1 en NDC.
- Pour **montrer** un calcul, on garde une variable par étape ; pour **dessiner**, on peut les enchaîner.
- Le suivi est un ajout, séparé du dessin : `afficherTrajet` refait le calcul pour un sommet, sans toucher à `dessinerCube`.
- Deux fonctions de même nom et de paramètres différents : la surcharge. C++ choisit selon le type passé.

## Le code de l'étape

L'état final est dans [`cube_0e_trajet/ofApp.h`](../cube_0e_trajet/ofApp.h) et [`cube_0e_trajet/ofApp.cpp`](../cube_0e_trajet/ofApp.cpp) : la référence téléchargeable. Par rapport à 0D, seuls changent la déclaration d'`afficherTrajet`, `SOMMET_SUIVI`, la seconde `formater`, le titre et l'appel dans `draw()`, et la fonction `afficherTrajet`. Le long commentaire d'en-tête de la référence résume l'étape ; le recopier est facultatif.
