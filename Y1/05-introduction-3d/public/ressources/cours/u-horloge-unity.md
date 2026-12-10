# Cours U — Introduction à Unity : coder une horloge 3D

> **Avant** : étapes 0B (matrice model, ordre des transformations), 1C (`ofMesh`), 1F (shader) et V2 (`ofPushMatrix`) de ce module ; cours 04 (`cout`), 08 (`struct`) et 13 (trigonométrie) de *Code et pixels*.
> **Comment travailler** : les étapes U1 à U5 se font dans l'éditeur de Unity, à la souris, sans une ligne de code. À partir de U6, un seul fichier, `Clock.cs`, que tu modifies d'étape en étape. Chaque étape de code a sa référence téléchargeable : `unity_u6_composant/Clock.cs` … `unity_u10_continu/Clock.cs`.
> **Source** : adapté du tutoriel [Game Objects and Scripts](https://catlikecoding.com/unity/tutorials/basics/game-objects-and-scripts/) de Jasper Flick (Catlike Coding). Le code est sous licence MIT-0 ; ce texte est écrit à neuf et les images sont nos propres rendus.

Tout ce qu'on a calculé à la main dans ce module existe dans un moteur de jeu : des sommets, des matrices, une caméra, une lumière, une boucle qui tourne à chaque frame. Unity les range dans des **objets** faits de **composants**, qu'on règle à la souris ; on n'écrit du code que pour ce qui change.

Le projet : une horloge à aiguilles qui donne l'heure de l'ordinateur. Trois idées, dans l'ordre : des objets faits de composants, une **hiérarchie** où les enfants suivent leur parent, et un **script**, c'est-à-dire notre propre composant.

![L'horloge terminée : cadran blanc, douze repères gris, aiguilles noires et trotteuse rouge](../img/u10-continu.png)

**Une remarque sur les versions.** Ce document vise Unity 6. D'une version à l'autre, quelques noms de menus et de champs changent. Quand un point dépend de ta version, le document le signale par une remarque « Selon ta version de Unity » : si ce que tu vois à l'écran ne correspond pas, cherche l'équivalent le plus proche, ou demande.

## 1. Étape U1 — Le projet et l'éditeur

1. Ouvre **Unity Hub** : c'est lui qui installe les versions de Unity et qui ouvre les projets.
2. Crée un nouveau projet avec le modèle **3D**.
3. Dans *Edit › Project Settings › Player › Other Settings*, mets **Color Space** sur **Linear**.

> **Selon ta version de Unity** : le nom du modèle de projet varie. Unity 6 propose notamment « Universal 3D » (le pipeline de rendu URP). Prends celui qu'indique ton professeur. Linear peut aussi être déjà le réglage par défaut : vérifie simplement qu'il est sélectionné.

Le projet s'ouvre sur une scène, `SampleScene`, qui contient déjà une caméra (*Main Camera*) et une lumière (*Directional Light*). C'est l'équivalent de ce qu'on écrivait dans `setup()` avec `ofCamera` et `ofLight` : ici, ce sont des objets de la scène.

Pourquoi **Linear** ? Pour que les calculs de lumière se fassent sur des valeurs linéaires, comme au cours 11a de *Code et pixels* avec `versLineaire`. L'autre réglage, Gamma, ne sert plus qu'à du vieux matériel.

L'éditeur est découpé en six fenêtres. Repère-les une par une :

| Fenêtre | Ce qu'elle montre |
|---|---|
| **Hierarchy** | la liste des objets de la scène |
| **Scene** | la scène, vue de n'importe où : c'est là qu'on construit |
| **Game** | ce que voit la caméra : c'est ce que verra le joueur |
| **Inspector** | les composants de l'objet sélectionné, et leurs réglages |
| **Project** | les fichiers du projet : matériaux, scripts, modèles |
| **Console** | les messages et les erreurs |

### Se déplacer dans la fenêtre Scene

| Geste | Effet |
|---|---|
| <kbd>Alt</kbd> + glisser | tourner autour de la scène |
| molette | zoomer |
| flèches | se déplacer |
| <kbd>F</kbd> | cadrer l'objet sélectionné |

Sur Mac, <kbd>Alt</kbd> s'appelle <kbd>Option</kbd>.

Dans la Hierarchy, chaque objet a deux petites icônes : l'**œil** le cache dans la vue Scene, la **main** le rend non sélectionnable. Cache *Main Camera* et *Directional Light* pour y voir clair : ils restent actifs quand on lance le jeu, ils ne sont simplement plus dans tes jambes pendant que tu construis.

> **Essaie** : tourne autour de la scène vide, zoome, reviens, jusqu'à ce que ces gestes deviennent naturels. Sélectionne la caméra dans la Hierarchy, appuie sur <kbd>F</kbd>, et regarde ce qu'affiche l'Inspector.

## 2. Étape U2 — Un objet vide

*GameObject › Create Empty*, puis renomme l'objet **Clock** (le nom se tape en haut de l'Inspector). Sa Transform :

| Clock | X | Y | Z |
|---|---|---|---|
| Position | 0 | 0 | 0 |
| Rotation | 0 | 0 | 0 |
| Scale | 1 | 1 | 1 |

Un objet vide n'a qu'un composant : la **Transform**. Position, rotation, échelle : c'est la **matrice model** de l'étape 0B, rangée dans un panneau. Au lieu d'écrire `glm::translate`, `glm::rotate` et `glm::scale`, on tape neuf nombres. La Transform est d'ailleurs la seule chose qu'on ne peut pas retirer d'un objet : un objet existe forcément quelque part.

Tout le reste (une forme, une couleur, un comportement) s'ajoute sous forme de **composants**.

Un astérisque à côté du nom de la scène signale qu'elle n'est pas sauvegardée. Prends l'habitude de <kbd>Ctrl</kbd>+<kbd>S</kbd>.

### Les outils de manipulation

| Touche | Outil |
|---|---|
| <kbd>Q</kbd> | la main : déplacer la vue |
| <kbd>W</kbd> | déplacer l'objet |
| <kbd>E</kbd> | tourner l'objet |
| <kbd>R</kbd> | changer son échelle |
| <kbd>T</kbd> | rectangle (2D et interface) |
| <kbd>Y</kbd> | les trois à la fois |

Les poignées apparaissent dans la fenêtre **Scene**, pas dans Game. Leurs flèches ont les couleurs des axes : **X rouge, Y vert, Z bleu**, comme dans nos programmes. Glisser les poignées, c'est pratique pour essayer ; mais pour l'horloge, on **tape les valeurs** dans l'Inspector, c'est plus précis.

> **Selon ta version de Unity** : ces touches sont pensées pour un clavier QWERTY. Sur un clavier AZERTY, ce sont peut-être les touches à la même place physique qui répondent : <kbd>A</kbd>, <kbd>Z</kbd>, <kbd>E</kbd>, <kbd>R</kbd>, <kbd>T</kbd>, <kbd>Y</kbd>. Essaie les deux.

> **Essaie** : avec Clock sélectionné, passe d'un outil à l'autre et observe les poignées. Déplace Clock, puis remets sa position à (0, 0, 0) en tapant les valeurs.

## 3. Étape U3 — Le cadran

*GameObject › 3D Object › Cylinder*. Le cylindre arrive avec trois composants en plus de sa Transform :

- **Mesh Filter** : la forme, une liste de sommets et de triangles — notre `ofMesh` de l'étape 1C ;
- **Mesh Renderer** : il dessine cette forme avec un matériau — notre `faces.draw()` ;
- **Capsule Collider** : une forme simplifiée pour la physique. Inutile ici : retire-le avec *Remove Component*, dans le petit menu à droite du titre du composant.

Un objet Unity, c'est donc une Transform et une pile de composants. Le cylindre n'est rien d'autre qu'un objet vide auquel Unity a ajouté ces trois-là d'office.

Règle ensuite sa Transform et renomme-le **Face** :

| Face | X | Y | Z |
|---|---|---|---|
| Position | 0 | 0 | 0 |
| Rotation | **90** | 0 | 0 |
| Scale | **10** | **0.2** | **10** |

Enfin, dans la Hierarchy, glisse **Face** sur **Clock** : il devient son **enfant**, et apparaît en retrait sous lui.

![Un disque blanc épais, vu de biais](../img/u3-cadran.png)

Le cylindre de Unity fait 2 de haut : une échelle de 0.2 en Y en fait un disque épais de **0.4**, qui va de −0.2 à 0.2. L'échelle de 10 en X et en Z lui donne son diamètre. Sans rotation, son axe resterait vertical, et le disque serait posé à plat, comme une pièce sur une table : la rotation de 90° autour de X le redresse, face à la caméra.

Être l'enfant de Clock veut dire que la Transform de Face est maintenant exprimée **dans le repère de Clock**. Si on déplace Clock, le cadran suit. Comme Clock est à l'origine, sans rotation ni changement d'échelle, les valeurs de Face ne changent pas au moment où il devient son enfant.

**Le repère de Unity.** X va à droite, Y en haut, et **Z vers le fond**. Dans nos programmes OpenGL, c'était l'inverse : Z venait vers nous, et la caméra regardait vers −Z. Unity est en repère **main gauche** : les mêmes calculs, avec un signe de Z qui change. Retiens surtout la conséquence pratique : dans Unity, ce qui est **plus près de la caméra** a un Z **plus petit**.

> **Essaie** : fais tourner la vue Scene jusqu'à ce que la flèche bleue (Z) s'éloigne de toi : tu regardes alors l'horloge de face, comme la caméra. Puis sélectionne Clock et déplace-le avec l'outil <kbd>W</kbd> : le cadran suit. <kbd>Ctrl</kbd>+<kbd>Z</kbd> pour revenir.

## 4. Étape U4 — Les douze heures

*GameObject › 3D Object › Cube*, nommé **Hour Indicator 12**, enfant de Clock. Retire son **Box Collider**, pour la même raison que celui du cylindre.

| Hour Indicator 12 | X | Y | Z |
|---|---|---|---|
| Position | 0 | **4** | **−0.25** |
| Rotation | 0 | 0 | 0 |
| Scale | **0.5** | **1** | **0.1** |

Le cube de Unity fait 1 de côté : le repère est un petit bloc de 0.5 de large, 1 de haut et 0.1 d'épaisseur, placé à 4 au-dessus du centre.

Pourquoi Z = −0.25 ? Le cadran va de −0.2 à 0.2 ; le bloc, épais de 0.1, va donc de −0.3 à −0.2. Il est posé **devant** le cadran, du côté de la caméra (Z plus petit). Avec Z = 0, il serait à moitié noyé dans le disque.

Pourquoi enfant de Clock, et pas de Face ? Parce qu'un enfant hérite aussi de l'**échelle** de son parent. Dans le repère de Face, écrasé à 0.2 et étiré à 10, les valeurs du tableau ne voudraient plus rien dire.

### Un matériau : la couleur

1. *Assets › Create › Material*, nommé **Hour Indicator**.
2. Sa couleur de base : **494949**, un gris foncé.
3. Glisse le matériau sur le cube, dans la vue Scene ou dans la Hierarchy.

> **Selon ta version de Unity** : le champ de la couleur de base s'appelle **Albedo** avec le pipeline de rendu intégré, **Base Map** avec URP. C'est le même réglage.

Le Mesh Renderer prend ce matériau : la forme ne change pas, seul l'aspect change. Un **matériau**, c'est un shader et ses réglages. C'est le `cube.frag` de l'étape 1F, avec ses valeurs exposées dans l'Inspector au lieu d'être écrites dans le code.

### Dupliquer, calculer, placer

*Edit › Duplicate* (<kbd>Ctrl</kbd>+<kbd>D</kbd>) onze fois, renomme chaque copie d'après son heure (**Hour Indicator 1**, **Hour Indicator 2**…), puis tape les valeurs. Tous les repères restent à **Z = −0.25** ; la rotation se règle autour de Z, les deux autres rotations restent à 0.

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

![Le cadran blanc vu de face avec ses douze repères gris](../img/u4-heures.png)

D'où viennent ces nombres ? C'est la trigonométrie du cours 13 de *Code et pixels*.

- Une heure, c'est 360° / 12 = **30°**, dans le sens horaire.
- La position est sur un cercle de rayon 4 : X = 4 × sin(angle), Y = 4 × cos(angle). Pour 1 h : 4 × sin 30° = **2**, et 4 × cos 30° ≈ **3.464**. (On part de midi, en haut, d'où le sinus pour X et le cosinus pour Y.)
- La rotation est **négative** : Unity tourne dans le sens inverse des aiguilles d'une montre, donc −30 tourne le bloc de 30° dans le sens horaire.

Inutile de tout recalculer : les **symétries** font le travail. 6 h, c'est 12 h avec Y opposé ; 4 h et 5 h, ce sont 2 h et 1 h avec Y et la rotation opposés ; 7 h à 11 h, ce sont 5 h à 1 h avec X et la rotation opposés.

Et deux valeurs qui surprennent : 90 pour 3 h (on attendrait −90) et 60 pour 4 h (on attendrait −120). Un bloc symétrique tourné d'un demi-tour a exactement le même aspect : −90 et 90 donnent le même repère, −120 et 60 aussi.

> **Essaie** : pour voir l'horloge bien de face, clique sur le cône bleu (Z) du petit gizmo des axes, en haut à droite de la vue Scene. Vérifie que tes douze repères tombent juste. Puis calcule toi-même, sans le tableau, la position de 2 h.

## 5. Étape U5 — Les aiguilles

Duplique **Hour Indicator 12** et renomme la copie **Hours Arm**. Crée un nouveau matériau, **Clock Arm**, noir (**000000**), et glisse-le sur l'aiguille.

| Hours Arm | X | Y | Z |
|---|---|---|---|
| Position | 0 | **0.75** | −0.25 |
| Scale | **0.3** | **2.5** | 0.1 |

L'aiguille est plus fine et plus longue que les repères. Son centre est à Y = 0.75, pas à 0 : elle dépasse un peu de l'autre côté du centre, comme le contrepoids d'une vraie aiguille.

Fais-la maintenant tourner à la main, avec l'outil <kbd>E</kbd>. **Problème** : elle pivote autour de **son propre centre**, pas autour du centre de l'horloge.

### Le pivot : un objet vide au centre

1. Clic droit sur Clock › *Create Empty* : nomme-le **Hours Arm Pivot**, en (0, 0, 0).
2. Glisse **Hours Arm** dedans : l'aiguille devient l'enfant du pivot.
3. Tourne maintenant le **pivot** (rotation en Z), pas l'aiguille.

L'aiguille tourne autour du centre de l'horloge. Elle est décalée de 0.75 en Y **dans le repère du pivot** ; quand le pivot tourne, ce repère tourne avec lui, et le décalage aussi.

C'est l'**ordre des transformations** de l'étape 0B. Tourner puis décaler, ou décaler puis tourner, ne donne pas le même résultat : l'un tourne sur place, l'autre fait orbiter. Le pivot, c'est la rotation R appliquée **avant** le décalage T de l'aiguille.

Dans la barre d'outils, un bouton *Center / Pivot* choisit où apparaissent les poignées de rotation. Sur **Pivot**, elles sont à l'origine de l'objet : c'est ce réglage qu'il faut pour voir où un objet tourne vraiment.

### Trois pivots, trois aiguilles

Duplique deux fois le pivot : **Minutes Arm Pivot** et **Seconds Arm Pivot**, et renomme leurs aiguilles **Minutes Arm** et **Seconds Arm**. On ne règle que les aiguilles :

| Aiguille | Position Y | Position Z | Scale X | Scale Y | Matériau |
|---|---|---|---|---|---|
| Hours Arm | 0.75 | −0.25 | 0.3 | 2.5 | Clock Arm, 000000 |
| Minutes Arm | **1** | **−0.35** | **0.2** | **4** | Clock Arm, 000000 |
| Seconds Arm | **1.25** | **−0.45** | **0.1** | **5** | nouveau, **B30000** |

La trotteuse a son propre matériau rouge, **B30000** : appelle-le par exemple **Seconds Arm**. Chaque aiguille est un peu plus près de la caméra que la précédente (Z de plus en plus petit) : la trotteuse passe devant tout.

Range les trois matériaux dans un dossier **Materials** de la fenêtre Project, puis *File › Save*.

![L'horloge avec ses trois aiguilles superposées, pointées sur midi](../img/u5-aiguilles.png)

### La hiérarchie, ce sont des matrices

Voici ta Hierarchy à la fin de l'étape :

```text
SampleScene
├── Main Camera
├── Directional Light
└── Clock
    ├── Face
    ├── Hour Indicator 12
    ├── Hour Indicator 1
    ├── …                     (jusqu'à Hour Indicator 11)
    ├── Hours Arm Pivot
    │   └── Hours Arm
    ├── Minutes Arm Pivot
    │   └── Minutes Arm
    └── Seconds Arm Pivot
        └── Seconds Arm
```

Chaque Transform est une matrice model ; un enfant multiplie celle de son parent. Pour dessiner la trotteuse, Unity calcule :

```text
Clock · Seconds Arm Pivot · Seconds Arm
tout       tourne,           décalée de
l'objet    en (0, 0, 0)      1.25 en Y
```

C'est exactement ce qu'on faisait à la main dans le vaisseau (étape V2) avec `ofPushMatrix`, `ofTranslate` et `ofRotateDeg` : la transformation du parent, puis celle de l'enfant. Unity fait cette multiplication pour chaque objet, à chaque frame.

> **Essaie** : tourne **Clock** de 30° autour de Y. Toute l'horloge pivote, aiguilles comprises. Remets 0. Puis tourne chacun des trois pivots à la main pour mettre l'horloge à 3 h 00.

## 6. Étape U6 — Un script, un composant

*Assets › Create › Scripting › MonoBehaviour Script*, nommé **Clock**, rangé dans un dossier **Scripts**. Ouvre-le (double-clic), efface le modèle que Unity a écrit, et remplace-le par ceci :

```csharp
using UnityEngine;

public class Clock : MonoBehaviour {

	// Privé, mais visible et sauvegardé dans l'Inspector grâce à l'attribut.
	// On y glisse les objets Hours/Minutes/Seconds Arm Pivot de la scène.
	[SerializeField]
	Transform hoursPivot, minutesPivot, secondsPivot;
}
```

> **Selon ta version de Unity** : avant Unity 6, cette entrée du menu s'appelait « C# Script ».

Le fichier `Clock.cs` doit porter **le même nom que la classe** : sinon, Unity ne trouve pas le composant. Si tu renommes l'un, renomme l'autre.

Le code est en **C#**, pas en C++ : c'est la même famille, la syntaxe se lit tout de suite. Les noms sont en anglais, comme dans tout le code Unity. Ligne par ligne :

- `using UnityEngine;` : on utilise les classes de Unity sans écrire `UnityEngine.` devant chacune.
- `public class Clock` : un **type**, comme une `struct` du cours 08, qui a en plus du comportement (des fonctions, qu'on écrira à l'étape suivante).
- `: MonoBehaviour` : Clock **est** un composant, qu'on peut poser sur un objet, comme un Mesh Renderer.
- Trois champs de type `Transform` : de quoi atteindre les trois pivots. La virgule déclare plusieurs champs du même type, qui partagent l'attribut placé au-dessus.
- `[SerializeField]` : le champ reste **privé**, mais il apparaît dans l'Inspector.

Pourquoi pas `public` ? Un champ public peut être modifié par n'importe quel autre script. Privé avec `[SerializeField]`, il est réglable dans l'éditeur et protégé dans le code.

### Relier le script à la scène

1. Glisse le script sur l'objet **Clock** (ou, Clock sélectionné : *Add Component › Clock*).
2. L'Inspector montre trois champs vides : *Hours Pivot*, *Minutes Pivot*, *Seconds Pivot*.
3. Glisse les trois pivots depuis la Hierarchy dans ces trois champs.

Le code ne cherche rien : c'est l'éditeur qui fait le lien entre les champs et les objets. C'est la grande différence avec openFrameworks : **la scène est construite dans l'éditeur**, et le code ne fait que ce qui change.

Si le script contient une erreur de compilation, Unity refuse de l'ajouter : regarde la **Console**, elle donne le fichier et la ligne.

Référence : `unity_u6_composant/Clock.cs`.

> **Essaie** : vide un des trois champs dans l'Inspector, puis remplis-le à nouveau. Puis efface le point-virgule de la ligne `Transform …`, sauvegarde, reviens dans Unity et lis ce que dit la Console. Remets le point-virgule.

## 7. Étape U7 — Tourner par le code

Ajoute une méthode `Awake` à la classe :

```csharp
using UnityEngine;

public class Clock : MonoBehaviour {

	[SerializeField]
	Transform hoursPivot, minutesPivot, secondsPivot;

	void Awake () {
		// localRotation : la rotation par rapport au parent (celle de l'Inspector).
		// Unity tourne dans le sens inverse des aiguilles : -30 = sens horaire.
		hoursPivot.localRotation = Quaternion.Euler(0, 0, -30);
	}
}
```

Lance la scène avec le bouton **Play** (<kbd>Ctrl</kbd>+<kbd>P</kbd>) : la fenêtre Game montre ce que voit la caméra. L'aiguille des heures montre **une heure**, toujours.

![L'horloge vue par la caméra : l'aiguille des heures sur 1, les deux autres sur 12](../img/u7-une-heure.png)

- `Awake` : Unity l'appelle **une fois**, au réveil du composant, c'est-à-dire au lancement du mode Play. C'est notre `setup()`. Elle n'a pas besoin d'être publique : Unity trouve ses méthodes spéciales quel que soit leur accès.
- `Quaternion.Euler(x, y, z)` : une rotation, donnée en **degrés** autour des trois axes. Un *quaternion* est la façon dont Unity stocke une rotation, parce qu'elle se combine bien et évite le blocage de cardan. On n'en construit jamais un à la main : `Euler` fait la conversion depuis les trois angles qu'on connaît.
- `localRotation` : la rotation **par rapport au parent**, celle qu'affiche l'Inspector. Sans `local`, `rotation` serait la rotation dans le monde : pour l'enfant d'un objet lui-même tourné, ce n'est pas la même chose.
- −30 : une heure, dans le sens horaire, comme pour Hour Indicator 1.

**Attention au mode Play.** Tout ce que tu changes dans la scène pendant le jeu est **perdu** quand tu en sors. Le piège classique : régler la scène dix minutes en mode Play et tout perdre. Ressors du mode Play (re-clic sur Play) avant de continuer.

La caméra par défaut est en (0, 1, −10) : l'horloge, centrée en 0, apparaît un peu basse dans l'image. Tu peux remonter la caméra ou descendre l'horloge, au choix.

Référence : `unity_u7_rotation/Clock.cs`.

> **Essaie** : mets l'horloge à 3 h par le code. Puis tourne aussi `minutesPivot` pour afficher 3 h 15.

## 8. Étape U8 — L'heure réelle

D'abord, vérifie qu'on sait lire l'heure. Ajoute `using System;` en tête du fichier, et une ligne de test au début d'`Awake` :

```csharp
using System;
using UnityEngine;

	void Awake () {
		Debug.Log(DateTime.Now);
		hoursPivot.localRotation = Quaternion.Euler(0, 0, -30);
	}
```

Lance Play : la date et l'heure de l'ordinateur s'affichent dans la **Console**, et aussi dans la barre d'état en bas de l'éditeur.

- `DateTime` vient de .NET, la bibliothèque sur laquelle repose C#. Il est rangé dans l'espace de noms `System` : d'où le second `using`.
- `DateTime.Now` : la date et l'heure de l'ordinateur, au moment de l'appel.
- `Debug.Log` écrit dans la Console : c'est notre `cout` du cours 04 de *Code et pixels*.

Ça marche ? Remplace maintenant tout le script par la version qui utilise l'heure (la ligne de test disparaît) :

```csharp
using System;
using UnityEngine;

public class Clock : MonoBehaviour {

	// const : des constantes, remplacées par leur valeur à la compilation.
	// Le suffixe f écrit un float (sans lui, -30 serait un int).
	const float hoursToDegrees = -30f, minutesToDegrees = -6f, secondsToDegrees = -6f;

	[SerializeField]
	Transform hoursPivot, minutesPivot, secondsPivot;

	void Awake () {
		// On lit l'heure une seule fois : les trois aiguilles sont cohérentes.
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

Lance Play : les trois aiguilles montrent l'heure qu'il est.

- 360° / 12 = **30°** par heure ; 360° / 60 = **6°** par minute, et autant par seconde. Négatifs, toujours pour tourner dans le sens horaire.
- `const` : une constante nommée, comme le `constexpr` de nos programmes. Le nom dit ce que le nombre veut dire : `hoursToDegrees * time.Hour` se lit tout seul, `-30f * time.Hour` beaucoup moins.
- `-30f` : le **f** fait un `float` ; sans lui, c'est un `int`.
- `time.Hour`, `time.Minute`, `time.Second` : les heures, minutes et secondes, en nombres entiers.
- `time` : on lit l'heure **une seule fois**, dans une variable locale qui n'existe que pendant l'appel d'`Awake`. Lire `DateTime.Now` trois fois, ce serait risquer qu'une seconde passe entre deux lectures, et que les aiguilles ne soient pas d'accord.

L'horloge est juste… au lancement. Puis elle s'arrête : `Awake` n'est appelée qu'une fois.

Référence : `unity_u8_heure/Clock.cs`.

> **Essaie** : lance Play, attends une minute en regardant la trotteuse, ressors, relance. Elle saute à la nouvelle heure, puis s'arrête de nouveau.

## 9. Étape U9 — Animer

Un seul mot change dans le script : `Awake` devient `Update`.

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

Le reste du fichier ne bouge pas (les commentaires d'`Awake` ont disparu dans la référence). Lance Play : l'horloge suit l'heure.

Unity appelle `Update` **à chaque frame**, puis dessine la scène : c'est la boucle `update()` / `draw()` d'openFrameworks. Sauf qu'ici, on n'écrit pas le `draw()` : les Mesh Renderer s'en chargent.

Remarque qu'on ne compte pas les frames et qu'on n'utilise pas de *delta time* : à chaque frame, on **relit l'heure**. Si les frames sont irrégulières, l'horloge reste juste.

Le composant a maintenant une **case à cocher** à côté de son nom, dans l'Inspector : décochée, `Update` n'est plus appelée.

![L'horloge à 10 h 09 min 35 s : l'aiguille des heures pile sur 10](../img/u9-crans.png)

Regarde l'image, prise à 10 h 09 min 35 s : l'aiguille des heures est **pile sur 10**, alors qu'il est presque 10 h 10. Les aiguilles avancent **par crans** : `time.Hour` vaut 10 jusqu'à 10 h 59, puis 11 d'un coup. C'est le problème de l'étape suivante.

Référence : `unity_u9_update/Clock.cs`.

> **Essaie** : en mode Play, décoche puis recoche le composant Clock dans l'Inspector. Puis observe l'aiguille des minutes au moment où la trotteuse passe sur 12.

## 10. Étape U10 — En continu

Remplace `Update` :

```csharp
	void Update () {
		TimeSpan time = DateTime.Now.TimeOfDay;
		// Les Total* sont des double ; Unity travaille en float : on convertit.
		hoursPivot.localRotation =
			Quaternion.Euler(0f, 0f, hoursToDegrees * (float)time.TotalHours);
		minutesPivot.localRotation =
			Quaternion.Euler(0f, 0f, minutesToDegrees * (float)time.TotalMinutes);
		secondsPivot.localRotation =
			Quaternion.Euler(0f, 0f, secondsToDegrees * (float)time.TotalSeconds);
	}
```

Lance Play : l'aiguille des heures avance doucement entre deux repères, celle des minutes aussi, et la trotteuse glisse au lieu de sauter.

![Par crans : l'aiguille des heures pile sur 10](../img/u9-crans.png)

![En continu, au même instant : l'aiguille des heures juste après 10](../img/u10-continu.png)

- `DateTime.Now.TimeOfDay` : le temps écoulé depuis minuit, sous forme d'un `TimeSpan` (une durée), **avec ses fractions**.
- `TotalHours` : cette durée comptée en heures, virgule comprise. À 10 h 09 min 35 s, l'instant des images, elle vaut environ 10.16 : l'aiguille des heures est un peu après le 10, comme sur une vraie horloge.
- `TotalMinutes` et `TotalSeconds` comptent **tout** le temps depuis minuit, en minutes ou en secondes : l'aiguille des minutes a déjà fait dix tours à 10 h. Aucune importance : un angle de 360° de plus ne se voit pas.
- Les `Total…` sont des `double` ; Unity calcule en `float`. `(float)` **convertit**, comme en C++. Sans cette conversion, le compilateur refuse : un `double` multiplié par un `float` donne un `double`, et `Quaternion.Euler` attend des `float`. Le `float` suffit pour presque tout dans un jeu.

C'est la version finale de l'horloge.

Référence : `unity_u10_continu/Clock.cs`.

> **Essaie** : remplace `TotalSeconds` par `TotalMinutes` dans la ligne de la trotteuse (en gardant `secondsToDegrees`). Que fait-elle maintenant ? Remets la bonne ligne.

## Exercices

1. **Lire avant de lancer** — il est 15 h 30 min 00 s. Où pointe l'aiguille des heures avec le code de l'étape U9 ? Avec celui de l'étape U10 ? Calcule les deux angles (`time.Hour` vaut 15 ; `TotalHours` vaut 15.5), puis dis sur quel repère, ou entre quels repères, tombe chaque aiguille. Et si on écrivait `hoursToDegrees = 30f`, sans le signe moins : que verrait-on ?

2. **Une autre horloge** — donne au cadran un matériau à toi, d'une autre couleur, et change la couleur de la trotteuse. Puis déplace l'objet Clock et tourne-le de 30° autour de Y : en mode Play, les aiguilles tournent-elles encore correctement ? Explique pourquoi, avec le mot `localRotation`.

3. **L'horloge pressée** — fais tourner l'horloge **dix fois plus vite** que le temps réel (une seule modification par ligne suffit). Puis, sur l'horloge normale, une **trotteuse qui saute** seconde par seconde, alors que les heures et les minutes restent continues : tu as déjà dans ce document les deux façons de lire l'heure.

4. **L'horloge de 24 heures** *(plus costaud)* — l'aiguille des heures ne fait plus qu'**un tour par jour** : midi en bas, minuit en haut. Change la constante qui convient, puis ajoute les repères qui manquent pour avoir **24** repères au lieu de 12. Calcule leurs positions et leurs rotations comme à l'étape U4 (quel est l'angle entre deux repères ?), en t'aidant des symétries. Les minutes et les secondes, elles, ne changent pas.

## Ce qu'il faut retenir

- Un objet Unity = une **Transform** + une pile de **composants**. La Transform, c'est la matrice model (étape 0B) ; Mesh Filter et Mesh Renderer, c'est notre `ofMesh` et son dessin ; un matériau, c'est un shader et ses réglages.
- La **hiérarchie** multiplie les matrices : un enfant est placé dans le repère de son parent, et suit tout ce que le parent fait (le `ofPushMatrix` du vaisseau).
- Un **pivot** vide au bon endroit choisit le centre de rotation : tourner le parent, décaler l'enfant (l'ordre des transformations, étape 0B).
- Unity est en repère **main gauche** : Z vers le fond, plus près de la caméra = Z plus petit ; une rotation positive autour de Z tourne dans le sens inverse des aiguilles d'une montre.
- Un script est un composant : une classe qui hérite de `MonoBehaviour`, du même nom que son fichier. `[SerializeField]` montre un champ privé dans l'Inspector, où l'on relie le code à la scène.
- `Awake` est appelée une fois (notre `setup()`), `Update` à chaque frame (notre `update()`). `Debug.Log` écrit dans la Console (notre `cout`).
- `localRotation = Quaternion.Euler(x, y, z)`, angles en degrés, par rapport au parent.
- Ce qu'on change en mode Play est perdu en sortant du mode Play.
