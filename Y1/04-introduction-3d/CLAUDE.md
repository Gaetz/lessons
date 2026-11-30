# Y1/04-introduction-3d — les bases de la 3D temps réel

## Cadre

Module qui suit **Code et pixels** (Y1/01) : même C++, même openFrameworks,
mais on passe de l'image (tableau de pixels) à la 3D (liste de sommets).
Prérequis réutilisés : `std::vector`, `struct` (cours 08), trigonométrie
(cours 13), distance (cours 12), `ofMap`.

Fil rouge : **rien n'est magique**. On calcule d'abord à la main ce que
la caméra et le GPU font, puis on le leur confie, et on retrouve enfin les
mêmes idées rangées dans un moteur (Unity).

## Structure

    slides.md                couverture + src des pages
    pages/00-module.md       contrat, carte, le trajet d'un sommet, le cube en perspective
    pages/01-pipeline.md     bloc 1 : étapes 0A-0E (MVP calculé avec glm, dessin 2D)
    pages/02-gpu.md          bloc 2 : étapes 1A-1F (ofCamera, ofMesh, ofLight, shader) + statement de clôture
    pages/03-vaisseau.md     bloc 3 : étapes 1-6 du jeu
    pages/04-unity.md        bloc 4 « Introduction à Unity : coder une horloge 3D », étapes U1-U10
    public/ressources/       le code, un dossier par étape ; img/ les rendus
    components/              les schémas (Schema*.vue)

Chaque dossier d'étape openFrameworks contient un `ofApp.h` / `ofApp.cpp`
complet. Le `main.cpp` commun est à la racine de `ressources/` (renderer
OpenGL par défaut, pipeline fixe) ; seule l'étape 1F a le sien (OpenGL 3.3)
et ses shaders dans `data/shaders/`. Le bloc Unity a un `Clock.cs` par
étape de code (`unity_u6_composant` … `unity_u10_continu`) ; U1-U5 se font
dans l'éditeur, sans code.

**Paramètres par copie, jamais de référence** : les étudiants n'ont pas vu
les références (ni `const &`). Tous les paramètres sont des copies
(`glm::mat4 view`, `ofColor couleur`) ; une fonction qui doit rendre
plusieurs résultats renvoie une `struct` (`PointEcran` de `projeter`,
0D), pas un paramètre `&` qu'elle remplirait. Reste à faire dans le bloc
vaisseau : `creerMeshTriangles`, `creerExplosion` et les `for (... &)`.

**Dessin et suivi séparés** : 0D dessine, 0E ajoute le suivi du sommet 3
(`afficherTrajet`, cercle jaune compris) sans toucher au dessin.

**Ne pas renommer ni déplacer** les dossiers d'étape : les diapos les
lient pour le téléchargement (ligne `ndp-credit`).

## Gabarit d'une étape dans les diapos

Celui de Y1/01 (voir son CLAUDE.md) :

1. `split` d'intro : « Étape 0B — … », l'accroche, à droite l'image du
   rendu (`/ressources/img/…png`, `ZoomImage`) ;
2. une « mise en place » quand le `.h` change de façon substantielle ;
3. une diapo par morceau de code, puces à côté ou dessous, ~16 lignes au
   plus par bloc ; au-delà, scinder (1/2, 2/2) ou line-highlight
   (```cpp {1-4|6-9|all}```) avec puces statiques. Un surlignage finit
   **toujours** par `|all` : la dernière étape montre tout le code sans
   grisé (même un surlignage fixe : `{6|all}`) ;
4. les diapos de schéma après la diapo de code qu'elles illustrent ;
5. la ligne de téléchargements sur la **dernière** diapo de l'étape.

**Le code est donné intégralement.** Les étapes sont cumulatives : chaque
étape montre TOUTES ses lignes nouvelles ou modifiées par rapport à la
précédente (`.h` et `.cpp`), recopiées exactement (tabulations comprises) ;
`// ... (inchangé depuis 0B)` ne saute que du code déjà montré. Les
premières étapes de bloc (0A, 1A, vaisseau 1) sont montrées en entier.
Les lignes simplement supprimées sont dites en puce ou en note. Si le
code d'une étape change, revérifier ses diapos.

Pas encore fait par rapport à Y1/01 : diapos « À vous ».

## Images de rendu

`public/ressources/img/rendu.py` : petit moteur logiciel (numpy + PIL) qui
refait le calcul des programmes — matrices aux conventions glm
(`look_at`, `perspective`, `rotate`…), fenêtre 800×600, algorithme du
peintre au lieu du Z-buffer, `lambert` pour approcher `ofLight`. Un script
par bloc : `generer_bloc1.py`, `generer_bloc2.py`, `generer_bloc3.py`,
`generer_unity.py` (horloge : repère Unity main gauche converti, caméra
par défaut (0, 1, −10), fov 60°). Chacun dit en commentaire l'instant
choisi (souris, frame, graine). Régénérer : `python generer_blocN.py`
depuis `img/`. Une vraie capture d'écran peut remplacer une image, **à nom
constant**.

## Schémas

Treize composants `components/Schema*.vue`, chargés automatiquement par
Slidev : SVG en ligne (le texte hérite de Raleway, ce qu'une
`<img src=".svg">` ne permet pas), construits au clic avec
`:steps="$clicks"` comme `FrameBudget`. Chaque diapo de schéma déclare son
nombre de clics en frontmatter (`clicks: N`) : sans lui, `$clicks` reste à
0 et le schéma reste vide.

| Composant | Diapo | Clics |
|---|---|---|
| `SchemaPipeline` | le trajet d'un sommet (00-module) | 5 |
| `SchemaCubePerspective` | à l'arrivée (00-module), calculé : lookAt, fov 45°, ÷ distance | 3 |
| `SchemaCube` | 0A, huit sommets / vue naïve | 1 |
| `SchemaOrdre` | 0B, T·R contre R·T | 2 |
| `SchemaCamera` | 0C, la caméra ou le monde | 2 |
| `SchemaPerspective` | 0D, pourquoi diviser par w | 3 |
| `SchemaVolumes` | 0D, perspective / orthographique | 2 |
| `SchemaTriangles` | 1C, deux triangles, sommets dupliqués | 2 |
| `SchemaNormales` | 1D, normales et lumière | 2 |
| `SchemaGPU` | 1F, CPU / vertex / auto / fragment | 4 |
| `SchemaCollision` | vaisseau 4, distance et seuil | 2 |
| `SchemaEditeur` | U1, les six fenêtres de l'éditeur Unity | 6 |
| `SchemaHierarchie` | U5, la hiérarchie de l'horloge = des matrices | 4 |

Styles communs dans `style.css` (classes `.sch …`). Axes : X rouge, Y vert,
Z bleu, la convention du code.

Les données des schémas suivent le code : numérotation des sommets,
`FACES[0] = {0, 1, 3, 2}`, couleurs de `COULEURS_FACES`, dimensions de
l'horloge. Si le code change, vérifier les schémas.

## Le bloc Unity

Adapté du tutoriel « Game Objects and Scripts » de Jasper Flick (Catlike
Coding). **Licences** : le code est sous MIT-0 (réutilisable sans
condition) ; le texte et les images du tutoriel sont sous CC BY-NC-SA 4.0
— les diapos sont donc écrites à neuf, les images sont nos rendus, la
source est créditée sur la diapo « Le projet : une horloge » et en tête
de chaque `Clock.cs`.

Code en anglais (noms du tutoriel), commentaires en français. Le
tutoriel vise Unity 2020.3 ; les diapos visent Unity 6. Les points
d'interface à confirmer sur la version installée en salle sont marqués
`TODO` dans les notes (nom du modèle de projet, Linear par défaut, menu
de création de script, Albedo / Base Map, touches QWERTY / AZERTY).

## Commandes

    pnpm lesson dev    Y1/04-introduction-3d
    pnpm lesson export Y1/04-introduction-3d    # PDF

Vérifier le rendu sans navigateur : `npx slidev export --format png
[--with-clicks] --output <dossier>` depuis la leçon.

## À savoir

- `style.css` vient de Y1/01 (pas de pied de page, typographie serrée),
  avec en plus : chiffres alignés (`lining-nums`, sinon Raleway dessine
  le 0 comme un « o »), code à 0.7rem, tableaux espacés, et dans un
  `split` plusieurs blocs de code empilés dans la colonne droite.
- Le code compte en **frames** (`frame++`, vitesses par frame) et non en
  delta time, contrairement à la règle de Y1/01. Décision à prendre.
- Il manque une **étape 1E** : `cube_1f_shader` et `cube.vert` y font
  référence (« Même calcul des matrices qu'en 1E »).
- Plusieurs commentaires renvoient à une version **pygame / Python** que
  les étudiants n'ont pas vue (`main.cpp`, 1A, vaisseau 1 et 2).
- Le source se reformate d'une étape à l'autre sans changer de sens
  (tableaux repliés, variables renommées `a`/`b` → `p1`/`p2` → `ia`/`ib`,
  0C retire du code que 0E remet) : autant de lignes « modifiées » que
  l'étudiant recopie pour rien. À lisser si on retouche le code.
