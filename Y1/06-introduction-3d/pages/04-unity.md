---
layout: section
breadcrumb: 4 — Introduction à Unity
---

# Introduction à Unity :<br>coder une horloge 3D

Les mêmes idées, dans un moteur

<!--
Tout ce qu'on a calculé à la main existe dans Unity : sommets, matrices,
caméra, lumière, boucle update. Le moteur les range dans des objets et des
composants qu'on manipule à la souris, et on n'écrit du code que pour ce
qui change. Ce bloc est adapté du tutoriel « Game Objects and Scripts » de
Catlike Coding (Jasper Flick).
-->

---
layout: split
breadcrumb: 4 — Introduction à Unity
---

# Le projet : une horloge

Une horloge à aiguilles qui donne l'heure de l'ordinateur.

<div class="mt-6 text-base">

Trois idées, dans l'ordre :

<v-clicks>

- des **objets** faits de **composants**
- une **hiérarchie** : les enfants suivent leur parent
- un **script** : notre propre composant

</v-clicks>

</div>

::right::

<div>
<ZoomImage src="/ressources/img/u10-continu.png" alt="L'horloge terminée : cadran blanc, douze repères gris, aiguilles noires et trotteuse rouge" class="w-full object-contain" />
</div>

<p class="ndp-credit">D'après <a href="https://catlikecoding.com/unity/tutorials/basics/game-objects-and-scripts/">Game Objects and Scripts</a>, Jasper Flick, Catlike Coding · code MIT-0</p>

<!--
Les étapes U1 à U5 se font entièrement dans l'éditeur, sans code : on
construit l'horloge à la souris. Le code n'arrive qu'en U6, et il tient
en une vingtaine de lignes.
Licences : le code du tutoriel est sous MIT-0 (réutilisable sans
condition) ; son texte et ses images sont sous CC BY-NC-SA 4.0. Les
diapos sont écrites à neuf, les images sont nos propres rendus.
-->

---
layout: split
breadcrumb: 4 — Introduction à Unity / Étape U1
clicks: 6
---

# Étape U1 — Le projet et l'éditeur

<div class="text-base">

<v-clicks>

- **Unity Hub** installe les versions de Unity et ouvre les projets
- Nouveau projet, modèle **3D** : une scène `SampleScene` avec une caméra et une lumière
- *Edit › Project Settings › Player › Other Settings* : **Color Space** sur **Linear**

</v-clicks>

</div>

::right::

<SchemaEditeur :steps="$clicks" />

<!--
Un clic par fenêtre : Hierarchy, Scene, Game, Inspector, Project, Console.
Les trois puces se révèlent en même temps que les trois premières fenêtres.
Linear : les calculs de lumière se font sur des valeurs linéaires, comme
en 11a de Code et pixels (versLineaire). Gamma n'existe plus que pour du
vieux matériel.
TODO : vérifier sur la version installée en salle le nom exact du modèle
(Unity 6 propose « Universal 3D », URP) et si Linear est déjà le réglage
par défaut.
-->

---
layout: default
breadcrumb: 4 — Introduction à Unity / Étape U1
---

# Se déplacer dans la fenêtre Scene

<div class="grid grid-cols-2 gap-8 mt-4 text-base">

<div>

| Geste | Effet |
|---|---|
| <kbd>Alt</kbd> + glisser | tourner autour de la scène |
| molette | zoomer |
| flèches | se déplacer |
| <kbd>F</kbd> | cadrer l'objet sélectionné |

</div>

<div>

<v-clicks>

- Dans la Hierarchy, l'**œil** cache un objet dans la vue Scene, la **main** le rend non sélectionnable
- On cache *Main Camera* et *Directional Light* pour y voir clair : ils restent actifs en jeu

</v-clicks>

</div>

</div>

<!--
Sur Mac, Alt = Option. Faire manipuler tout de suite : chacun tourne autour
de la scène vide jusqu'à être à l'aise.
-->

---
layout: split
breadcrumb: 4 — Introduction à Unity / Étape U2
---

# Étape U2 — Un objet vide

*GameObject › Create Empty*, renommé **Clock**.

<div class="mt-4 text-base">

<v-clicks>

- Un objet vide n'a qu'un composant : la **Transform**
- Position, rotation, échelle : c'est la **matrice model** de l'étape 0B, rangée dans un panneau
- Tout le reste (forme, couleur, comportement) s'ajoute en **composants**

</v-clicks>

</div>

::right::

| Transform | X | Y | Z |
|---|---|---|---|
| Position | 0 | 0 | 0 |
| Rotation | 0 | 0 | 0 |
| Scale | 1 | 1 | 1 |

<!--
L'astérisque à côté du nom de la scène : elle n'est pas sauvegardée.
Ctrl+S souvent. La Transform est la seule chose qu'on ne peut pas retirer
d'un objet.
-->

---
layout: default
breadcrumb: 4 — Introduction à Unity / Étape U2
---

# Les outils de manipulation

<div class="grid grid-cols-2 gap-8 mt-4 text-base">

<div>

| Touche | Outil |
|---|---|
| <kbd>Q</kbd> | la main : déplacer la vue |
| <kbd>W</kbd> | déplacer l'objet |
| <kbd>E</kbd> | tourner l'objet |
| <kbd>R</kbd> | changer son échelle |
| <kbd>T</kbd> | rectangle (2D et interface) |
| <kbd>Y</kbd> | les trois à la fois |

</div>

<div>

<v-clicks>

- Les poignées apparaissent dans la fenêtre **Scene**, pas dans Game
- Les flèches ont les couleurs des axes : **X rouge, Y vert, Z bleu**, comme dans nos programmes
- Taper une valeur dans l'Inspector est plus précis que glisser : c'est ce qu'on fera

</v-clicks>

</div>

</div>

<!--
Les touches QWERTY sont alignées sur un clavier QWERTY : sur AZERTY, ce
sont A, Z, E, R, T, Y — les lettres sur la même position physique. TODO :
vérifier en salle.
-->

---
layout: split
breadcrumb: 4 — Introduction à Unity / Étape U3
---

# Étape U3 — Le cadran

*GameObject › 3D Object › Cylinder*. Il arrive avec trois composants :

<div class="mt-3 text-base">

<v-clicks>

- **Mesh Filter** : la forme, une liste de sommets et de triangles — notre `ofMesh` de 1C
- **Mesh Renderer** : la dessine avec un matériau — notre `faces.draw()`
- **Capsule Collider** : pour la physique. Inutile ici : *Remove Component*

</v-clicks>

</div>

::right::

<div>
<ZoomImage src="/ressources/img/u3-cadran.png" alt="Un disque blanc épais, vu de biais" class="w-full object-contain" />
</div>

<!--
Un objet Unity = une Transform + une pile de composants. Le cylindre n'est
qu'un objet vide auquel Unity a ajouté ces trois-là.
-->

---
layout: split
breadcrumb: 4 — Introduction à Unity / Étape U3
---

# Un cylindre aplati et tourné

| Face | X | Y | Z |
|---|---|---|---|
| Position | 0 | 0 | 0 |
| Rotation | **90** | 0 | 0 |
| Scale | **10** | **0.2** | **10** |

<div class="mt-4 text-base">

<v-clicks>

- Le cylindre de Unity fait 2 de haut : 0.2 donne un disque épais de 0.4
- La rotation de 90° en X le couche face à la caméra
- Renommé **Face**, puis glissé sur **Clock** : il devient son **enfant**

</v-clicks>

</div>

::right::

<div v-click class="text-base">

**Le repère de Unity**

- X à droite, Y en haut, **Z vers le fond**
- OpenGL (nos programmes) : Z vers nous, la caméra regarde vers −Z
- Unity est en repère **main gauche** : même calculs, un signe de Z qui change

</div>

<!--
Faire tourner la vue pour que la flèche bleue (Z) s'éloigne : on regarde
alors l'horloge de face, comme la caméra.
Enfant : sa Transform est maintenant exprimée dans le repère de Clock. Si
on déplace Clock, le cadran suit.
-->

---
layout: split
breadcrumb: 4 — Introduction à Unity / Étape U4
---

# Étape U4 — Les douze heures

*GameObject › 3D Object › Cube*, nommé **Hour Indicator 12**, enfant de Clock.
On retire son **Box Collider**.

| Hour Indicator 12 | X | Y | Z |
|---|---|---|---|
| Position | 0 | **4** | **−0.25** |
| Rotation | 0 | 0 | 0 |
| Scale | **0.5** | **1** | **0.1** |

::right::

<div>
<ZoomImage src="/ressources/img/u4-heures.png" alt="Le cadran blanc vu de face avec ses douze repères gris" class="w-full object-contain" />
</div>

<!--
Z = −0.25 : vers la caméra, donc devant le cadran (qui va de −0.2 à 0.2).
Sinon le bloc serait à moitié noyé dans le disque.
-->

---
layout: default
breadcrumb: 4 — Introduction à Unity / Étape U4
---

# Un matériau : la couleur

<div class="grid grid-cols-2 gap-8 mt-4 text-base">

<div>

<v-clicks>

- *Assets › Create › Material*, nommé **Hour Indicator**
- Sa couleur de base : **494949**, un gris foncé
- On le glisse sur le cube, dans la Scene ou la Hierarchy
- Le Mesh Renderer le prend comme matériau : la forme ne change pas, seul l'aspect change

</v-clicks>

</div>

<div v-click>

Un **matériau** = un shader + ses réglages.

C'est le `cube.frag` de l'étape 1F, avec ses valeurs exposées dans l'Inspector au lieu d'être écrites dans le code.

</div>

</div>

<!--
Le champ s'appelle Albedo avec le pipeline de rendu intégré, Base Map avec
URP. TODO : vérifier le nom sur la version installée en salle.
Ranger les trois matériaux dans un dossier Materials à la fin de U5.
-->

---
layout: split
breadcrumb: 4 — Introduction à Unity / Étape U4
---

# Dupliquer, calculer, placer

*Edit › Duplicate* (<kbd>Ctrl</kbd>+<kbd>D</kbd>), puis on tape les valeurs. Toutes à Z = −0.25.

<div class="mt-3 text-base">

<v-clicks>

- Une heure = 360° / 12 = **30°**, dans le sens horaire
- Position : rayon 4 × (sin, cos). Pour 1 h : 4 × sin 30° = **2**, 4 × cos 30° ≈ **3.464**
- Rotation **négative** : Unity tourne dans le sens inverse des aiguilles d'une montre

</v-clicks>

</div>

::right::

| Heure | X | Y | Rot. Z |
|---|---|---|---|
| 12 | 0 | 4 | 0 |
| 1 | 2 | 3.464 | −30 |
| 2 | 3.464 | 2 | −60 |
| 3 | 4 | 0 | 90 |
| 4 | 3.464 | −2 | 60 |
| 5 | 2 | −3.464 | 30 |
| 6 | 0 | −4 | 0 |
| 7 | −2 | −3.464 | −30 |
| 8 | −3.464 | −2 | −60 |
| 9 | −4 | 0 | 90 |
| 10 | −3.464 | 2 | 60 |
| 11 | −2 | 3.464 | 30 |

<!--
La trigonométrie du cours 13 de Code et pixels. Les symétries évitent de
tout recalculer : 6 = 12 avec Y opposé ; 4 et 5 = 2 et 1 avec Y et la
rotation opposés ; 7 à 11 = 5 à 1 avec X et la rotation opposés.
Un bloc symétrique tourné de 90° ou de −90° a le même aspect, d'où 90
pour 3 h et 9 h ; de même 60 pour 4 h au lieu de −120.
Pour voir l'horloge de face : cliquer le cône Z du gizmo de la vue.
-->

---
layout: split
breadcrumb: 4 — Introduction à Unity / Étape U5
---

# Étape U5 — Les aiguilles

On duplique **Hour Indicator 12** en **Hours Arm**, avec un nouveau matériau **Clock Arm**, noir (**000000**).

| Hours Arm | X | Y | Z |
|---|---|---|---|
| Position | 0 | **0.75** | −0.25 |
| Scale | **0.3** | **2.5** | 0.1 |

<div v-click class="mt-3 text-base">

Problème : en tournant, l'aiguille pivote **autour de son propre centre**, pas autour du centre de l'horloge.

</div>

::right::

<div>
<ZoomImage src="/ressources/img/u5-aiguille-heures.png" alt="L'horloge avec la seule aiguille des heures, pointée sur midi" class="w-full object-contain" />
</div>

<!--
Y = 0.75 : l'aiguille dépasse un peu de l'autre côté du centre, comme un
contrepoids. Faire tourner Hours Arm à la main (E) pour montrer le
problème avant de donner la solution.
-->

---
layout: split
breadcrumb: 4 — Introduction à Unity / Étape U5
---

# Le pivot : un objet vide au centre

<div class="text-base">

<v-clicks>

- Clic droit sur Clock › *Create Empty* : **Hours Arm Pivot**, en (0, 0, 0)
- On glisse **Hours Arm** dedans : l'aiguille devient enfant du pivot
- On tourne le **pivot**, et l'aiguille, décalée en Y dans son repère, tourne autour du centre
- C'est l'ordre des transformations de l'étape 0B : rotation du pivot, puis décalage de l'aiguille

</v-clicks>

</div>

::right::

<div v-click class="text-base">

**Dans la barre d'outils**, le bouton *Center / Pivot* choisit où apparaissent les poignées de rotation : sur **Pivot**, elles sont à l'origine de l'objet.

</div>

<!--
Faire le lien explicite avec le schéma de 0B : T·R tourne sur place, R·T
orbite. Le pivot, c'est R appliqué avant le T de l'aiguille.
-->

---
layout: default
breadcrumb: 4 — Introduction à Unity / Étape U5
---

# Trois pivots, trois aiguilles

On duplique deux fois le pivot : **Minutes Arm Pivot** et **Seconds Arm Pivot**, aiguilles renommées. On ne règle que les aiguilles :

| Aiguille | Position Y | Position Z | Scale X | Scale Y | Matériau |
|---|---|---|---|---|---|
| Hours Arm | 0.75 | −0.25 | 0.3 | 2.5 | Clock Arm, 000000 |
| Minutes Arm | **1** | **−0.35** | **0.2** | **4** | Clock Arm, 000000 |
| Seconds Arm | **1.25** | **−0.45** | **0.1** | **5** | nouveau, **B30000** |

<div v-click class="mt-4 text-base">

Chaque aiguille est un peu plus près de la caméra que la précédente : la trotteuse passe devant tout. On range les trois matériaux dans un dossier **Materials**, et *File › Save*.

</div>

<!--
Le tutoriel ne nomme pas le matériau rouge : l'appeler Seconds Arm par
exemple. Éteindre la grille de la vue Scene pour mieux voir.
-->

---
layout: default
breadcrumb: 4 — Introduction à Unity / Étape U5
clicks: 4
---

# La hiérarchie, ce sont des matrices

<div class="mt-2 mx-auto" style="max-width: 46rem">
<SchemaHierarchie :steps="$clicks" />
</div>

<!--
Un clic par niveau : le cadran, les heures, les pivots et leurs aiguilles,
puis la lecture en matrices. Unity fait pour chaque objet la multiplication
qu'on faisait avec ofPushMatrix / ofTranslate / ofRotateDeg dans le
vaisseau : la Transform du parent, puis celle de l'enfant.
-->

---
layout: split
breadcrumb: 4 — Introduction à Unity / Étape U6
---

# Étape U6 — Un script, un composant

*Assets › Create › Scripting › MonoBehaviour Script*, nommé **Clock**, rangé dans un dossier **Scripts**.

<div class="mt-3 text-base">

<v-clicks>

- Le fichier `Clock.cs` doit porter **le nom de la classe** : sinon Unity ne trouve pas le composant
- On efface le modèle et on écrit ceci

</v-clicks>

</div>

::right::

```csharp
using UnityEngine;

public class Clock : MonoBehaviour {

	[SerializeField]
	Transform hoursPivot, minutesPivot, secondsPivot;
}
```

<!--
Le code est en C#, pas en C++ : même famille, la syntaxe se lit tout de
suite. Les noms sont en anglais, comme dans tout le code Unity.
TODO : le menu s'appelait « C# Script » avant Unity 6 ; vérifier sur la
version installée en salle.
-->

---
layout: split
breadcrumb: 4 — Introduction à Unity / Étape U6
---

# Ligne par ligne

```csharp
using UnityEngine;

public class Clock : MonoBehaviour {

	[SerializeField]
	Transform hoursPivot, minutesPivot, secondsPivot;
}
```

::right::

<div class="text-base">

<v-clicks>

- `using UnityEngine;` : on utilise les classes de Unity sans écrire `UnityEngine.` devant
- `public class Clock` : un **type**, comme une `struct` du cours 08, qui a aussi du comportement
- `: MonoBehaviour` : Clock **est** un composant, qu'on peut poser sur un objet
- Trois champs de type `Transform` : de quoi atteindre les trois pivots
- `[SerializeField]` : le champ reste privé, mais apparaît dans l'Inspector

</v-clicks>

</div>

<!--
Pourquoi pas public ? Un champ public est modifiable par n'importe quel
autre script. Privé + SerializeField : réglable dans l'éditeur, protégé
dans le code. Une virgule déclare plusieurs champs du même type, qui
partagent l'attribut.
-->

---
layout: split
breadcrumb: 4 — Introduction à Unity / Étape U6
---

# Relier le script à la scène

<div class="text-base">

<v-clicks>

- On glisse le script sur l'objet **Clock** (ou *Add Component › Clock*)
- L'Inspector montre trois champs vides : *Hours Pivot*, *Minutes Pivot*, *Seconds Pivot*
- On y glisse les trois pivots depuis la Hierarchy
- Le code ne cherche rien : c'est l'éditeur qui fait le lien

</v-clicks>

</div>

::right::

<div v-click class="text-base">

C'est la grande différence avec openFrameworks : **la scène est construite dans l'éditeur**, le code ne fait que ce qui change.

</div>

<p class="ndp-credit">📄 <a href="/ressources/unity_u6_composant/Clock.cs" download>Clock.cs</a> (étape U6)</p>

<!--
Si le script a une erreur de compilation, Unity refuse de l'ajouter :
regarder la Console.
-->

---
layout: split
breadcrumb: 4 — Introduction à Unity / Étape U7
---

# Étape U7 — Tourner par le code

```csharp
using UnityEngine;

public class Clock : MonoBehaviour {

	[SerializeField]
	Transform hoursPivot, minutesPivot, secondsPivot;

	void Awake () {
		hoursPivot.localRotation = Quaternion.Euler(0, 0, -30);
	}
}
```

::right::

<div class="text-base">

<v-clicks>

- `Awake` : Unity l'appelle **une fois**, au réveil du composant — notre `setup()`
- `Quaternion.Euler(x, y, z)` : une rotation, donnée en **degrés** autour des trois axes
- `localRotation` : la rotation **par rapport au parent**, celle de l'Inspector
- −30 : une heure, dans le sens horaire

</v-clicks>

</div>

<!--
Quaternion : la façon dont Unity stocke une rotation (pas de blocage de
cardan, se combine bien). On ne le construit jamais à la main : Euler fait
la conversion.
rotation (sans local) serait la rotation dans le monde : pour un enfant
d'un objet tourné, ce n'est pas la même chose.
Awake n'est pas public : Unity trouve ses méthodes spéciales quel que soit
leur accès.
-->

---
layout: split
breadcrumb: 4 — Introduction à Unity / Étape U7
---

# Jouer

Le bouton **Play** (<kbd>Ctrl</kbd>+<kbd>P</kbd>) lance la scène : la fenêtre Game montre ce que voit la caméra.

<div class="mt-4 text-base">

<v-clicks>

- L'aiguille des heures montre **une heure**, toujours
- Ce qu'on change dans la scène pendant le jeu est **perdu** en sortant du mode Play
- On ressort du mode Play avant de continuer

</v-clicks>

</div>

::right::

<div>
<ZoomImage src="/ressources/img/u7-une-heure.png" alt="L'horloge vue par la caméra : l'aiguille des heures sur 1, les deux autres sur 12" class="w-full object-contain" />
</div>

<p class="ndp-credit">📄 <a href="/ressources/unity_u7_rotation/Clock.cs" download>Clock.cs</a> (étape U7)</p>

<!--
La caméra par défaut est en (0, 1, −10) : l'horloge, centrée en 0, est
un peu basse dans l'image. On peut remonter la caméra ou descendre
l'horloge, au choix.
Le piège classique : passer dix minutes à régler la scène en mode Play et
tout perdre. Unity teinte l'interface pendant le jeu (réglable).
-->

---
layout: split
breadcrumb: 4 — Introduction à Unity / Étape U8
---

# Étape U8 — L'heure réelle

D'abord, vérifier qu'on sait lire l'heure :

```csharp
using System;
using UnityEngine;

	void Awake () {
		Debug.Log(DateTime.Now);
		hoursPivot.localRotation = Quaternion.Euler(0, 0, -30);
	}
```

::right::

<div class="text-base">

<v-clicks>

- `DateTime` vient de .NET, dans l'espace de noms `System` : d'où le second `using`
- `DateTime.Now` : la date et l'heure de l'ordinateur
- `Debug.Log` écrit dans la **Console** : notre `cout` du cours 04

</v-clicks>

</div>

<!--
Lancer Play : la date et l'heure apparaissent dans la Console et dans la
barre d'état en bas de l'éditeur. Cette ligne de test disparaît à la
diapo suivante.
-->

---
layout: split
breadcrumb: 4 — Introduction à Unity / Étape U8
---

# Des heures aux degrés

```csharp
using System;
using UnityEngine;

public class Clock : MonoBehaviour {

	const float hoursToDegrees = -30f, minutesToDegrees = -6f, secondsToDegrees = -6f;

	[SerializeField]
	Transform hoursPivot, minutesPivot, secondsPivot;
```

```csharp
	void Awake () {
		DateTime time = DateTime.Now;
		hoursPivot.localRotation =
			Quaternion.Euler(0f, 0f, hoursToDegrees * time.Hour);
		minutesPivot.localRotation =
			Quaternion.Euler(0f, 0f, minutesToDegrees * time.Minute);
		secondsPivot.localRotation =
			Quaternion.Euler(0f, 0f, secondsToDegrees * time.Second);
	}
}
```

::right::

<div class="text-base">

<v-clicks>

- 360° / 12 = **30°** par heure ; 360° / 60 = **6°** par minute et par seconde
- `const` : une constante nommée, comme le `constexpr` de nos programmes
- `-30f` : le **f** fait un `float` ; sans lui, c'est un `int`
- `time` : on lit l'heure **une seule fois**, les trois aiguilles sont d'accord

</v-clicks>

</div>

<p class="ndp-credit">📄 <a href="/ressources/unity_u8_heure/Clock.cs" download>Clock.cs</a> (étape U8)</p>

<!--
Lire DateTime.Now trois fois, c'est risquer qu'une seconde passe entre deux
lectures. La variable locale n'existe que pendant l'appel d'Awake.
L'horloge est juste... au lancement, puis elle s'arrête : Awake n'est
appelée qu'une fois.
-->

---
layout: split
breadcrumb: 4 — Introduction à Unity / Étape U9
---

# Étape U9 — Animer

```csharp
	void Update () {
		DateTime time = DateTime.Now;
		hoursPivot.localRotation =
			Quaternion.Euler(0f, 0f, hoursToDegrees * time.Hour);
		minutesPivot.localRotation =
			Quaternion.Euler(0f, 0f, minutesToDegrees * time.Minute);
		secondsPivot.localRotation =
			Quaternion.Euler(0f, 0f, secondsToDegrees * time.Second);
	}
```

<div class="mt-3 text-base">

<v-clicks>

- Un seul mot change : `Awake` devient **`Update`**
- Unity appelle `Update` **à chaque frame**, puis dessine : la boucle `update()` / `draw()` d'openFrameworks
- Le composant a maintenant une case à cocher : décochée, `Update` n'est plus appelée

</v-clicks>

</div>

::right::

<div>
<ZoomImage src="/ressources/img/u9-crans.png" alt="L'horloge à 10 h 09 min 35 s : l'aiguille des heures pile sur 10" class="w-full object-contain" />
</div>

<p class="ndp-credit">📄 <a href="/ressources/unity_u9_update/Clock.cs" download>Clock.cs</a> (étape U9)</p>

<!--
L'image : 10 h 09 min 35 s. Regarder l'aiguille des heures : pile sur 10,
alors qu'il est presque 10 h 10. Les aiguilles avancent par crans. C'est
le problème de l'étape suivante.
-->

---
layout: split
breadcrumb: 4 — Introduction à Unity / Étape U10
---

# Étape U10 — En continu

```csharp
	void Update () {
		TimeSpan time = DateTime.Now.TimeOfDay;
		hoursPivot.localRotation =
			Quaternion.Euler(0f, 0f, hoursToDegrees * (float)time.TotalHours);
		minutesPivot.localRotation =
			Quaternion.Euler(0f, 0f, minutesToDegrees * (float)time.TotalMinutes);
		secondsPivot.localRotation =
			Quaternion.Euler(0f, 0f, secondsToDegrees * (float)time.TotalSeconds);
	}
```

<div class="mt-3 text-base">

<v-clicks>

- `TimeOfDay` : le temps depuis minuit, avec ses fractions. `TotalHours` vaut environ 10.16 à 10 h 09 min 35 s
- Les `Total…` sont des `double` ; Unity calcule en `float` : `(float)` **convertit**

</v-clicks>

</div>

::right::

<div class="grid grid-cols-1 gap-2">
<ZoomImage src="/ressources/img/u9-crans.png" alt="Par crans : l'aiguille des heures pile sur 10" class="w-full object-contain" />
<ZoomImage src="/ressources/img/u10-continu.png" alt="En continu : l'aiguille des heures juste après 10" class="w-full object-contain" />
</div>

<p class="ndp-credit">📄 <a href="/ressources/unity_u10_continu/Clock.cs" download>Clock.cs</a> (étape U10, final)</p>

<!--
Sans le cast, le compilateur refuse : double × float donne un double, et
Quaternion.Euler attend des float. Le float suffit pour presque tout dans
un jeu ; les très grandes distances demandent des astuces.
En haut : par crans (U9). En bas : en continu (U10), même instant.
Essaie : une horloge qui va dix fois plus vite ; une trotteuse qui saute
seconde par seconde mais des heures et minutes continues.
-->
