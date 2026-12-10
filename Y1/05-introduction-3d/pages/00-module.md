---
layout: section
breadcrumb: Le module
---

# Une image 3D n'est qu'une suite de calculs

Des données aux pixels, en quatre temps

<!--
Le contrat du module : rien n'est magique. Avant d'utiliser la caméra
d'openFrameworks, on calcule nous-mêmes ce qu'elle fait. Quand le GPU prend
le relais, on sait exactement quoi lui confier.
-->

---
layout: default
breadcrumb: Le module
---

# La carte du cours

<div class="mt-6 text-base">

<v-clicks>

- **1 — Le pipeline à la main** <span class="op-60 text-sm">objet, monde, vue, projection : un sommet jusqu'au pixel (0A-0D)</span>
- **2 — Le cube avec le GPU** <span class="op-60 text-sm">caméra, arêtes, faces, lumière, shader (1A-1F)</span>
- **3 — Le vaisseau** <span class="op-60 text-sm">un petit jeu 3D, de l'espace vide aux particules (étapes 1-6)</span>
- **4 — Introduction à Unity : coder une horloge 3D** <span class="op-60 text-sm">objets, composants, hiérarchie, un script C# (U1-U10)</span>

</v-clicks>

</div>

<div v-click class="mt-8 text-sm op-75">
Chaque étape est un programme complet qui tourne : un <code>ofApp.h</code>,
un <code>ofApp.cpp</code>, et le <code>main.cpp</code> commun.
</div>

<p class="ndp-credit">📄 <a href="/ressources/main.cpp" download>main.cpp</a> commun à toutes les étapes (sauf 1F)</p>

<!--
Quatre blocs. Le premier est le plus important : c'est là qu'on comprend.
Les deux suivants montrent que les outils (ofCamera, ofMesh, les shaders)
font exactement ce qu'on a écrit à la main.
Le main.cpp commun garde le renderer OpenGL par défaut d'openFrameworks
(pipeline fixe) : ofLight et les couleurs de sommets marchent sans shader.
Seule l'étape 1F a son propre main.cpp, qui demande OpenGL 3.3.
-->

---
layout: default
breadcrumb: Le module
clicks: 7
---

# Le trajet d'un sommet

<div class="mt-2 mx-auto" style="max-width: 40rem">
<SchemaPipeline :steps="$clicks" />
</div>

<div v-click="6" class="mt-3 text-base">
Chaque flèche est une étape du premier bloc. À la fin, tout tient en une ligne :
</div>

<div v-click="7">

```glsl
gl_Position = projection * view * model * position;
```

</div>

<!--
Une boîte par clic. Ne pas expliquer les mots maintenant : c'est la carte,
chaque flèche aura sa diapo. Insister seulement sur l'idée qu'un sommet
change de repère plusieurs fois avant d'arriver à l'écran. La ligne de GLSL
est le point d'arrivée de l'étape 1F : on la lit de droite à gauche.
-->

---
layout: default
breadcrumb: Le module
clicks: 3
---

# À l'arrivée : un cube en perspective

<div class="mt-1 mx-auto" style="max-width: 46rem">
<SchemaCubePerspective :steps="$clicks" />
</div>

<!--
Le but du module, montré d'entrée. Ce dessin n'est pas fait à la main :
les positions sont calculées par le composant avec exactement le trajet de
la diapo précédente (lookAt, perspective 45°, division, viewport).
Un clic par bloc : les sommets (0A-0D), les arêtes (1B), les faces (1C).
Dernier clic : les lignes de fuite. Personne ne les a programmées, elles
sortent toutes seules de la division par w. C'est la phrase à retenir.
-->
