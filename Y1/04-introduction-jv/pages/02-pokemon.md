---
layout: section
breadcrumb: 2 — Pokémon
---

# Pokémon

Fabriquer ses propres types : d'abord des fiches, puis des objets

<!--
Deux parties : les struct (étapes 1 à 6), puis les classes (étapes 7 à 11).
On fait comme si personne n'avait jamais vu une struct, même si certains en
ont croisé. Programme console : rien à installer, tout dans main.cpp.
-->

---
layout: split
breadcrumb: 2 — Pokémon / Les struct
---

# Dracaufeu contre Pikachu

Un combat en texte, dans la console.

<div v-click class="mt-6 text-base">

De quoi le programme doit-il se **souvenir** pour un seul Pokémon ?

</div>

::right::

```
--- Tour 1 ---
Pikachu utilise Eclair !
Dracaufeu perd 20 PV, il lui en reste 80.
Dracaufeu utilise Lance-Flammes !
Pikachu perd 25 PV, il lui en reste 55.
```

<!--
Lancer le combat terminé (pokemon_5_fonctions) deux ou trois fois.
Puis la question, au tableau : un nom, un type, un niveau, des PV, cinq
statistiques, des attaques. Garder la liste : c'est la future struct.
-->

---
layout: split
breadcrumb: 2 — Pokémon / Les struct
---

# Trop de variables

<div class="mt-4 text-base">

<v-clicks>

- **Dix-huit** variables pour deux Pokémon
- Pour un troisième, il faut tout recopier
- Rien ne relie `pikachuName` à `pikachuHp`, à part leur nom

</v-clicks>

</div>

<div v-click class="mt-6 text-base">

Dans la vraie vie, on ferait une **fiche** par Pokémon.

</div>

::right::

```cpp
string dracaufeuName{ "Dracaufeu" };
int dracaufeuHp{ 100 };
int dracaufeuAttack{ 84 };
// ... six autres variables pour Dracaufeu

string pikachuName{ "Pikachu" };
int pikachuHp{ 35 };
// ... sept autres pour Pikachu
```

<!--
Même gêne que la fin de Pong : la balle d'un côté, sa vitesse de l'autre.
-->

---
layout: split
breadcrumb: 2 — Pokémon / Étape 1
---

# Étape 1 — Le modèle de la fiche

<div class="mt-4 text-base">

- `struct Pokemon` crée un nouveau **type**, inventé par toi
- Chaque ligne est un **champ** : une case de la fiche
- Le **point-virgule** final est obligatoire

</div>

<div v-click class="mt-6 text-base">

Ce code ne crée **aucun** Pokémon : c'est un formulaire vierge.

</div>

::right::

```cpp
#include <iostream>
#include <string>

using std::string;
using std::cout;
using std::endl;

struct Pokemon {
    string name;
    string type;
    int level;
    int hp;

    int attack;
    int attackSpe;
    int defense;
    int defenseSpe;
    int speed;
};
```

<!--
Avant main(). Majuscule au nom du type, pour le reconnaître.
Faire le lien avec SDL_FRect dans Pong : c'était une struct, écrite par
quelqu'un d'autre.
-->

---
layout: split
breadcrumb: 2 — Pokémon / Étape 1
---

# Remplir deux fiches

<div class="mt-4 text-base">

- `Pokemon dracaufeu{};` crée une variable, comme `int score{};`
- Les accolades vides mettent les nombres à 0 et les textes à vide
- Le **point** ouvre une case : `dracaufeu.hp`, « les PV de Dracaufeu »
- Chaque Pokémon a **sa** fiche

</div>

::right::

```cpp
Pokemon dracaufeu{};
dracaufeu.name = "Dracaufeu";
dracaufeu.type = "Feu";
dracaufeu.level = 50;
dracaufeu.hp = 100;
dracaufeu.attack = 84;
dracaufeu.attackSpe = 109;
dracaufeu.defense = 78;
dracaufeu.defenseSpe = 109;
dracaufeu.speed = 50;
```

```cpp
Pokemon pikachu{};
pikachu.name = "Pikachu";
pikachu.type = "Electrik";
pikachu.level = 25;
pikachu.hp = 35;
pikachu.attack = 55;
pikachu.attackSpe = 50;
pikachu.defense = 40;
pikachu.defenseSpe = 50;
pikachu.speed = 90;
```

<!--
Dans main(). C'est long à recopier : donner le fichier de l'étape 1 à ceux
qui tapent lentement. Les fiches raccourciront à l'étape 10.
-->

---
layout: default
breadcrumb: 2 — Pokémon / Étape 1
---

# Lire les fiches

```cpp
cout << dracaufeu.name << " (niveau " << dracaufeu.level << ") : "
     << dracaufeu.hp << " PV" << endl;
cout << pikachu.name << " (niveau " << pikachu.level << ") : "
     << pikachu.hp << " PV" << endl;
```

<div class="essai">

**Essaie** : ajoute un champ `string nickname;` au modèle. Donne un surnom à Pikachu, pas à Dracaufeu, et affiche les deux. Qu'affiche celui que tu n'as pas rempli ?

</div>

<p class="ndp-credit">📄 <a href="/ressources/pokemon_1_fiche/main.cpp" download>main.cpp de l'étape 1</a></p>

<!--
Essaie : rien, un texte vide. Le champ existe dans toutes les fiches dès
qu'on l'ajoute au modèle.
-->

---
layout: split
breadcrumb: 2 — Pokémon / Étape 2
---

# Étape 2 — Les attaques

<div class="mt-4 text-base">

- Une attaque a plusieurs informations : il lui faut **sa** fiche
- Un Pokémon connaît plusieurs attaques&nbsp;: il lui faut une **liste**
- `Move` s'écrit **au-dessus** de `Pokemon` : le compilateur lit de haut en bas

</div>

::right::

```cpp
struct Move {
    string name;
    string type;            // Feu, Electrik, Normal...
    int power;
    int accuracy;           // précision, de 0 à 100
    int pp;                 // utilisations restantes
    int ppMax;
    float criticalHitRate;  // taux de coup critique, de 0.0 à 1.0
};
```

```cpp
vector<Move> moves;     // la liste de ses attaques
```

<!--
Ajouter #include <vector> et using std::vector;
Le deuxième bloc est un champ de plus, à la fin de struct Pokemon.
vector<int>, vector<string>, vector<Move> : Move est un type comme un autre.
-->

---
layout: default
breadcrumb: 2 — Pokémon / Étape 2
---

# Une fiche remplie d'un coup

```cpp
Move lanceFlammes{ "Lance-Flammes", "Feu", 90, 100, 15, 15, 0.0f };
Move dracogriffe{ "Dracogriffe", "Dragon", 70, 100, 25, 25, 0.1f };
dracaufeu.moves.push_back(lanceFlammes);
dracaufeu.moves.push_back(dracogriffe);
```

```cpp
Move eclair{ "Eclair", "Electrik", 40, 90, 25, 25, 0.2f };
Move viveAttaque{ "Vive-Attaque", "Normal", 30, 100, 40, 40, 0.1f };
pikachu.moves.push_back(eclair);
pikachu.moves.push_back(viveAttaque);
```

<div class="mt-4 text-base">

Les accolades remplissent les cases **dans l'ordre des champs** : `name`, `type`, `power`…

</div>

<!--
Plus court, mais il faut connaître l'ordre. Faire retrouver à quoi correspond
chaque nombre de Lance-Flammes en relisant la struct.
-->

---
layout: default
breadcrumb: 2 — Pokémon / Étape 2
---

# Des boîtes dans des boîtes

```cpp
cout << "Attaques de " << dracaufeu.name << " :" << endl;
for (int i = 0; i < dracaufeu.moves.size(); i++) {
    cout << "- " << dracaufeu.moves[i].name
         << " (puissance " << dracaufeu.moves[i].power << ")" << endl;
}
```

<div class="mt-4 text-base">

`dracaufeu.moves[i].name` se lit de gauche à droite : la fiche de Dracaufeu, sa liste d'attaques, l'attaque numéro `i`, son nom.

</div>

<div class="essai">

**Essaie** : affiche aussi les attaques de Pikachu, avec leurs PP au format `Eclair (25/25 PP)`.

</div>

<p class="ndp-credit">📄 <a href="/ressources/pokemon_2_attaques/main.cpp" download>main.cpp de l'étape 2</a></p>

<!--
Ce bloc remplace les deux affichages de l'étape 1.
-->

---
layout: split
breadcrumb: 2 — Pokémon / Étape 3
---

# Étape 3 — Qui commence ?

Le plus rapide.

<div class="mt-4 text-base">

Le reste du combat ne doit pas se demander sans cesse « Dracaufeu ou Pikachu ? » : on crée **deux variables** de plus.

</div>

<div v-click class="mt-6 text-base">

Que fait exactement `premierAttaquant = pikachu;` ?

</div>

::right::

```cpp
// Le plus rapide attaque en premier
Pokemon premierAttaquant{};
Pokemon deuxiemeAttaquant{};

if (dracaufeu.speed > pikachu.speed) {
    premierAttaquant = dracaufeu;
    deuxiemeAttaquant = pikachu;
}
else {
    premierAttaquant = pikachu;
    deuxiemeAttaquant = dracaufeu;
}
```

<!--
Remplace l'affichage des attaques. Au-dessus, ajouter l'annonce :
cout << "Debut du combat entre " << dracaufeu.name << " et " << pikachu.name << " !" << endl;
Laisser la question ouverte, la réponse est dans deux diapos.
-->

---
layout: split
breadcrumb: 2 — Pokémon / Étape 3
---

# Choisir, calculer, blesser

<div class="mt-4 text-base">

- **Choisir** : `rand() % nbAttaques` donne toujours un numéro qui existe
- **Calculer** : la puissance, divisée par la défense. Une attaque Normal se heurte à `defense`, les autres à `defenseSpe`
- **Blesser** : on enlève les dégâts aux PV
- `(int)` jette ce qui suit la virgule : 20.18 devient 20

</div>

::right::

```cpp {1-6|8-17|19-22|all}
// Choisir une attaque au hasard
int nbAttaques = premierAttaquant.moves.size();
int indice = rand() % nbAttaques;
Move attaque = premierAttaquant.moves[indice];
cout << premierAttaquant.name << " utilise "
     << attaque.name << " !" << endl;

// Calculer les dégâts
float defenseCible{ 0 };
if (attaque.type == "Normal") {
    defenseCible = deuxiemeAttaquant.defense;
}
else {
    defenseCible = deuxiemeAttaquant.defenseSpe;
}
float puissance = premierAttaquant.attack * attaque.power;
int degats = (int)(puissance / defenseCible);

// Blesser la cible
deuxiemeAttaquant.hp = deuxiemeAttaquant.hp - degats;
cout << deuxiemeAttaquant.name << " perd " << degats
     << " PV, il lui en reste " << deuxiemeAttaquant.hp << "." << endl;
```

<!--
Avec #include <cstdlib>, #include <ctime>, et au tout début de main() :
srand(static_cast<unsigned int>(time(0)));
Version simplifiée : la formule des vrais jeux est plus compliquée.
-->

---
layout: default
breadcrumb: 2 — Pokémon / Étape 3
clicks: 3
---

# Et l'original ?

<div class="mt-2 mx-auto" style="max-width: 44rem">
<SchemaPhotocopie :steps="$clicks" mode="copie" />
</div>

<!--
AVANT les clics : ajouter l'affichage des originaux à la fin de main() et
faire prévoir les PV de dracaufeu.
1. La fiche originale. 2. Le = photocopie TOUTE la fiche, attaques comprises.
3. Le coup est écrit sur la photocopie.
Exemple avec Vive-Attaque, 21 dégâts.
-->

---
layout: default
breadcrumb: 2 — Pokémon / Étape 3
---

# La preuve

```cpp
cout << "Les originaux : " << dracaufeu.name << " " << dracaufeu.hp << " PV, "
     << pikachu.name << " " << pikachu.hp << " PV" << endl;
```

```
Dracaufeu perd 21 PV, il lui en reste 79.
Les originaux : Dracaufeu 100 PV, Pikachu 35 PV
```

<div v-click class="mt-4 text-base">

Ce n'est **pas un défaut** : on peut relancer un combat avec des Pokémon en pleine forme.

</div>

<div v-click class="essai">

**Essaie** : donne 10 de vitesse à Pikachu. Qui attaque ? As-tu eu besoin de modifier le code de l'attaque&nbsp;?

</div>

<p class="ndp-credit">📄 <a href="/ressources/pokemon_3_premier_coup/main.cpp" download>main.cpp de l'étape 3</a></p>

<!--
Essaie : Dracaufeu attaque, et le code de l'attaque n'a pas bougé. C'est tout
l'intérêt de premierAttaquant et deuxiemeAttaquant.
-->

---
layout: split
breadcrumb: 2 — Pokémon / Étape 4
---

# Étape 4 — Le combat complet

<div class="mt-4 text-base">

- **Tant que** les deux tiennent debout, on continue
- Le `if` avant la riposte : un Pokémon K.O. n'attaque plus
- Le bloc d'attaque est écrit **deux fois**… on y reviendra

</div>

::right::

```cpp {2|5|7-10|15-20|all}
int tour{ 1 };
while (premierAttaquant.hp > 0 && deuxiemeAttaquant.hp > 0) {
    cout << endl << "--- Tour " << tour << " ---" << endl;

    // [le bloc d'attaque de l'étape 3]

    // La riposte, si la cible tient encore debout
    if (deuxiemeAttaquant.hp > 0) {
        // [le même bloc, rôles échangés]
    }

    tour = tour + 1;
}

if (premierAttaquant.hp > 0) {
    cout << premierAttaquant.name << " gagne !" << endl;
}
else {
    cout << deuxiemeAttaquant.name << " gagne !" << endl;
}
```

<!--
Les deux commentaires entre crochets sont à remplacer par du code. Rôles
échangés : premierAttaquant devient deuxiemeAttaquant et inversement, partout.
Retirer l'affichage des originaux.
Faire lancer plusieurs fois avant la diapo suivante.
-->

---
layout: default
breadcrumb: 2 — Pokémon / Étape 4
---

# Dracaufeu gagne toujours

<div class="mt-2 text-base">

Au moins 117 dégâts par coup, contre 35 PV. Le code est juste, mais **le jeu est raté**.

</div>

<div v-click class="mt-4 text-base">

Régler les nombres pour que le combat soit intéressant, c'est l'**équilibrage** :

```cpp
Move lanceFlammes{ "Lance-Flammes", "Feu", 15, 100, 15, 15, 0.0f };
Move dracogriffe{ "Dracogriffe", "Dragon", 10, 100, 25, 25, 0.1f };
```

```cpp
pikachu.hp = 80;
```

</div>

<div v-click class="essai">

**Essaie** : lance dix combats et compte les victoires. Qui est avantagé ? Change **une seule** valeur pour rapprocher les chances, puis recompte.

</div>

<p class="ndp-credit">📄 <a href="/ressources/pokemon_4_combat/main.cpp" download>main.cpp de l'étape 4</a></p>

<!--
Mettre en commun les résultats de toute la classe : dix combats ne suffisent
pas pour conclure, deux cents oui. Dracaufeu gagne environ deux fois sur
trois. Une piste : pikachu.hp à 85 inverse l'avantage.
-->

---
layout: split
breadcrumb: 2 — Pokémon / Étape 5
---

# Étape 5 — Ranger dans des fonctions

Une `struct` est un type comme un autre : une fonction peut la **recevoir**, et la **renvoyer**.

<div class="mt-4">

```cpp
Move chooseMove(Pokemon attaquant);
int computeDamage(Pokemon attaquant,
                  Move attaque, Pokemon cible);
Pokemon attack(Pokemon attaquant,
               Pokemon cible);
```

</div>

::right::

```cpp {1-6|8-20|all}
// Choisit une attaque au hasard dans la liste de l'attaquant
Move chooseMove(Pokemon attaquant) {
    int nbAttaques = attaquant.moves.size();
    int indice = rand() % nbAttaques;
    return attaquant.moves[indice];
}

// Calcule les dégâts, sans blesser personne
int computeDamage(Pokemon attaquant,
                  Move attaque, Pokemon cible) {
    float defenseCible{ 0 };
    if (attaque.type == "Normal") {
        defenseCible = cible.defense;
    }
    else {
        defenseCible = cible.defenseSpe;
    }
    float puissance = attaquant.attack * attaque.power;
    return (int)(puissance / defenseCible);
}
```

<!--
Prototypes entre struct Pokemon et main(), définitions après main().
C'est le code de l'étape 3, découpé : choisir, calculer. Reste blesser.
-->

---
layout: split
breadcrumb: 2 — Pokémon / Étape 5
---

# Jouer une attaque

<div class="mt-4 text-base">

`attack` reçoit la cible, la blesse, et **la renvoie**.

- `chooseMove` choisit
- `computeDamage` calcule
- `attack` blesse et raconte

</div>

::right::

```cpp
// Joue une attaque et renvoie la fiche de la cible, blessée
Pokemon attack(Pokemon attaquant, Pokemon cible) {
    Move attaque = chooseMove(attaquant);
    int degats = computeDamage(attaquant, attaque, cible);
    cible.hp = cible.hp - degats;

    cout << attaquant.name << " utilise "
         << attaque.name << " !" << endl;
    cout << cible.name << " perd " << degats
         << " PV, il lui en reste " << cible.hp << "." << endl;
    return cible;
}
```

<!--
Après main(), avec les deux autres. Trois fonctions, trois rôles : on peut
changer la formule des dégâts sans toucher au reste.
-->

---
layout: split
breadcrumb: 2 — Pokémon / Étape 5
---

# La boucle, en plus court

<div class="mt-4 text-base">

Une ligne par attaque, au lieu d'une vingtaine.

</div>

<div v-click class="mt-6 text-base">

Pourquoi `... = attack(...)`, et pas simplement `attack(...)` ?

</div>

::right::

```cpp {5,8|all}
int tour{ 1 };
while (premierAttaquant.hp > 0 && deuxiemeAttaquant.hp > 0) {
    cout << endl << "--- Tour " << tour << " ---" << endl;

    deuxiemeAttaquant = attack(premierAttaquant, deuxiemeAttaquant);

    if (deuxiemeAttaquant.hp > 0) {
        premierAttaquant = attack(deuxiemeAttaquant, premierAttaquant);
    }

    tour = tour + 1;
}
```

<!--
Comparer avec la boucle de l'étape 4. L'annonce du vainqueur ne change pas.
Laisser chercher la question : la réponse est sur la diapo suivante.
-->

---
layout: default
breadcrumb: 2 — Pokémon / Étape 5
---

# Pourquoi `cible = attack(attaquant, cible)` ?

Une fonction reçoit elle aussi une **photocopie**.

<div class="mt-4 text-base">

<v-clicks>

1. `attack` reçoit une photocopie de la cible
2. Elle baisse les PV **sur cette photocopie**
3. `return cible;` rend la photocopie modifiée
4. Le `=` remplace l'ancienne fiche par la nouvelle

</v-clicks>

</div>

<div v-click class="mt-5 text-base">

**La fonction renvoie, celui qui l'appelle range le résultat.**

</div>

<div v-click class="essai">

**Essaie** : écris `void displayState(Pokemon pokemon)`, qui affiche `Pikachu : 55 PV`, et appelle-la pour les deux à la fin de chaque tour. Pourquoi n'a-t-elle rien à renvoyer ?

</div>

<p class="ndp-credit">📄 <a href="/ressources/pokemon_5_fonctions/main.cpp" download>main.cpp de l'étape 5</a></p>

<!--
Le piège à montrer en direct : retirer les deux « ... = ». Le programme
compile, les dégâts s'affichent, et le combat ne finit jamais (Ctrl + C).
Lien avec la pile, vue dans Pong : la copie cible est dans la pile, elle
disparaît à l'accolade de la fonction. Sans return, elle est perdue.
Essaie : elle ne modifie rien, une copie lui suffit. Remettre aussi
l'affichage des originaux, pour l'étape 6.
-->

---
layout: default
breadcrumb: 2 — Pokémon / Étape 6
clicks: 3
---

# Étape 6 — Blesser l'original

Dans une aventure, un Pokémon **garde ses blessures**. Au lieu d'une photocopie, donnons son adresse.

<div class="mt-2 mx-auto" style="max-width: 44rem">
<SchemaPhotocopie :steps="$clicks" mode="carte" />
</div>

<!--
Même dessin qu'à l'étape 3, avec une carte de visite à la place de la
photocopie. Il n'y a plus qu'une seule fiche Dracaufeu.
-->

---
layout: default
breadcrumb: 2 — Pokémon / Étape 6
---

# Lire une carte de visite

<div class="mt-4 text-base">

| On écrit | Cela veut dire |
|---|---|
| `Pokemon* carte` | `carte` est une carte de visite qui mène à un `Pokemon` |
| `nullptr` | une carte vierge, sans adresse |
| `&pikachu` | l'adresse mémoire de `pikachu`, à écrire sur une carte |
| `carte->hp` | va à l'adresse de la carte, et ouvre la case `hp` |
| `*carte` | va à l'adresse de la carte : la fiche entière |

</div>

<div v-click class="mt-6 text-base">

L'étoile a deux rôles : après un **type**, elle annonce une carte ; devant une **variable**, elle demande d'y aller.

</div>

<!--
Rappel de Pong : SDL_Window* et &event. Nouveau : -> et * devant une variable.
Si on demande : ici, dracaufeu et pikachu sont dans la pile de main(), pas
dans le tas. Une carte peut mener à n'importe quel objet ; le tas, lui, n'est
accessible que par une carte. Et il n'y a rien à libérer soi-même.
-->

---
layout: split
breadcrumb: 2 — Pokémon / Étape 6
---

# Deux cartes, deux Pokémon

<div class="mt-4 text-base">

- Plus aucune fiche n'est photocopiée ici
- Il n'existe que **deux** Pokémon, et deux cartes qui y mènent

</div>

<div v-click class="mt-5 text-base">

**Piège** : suivre une carte vierge. Il n'y a nulle part où aller, et le programme plante.

</div>

::right::

```cpp
// Deux cartes de visite, encore vierges
Pokemon* premierAttaquant{ nullptr };
Pokemon* deuxiemeAttaquant{ nullptr };

if (dracaufeu.speed > pikachu.speed) {
    premierAttaquant = &dracaufeu;
    deuxiemeAttaquant = &pikachu;
}
else {
    premierAttaquant = &pikachu;
    deuxiemeAttaquant = &dracaufeu;
}
```

<!--
Piège, en direct : mettre le if / else en commentaire. Les cartes restent à
nullptr, et le programme plante au premier ->.
-->

---
layout: split
breadcrumb: 2 — Pokémon / Étape 6
---

# Suivre les cartes

<div class="mt-4 text-base">

- Le point devient une **flèche**
- `*carte = ...` : va à l'adresse, et range la nouvelle fiche **là-bas**
- Les trois fonctions ne changent pas

</div>

::right::

```cpp {2|5|all}
int tour{ 1 };
while (premierAttaquant->hp > 0 && deuxiemeAttaquant->hp > 0) {
    cout << endl << "--- Tour " << tour << " ---" << endl;

    *deuxiemeAttaquant = attack(*premierAttaquant, *deuxiemeAttaquant);

    if (deuxiemeAttaquant->hp > 0) {
        *premierAttaquant = attack(*deuxiemeAttaquant, *premierAttaquant);
    }

    tour = tour + 1;
}

if (premierAttaquant->hp > 0) {
    cout << premierAttaquant->name << " gagne !" << endl;
}
else {
    cout << deuxiemeAttaquant->name << " gagne !" << endl;
}
```

<!--
Les fonctions travaillent toujours sur des copies. Seul le rangement change.
-->

---
layout: default
breadcrumb: 2 — Pokémon / Étape 6
---

# Photocopie ou carte de visite ?

```
Pikachu gagne !
Les originaux : Dracaufeu -4 PV, Pikachu 7 PV
```

<div class="mt-4 text-base">

**Faut-il modifier l'original ?**

<v-clicks>

- **Non** : une copie. C'est plus simple, et l'original ne risque rien
- **Oui** : d'abord `return`, comme à l'étape 5. Si cela ne suffit pas, une carte

</v-clicks>

</div>

<div v-click class="essai">

**Essaie** : après le combat, affiche `premierAttaquant->name` et `pikachu.name`. Change `pikachu.name`, et réaffiche les deux. Combien y a-t-il de fiches Pikachu en mémoire ?

</div>

<p class="ndp-credit">📄 <a href="/ressources/pokemon_6_carte_de_visite/main.cpp" download>main.cpp de l'étape 6</a></p>

<!--
Essaie : une seule. Les deux affichages changent ensemble.
C'était une parenthèse : la suite du cours revient aux copies.
Faire remarquer le -4 PV : il annonce les classes.
-->

---
layout: split
breadcrumb: 2 — Pokémon / À vous
---

# À vous (1/3) — Lire avant de lancer

<div class="mt-6 text-base">

**1 ·** Qu'affiche le premier code, et pourquoi ?

**2 ·** Même question pour le second. Qu'est-ce qui a changé ?

</div>

::right::

```cpp
Pokemon a{};
a.name = "Salameche";
a.hp = 39;

Pokemon b = a;
b.hp = 0;

cout << a.hp << " " << b.hp << endl;
```

```cpp
Pokemon a{};
a.name = "Salameche";
a.hp = 39;

Pokemon* b = &a;
b->hp = 0;

cout << a.hp << " " << b->hp << endl;
```

<!--
1. 39 0 : b est une photocopie, a n'a pas bougé.
2. 0 0 : b est la carte de a, il n'y a qu'une seule fiche.
-->

---
layout: default
breadcrumb: 2 — Pokémon / À vous
---

# À vous (2/3)

<div class="mt-6 text-base">

**3 · Un nouveau combattant** — écris une fonction `Pokemon createBulbizarre()` qui crée une fiche, la remplit, lui ajoute deux attaques et la renvoie. Fais-le combattre à la place de Pikachu. Quelles lignes du combat as-tu dû changer ?

</div>

<div class="mt-6 text-base">

**4 · Le coup critique** — le champ `criticalHitRate` ne sert pas encore. Dans `computeDamage`, tire un nombre entre 0 et 99. S'il est plus petit que `attaque.criticalHitRate * 100`, double les dégâts et affiche `Coup critique !`.

</div>

<!--
3. Dans le combat lui-même, aucune : seulement la création, l'annonce et le
   choix du premier attaquant.
4. int degats = (int)(puissance / defenseCible);
   if (rand() % 100 < attaque.criticalHitRate * 100) { degats = degats * 2; ... }
   return degats;
-->

---
layout: default
breadcrumb: 2 — Pokémon / À vous
---

# À vous (3/3)

<div class="mt-6 text-base">

**5 · Raté !** — même idée avec `accuracy` : une attaque de précision 90 échoue une fois sur dix. Dans quelle fonction placer le test ? Que doit renvoyer `attack` quand le coup échoue ?

</div>

<div class="mt-6 text-base">

**6 · 🔥 Les PP** — chaque utilisation d'une attaque lui coûte 1 PP. Attention : `chooseMove` renvoie une **photocopie** de l'attaque, baisser ses PP ne changerait pas la liste. Indice : fais choisir un **numéro** d'attaque, et modifie `moves[numero].pp` dans la fiche de l'attaquant.

</div>

<div class="mt-6 text-sm op-75">
<b>🔥</b> = exercice avancé
</div>

<p class="ndp-credit">📄 <a href="/ressources/cours/pdf/02-pokemon-struct.pdf" download>cours complet (PDF)</a> · <a href="/ressources/cours/02-pokemon-struct.md" download>md</a></p>

<!--
5. Dans attack, après chooseMove : if (rand() % 100 >= attaque.accuracy), on
   affiche « rate » et on renvoie cible, inchangée.
6. attack ne peut renvoyer qu'une fiche, la cible. Le plus simple : choisir le
   numéro dans la boucle de combat, y baisser
   premierAttaquant.moves[numero].pp, et passer l'attaque choisie à attack
   avec un paramètre Move de plus. Reste à ne pas choisir une attaque à 0 PP.
-->

---
layout: section
breadcrumb: 2 — Pokémon / Les classes
---

# De la `struct` à la classe

Une fiche qui se défend

<!--
Point de départ : le programme de l'étape 5 (les copies), sans l'affichage
des originaux.
Le problème : pikachu.hp = -5000; compile. N'importe quelle ligne du programme
peut écrire n'importe quoi dans la fiche.
-->

---
layout: split
breadcrumb: 2 — Pokémon / Étape 7
---

# Étape 7 — De `struct` à `class`

<div class="mt-4 text-base">

On change **un mot**, et plus rien ne compile : `name` est **privé**.

</div>

<div class="mt-4 text-base">

| Mot | Au départ, tout est… |
|---|---|
| `struct` | **public** : ouvert à tous |
| `class` | **privé** : fermé au reste du programme |

</div>

<div v-click class="mt-4 text-base">

`public:` rouvre les cases. On n'a rien gagné… sauf le droit de **choisir**.

</div>

::right::

```cpp {1-2|all}
class Pokemon {
public:
    string name;
    string type;
    int level;
    int hp;

    int attack;
    int attackSpe;
    int defense;
    int defenseSpe;
    int speed;

    vector<Move> moves;     // la liste de ses attaques
};
```

<!--
Le faire en direct : remplacer struct par class dans Move ET Pokemon, compiler,
lire les erreurs (C2248 dans Visual Studio), puis ajouter public: aux deux.
-->

---
layout: default
breadcrumb: 2 — Pokémon / Étape 7
---

# Classe et objet

<div class="mt-8 text-xl">

<v-clicks>

- La **classe**, c'est le modèle : `Pokemon`
- Un **objet**, c'est un exemplaire : `pikachu`, `dracaufeu`

</v-clicks>

</div>

<div v-click class="essai">

**Essaie** : déplace `public:` juste sous `string name;` dans `Pokemon`, et compile. Quelles lignes du programme sont refusées ?

</div>

<p class="ndp-credit">📄 <a href="/ressources/pokemon_7_classe/main.cpp" download>main.cpp de l'étape 7</a></p>

<!--
Essaie : toutes celles qui touchent à name, dans main() comme dans attack().
Remettre public: à sa place ensuite.
-->

---
layout: split
breadcrumb: 2 — Pokémon / Étape 8
---

# Étape 8 — Une fonction dans la classe

Tu en utilises déjà : `moves.size()`, `moves.push_back(...)`.

<div class="mt-4 text-base">

- `Pokemon::` : la fonction **de la classe** `Pokemon`
- Pas de paramètre : le Pokémon est celui écrit **avant le point**
- À l'intérieur, `name` tout court : le nom de ce Pokémon-là

</div>

::right::

```cpp
void displayState();
```

```cpp
// Affiche le nom et les PV du Pokémon
void Pokemon::displayState() {
    cout << name << " : " << hp << " PV" << endl;
}
```

```cpp
premierAttaquant.displayState();
deuxiemeAttaquant.displayState();
```

<!--
Dans l'ordre : le prototype dans la classe, sous moves ; la définition après
main() ; les appels à la fin de chaque tour, avant tour = tour + 1;
Vocabulaire : fonction membre, ou méthode.
-->

---
layout: default
breadcrumb: 2 — Pokémon / Étape 8
---

# Sur l'objet lui-même

<div class="mt-6 text-base">

| | Reçoit | Peut modifier l'original ? |
|---|---|---|
| fonction ordinaire : `attack(a, b)` | des **photocopies** | non, il faut `return` et `=` |
| fonction membre : `a.displayState()` | **l'objet lui-même** | oui |

</div>

<div v-click class="essai">

**Essaie** : écris une fonction membre `void displayMoves();` qui affiche la liste des attaques du Pokémon. Appelle-la pour les deux avant le combat.

</div>

<p class="ndp-credit">📄 <a href="/ressources/pokemon_8_fonction_membre/main.cpp" download>main.cpp de l'étape 8</a></p>

<!--
C'est la différence qui compte. displayState ne modifie rien, mais setHp, à
l'étape suivante, s'en servira.
-->

---
layout: split
breadcrumb: 2 — Pokémon / Étape 9
---

# Étape 9 — Protéger les PV

La règle du jeu : **entre 0 et un maximum**.

<div class="mt-4 text-base">

- `private:` ferme la case `hp`
- Le reste du programme passe par deux **guichets** :
  - `getHp()` **lit** les PV
  - `setHp(value)` les **change**, en appliquant la règle

</div>

<div class="mt-4">

```cpp
    int getHp() { return hp; }
    void setHp(int value);

private:
    int hp;
};
```

</div>

::right::

```cpp
// Change les PV, en restant entre 0 et le maximum
void Pokemon::setHp(int value) {
    int maxHp = level * 2;

    if (value < 0) {
        hp = 0;
    }
    else if (value > maxHp) {
        hp = maxHp;
    }
    else {
        hp = value;
    }
}
```

<!--
Retirer int hp; de sa place dans la partie publique.
get : obtenir ; set : régler. getHp est si courte qu'on l'écrit directement
dans la classe. Le maximum (deux fois le niveau) est une règle qu'on choisit.
-->

---
layout: split
breadcrumb: 2 — Pokémon / Étape 9
---

# Le compilateur fait la liste

<div class="mt-4 text-base">

- Il signale **tous** les endroits qui touchaient à `hp`
- `cible.setHp(cible.getHp() - degats)` se lit de l'intérieur vers l'extérieur
- Pikachu passe niveau 50 : au niveau 25, son maximum serait de 50 PV

</div>

<div v-click class="mt-4 text-base">

**Piège** : `level` **avant** `setHp`. Sinon le maximum vaut 0, et le Pokémon commence K.O.

</div>

::right::

```cpp
dracaufeu.setHp(100);
```

```cpp
pikachu.level = 50;
pikachu.setHp(80);
```

```cpp
while (premierAttaquant.getHp() > 0 && deuxiemeAttaquant.getHp() > 0) {
```

```cpp
cible.setHp(cible.getHp() - degats);

cout << attaquant.name << " utilise "
     << attaque.name << " !" << endl;
cout << cible.name << " perd " << degats
     << " PV, il lui en reste " << cible.getHp() << "." << endl;
return cible;
```

<!--
Laisser les étudiants suivre les erreurs une par une : c'est un bon réflexe à
prendre. Dans la boucle et l'annonce du vainqueur, .hp devient .getHp().
Le dernier bloc est la fin de attack.
-->

---
layout: default
breadcrumb: 2 — Pokémon / Étape 9
---

# L'encapsulation

<div class="mt-8 text-xl">

La règle est écrite **à un seul endroit**, et personne ne peut la contourner.

</div>

<div v-click class="essai">

**Essaie** : écris `pikachu.hp = -5000;` dans `main()`, et lis l'erreur. Remplace par `pikachu.setHp(-5000);`, puis par `pikachu.setHp(5000);`. Combien de PV a Pikachu dans chaque cas ?

</div>

<p class="ndp-credit">📄 <a href="/ressources/pokemon_9_proteger/main.cpp" download>main.cpp de l'étape 9</a></p>

<!--
Un Pokémon K.O. affiche maintenant 0, jamais -4.
Essaie : 0, puis 100 (deux fois le niveau 50).
-->

---
layout: split
breadcrumb: 2 — Pokémon / Étape 10
---

# Étape 10 — Des stats qui se calculent

<div class="mt-2">

```cpp
class Pokemon {
public:
    string name;
    string type;
    int level;
    vector<Move> moves;     // la liste de ses attaques

    void displayState();
    void computeStats();
```

</div>

<div class="mt-4 text-base">

- Les cinq statistiques rejoignent `hp` dans la partie privée
- Un `get` chacune, **pas de `set`** : on peut les lire, jamais les changer

</div>

::right::

```cpp
    int getHp() { return hp; }
    int getAttack() { return attack; }
    int getAttackSpe() { return attackSpe; }
    int getDefense() { return defense; }
    int getDefenseSpe() { return defenseSpe; }
    int getSpeed() { return speed; }

    void setHp(int value);

private:
    int hp;
    int attack;
    int attackSpe;
    int defense;
    int defenseSpe;
    int speed;
};
```

<!--
Une seule classe, coupée en deux pour tenir sur la diapo.
La règle : les statistiques dépendent du niveau. On demande donc à l'objet de
les calculer.
-->

---
layout: split
breadcrumb: 2 — Pokémon / Étape 10
---

# `computeStats()`

<div class="mt-4">

```cpp
// Calcule les statistiques à partir du niveau
void Pokemon::computeStats() {
    hp = level;
    attack = level;
    attackSpe = level;
    defense = level;
    defenseSpe = level;
    speed = level;
}
```

</div>

<div class="mt-4 text-base">

Remplir une fiche devient bien plus court. Puis on laisse le compilateur nous guider.

</div>

::right::

```cpp
Pokemon pikachu{};
pikachu.name = "Pikachu";
pikachu.type = "Electrik";
pikachu.level = 50;
pikachu.computeStats();
```

```cpp
float defenseCible{ 0 };
if (attaque.type == "Normal") {
    defenseCible = cible.getDefense();
}
else {
    defenseCible = cible.getDefenseSpe();
}
float puissance = attaquant.getAttack() * attaque.power;
return (int)(puissance / defenseCible);
```

<!--
Même remplissage pour Dracaufeu, niveau 50. Et getSpeed() dans le choix du
premier attaquant. Le dernier bloc est le corps de computeDamage.
-->

---
layout: default
breadcrumb: 2 — Pokémon / Étape 10
---

# Pikachu gagne toujours

<div class="mt-6 text-base">

<v-clicks>

- Les deux sont au niveau 50, et la formule est la même pour tous
- Ils ont donc **exactement les mêmes statistiques**
- Dracaufeu n'est plus qu'un Pikachu avec un autre nom et d'autres attaques

</v-clicks>

</div>

<div v-click class="essai">

**Essaie** : mets Dracaufeu au niveau 60, puis 80. Qui commence ? Qui gagne ?

</div>

<p class="ndp-credit">📄 <a href="/ressources/pokemon_10_stats/main.cpp" download>main.cpp de l'étape 10</a></p>

<!--
Pikachu gagne au tour 2, à chaque fois. Demander pourquoi avant les clics.
Essaie : Dracaufeu commence dès que son niveau dépasse 50. Le vainqueur dépend
du niveau et du hasard.
Solution proposée par la classe, en général : recopier la classe deux fois.
On aurait alors trois fois le même code.
-->

---
layout: default
breadcrumb: 2 — Pokémon / Étape 11
clicks: 3
---

# Étape 11 — L'héritage

<div class="mt-1 mx-auto" style="max-width: 44rem">
<SchemaHeritage :steps="$clicks" />
</div>

<!--
1. La mère : tout ce qui est commun.
2. « Un Pikachu est un Pokémon » : la fille reçoit tout, sans rien recopier.
3. Chacune n'écrit que ce qui change : sa formule.
Le test à retenir : la phrase « un X est un Y » doit être vraie.
-->

---
layout: split
breadcrumb: 2 — Pokémon / Étape 11
---

# « est un », en C++

<div class="mt-4 text-base">

- `: public Pokemon` : « hérite de `Pokemon` »
- Dans la mère, `virtual` : mes filles ont **le droit** de remplacer cette fonction
- Dans la fille, `override` : **je remplace** celle de ma mère

</div>

::right::

```cpp
virtual void computeStats();
```

```cpp
class Dracaufeu : public Pokemon {
public:
    void computeStats() override;
};

class Pikachu : public Pokemon {
public:
    void computeStats() override;
};
```

<!--
La première ligne remplace celle de la classe Pokemon. Les deux classes
filles s'écrivent dessous.
override n'est pas obligatoire, mais il fait vérifier le nom par le
compilateur : c'est l'Essaie de la fin.
-->

---
layout: split
breadcrumb: 2 — Pokémon / Étape 11
---

# À chacun sa formule

<div class="mt-2 text-base">

On compile : `hp` est privé, **même pour les filles** ! Dans `Pokemon`, `private:` devient `protected:`.

</div>

<div v-click class="mt-4 text-base">

| Mot | Qui peut ouvrir la case ? |
|---|---|
| `public` | tout le programme |
| `protected` | la classe et ses filles |
| `private` | la classe seulement |

</div>

::right::

```cpp
// Dracaufeu : solide, mais lent
void Dracaufeu::computeStats() {
    hp = level * 2;
    attack = level * 1.64;
    attackSpe = level * 2.04;
    defense = level * 1.44;
    defenseSpe = level * 2.04;
    speed = level;
}
```

```cpp
// Pikachu : fragile, mais rapide
void Pikachu::computeStats() {
    hp = level * 1.1;
    attack = level * 1.42;
    attackSpe = level * 2.64;
    defense = level * 1.24;
    defenseSpe = level * 2.2;
    speed = level * 3;
}
```

<!--
Après main(). Les cases sont des int : la partie après la virgule est jetée.
Provoquer l'erreur avant d'écrire protected. « Ouvert à la famille. »
-->

---
layout: split
breadcrumb: 2 — Pokémon / Étape 11
---

# Le combat n'a pas bougé

<div class="mt-4 text-base">

<v-clicks>

- La boucle, `attack`, `computeDamage` et `chooseMove` : **pas une ligne changée**
- Elles demandent un `Pokemon`, et un Pikachu **est un** Pokémon
- Dernier réglage des attaques : chacun gagne environ **une fois sur deux**

</v-clicks>

</div>

::right::

```cpp
Dracaufeu dracaufeu{};
```

```cpp
Pikachu pikachu{};
```

```cpp
Move lanceFlammes{ "Lance-Flammes", "Feu", 30, 100, 15, 15, 0.0f };
Move dracogriffe{ "Dracogriffe", "Dragon", 20, 100, 25, 25, 0.1f };
```

<!--
Seules les créations changent de type dans main(). Les statistiques ont
changé, donc l'équilibre aussi : 197 victoires contre 203 sur 400 combats
simulés.
-->

---
layout: default
breadcrumb: 2 — Pokémon / Étape 11
---

# La photocopie oublie l'espèce

<div class="mt-4 text-base">

`premierAttaquant = pikachu;` garde tous les **nombres**, mais `premierAttaquant` n'est qu'un `Pokemon`.

</div>

<div v-click class="mt-4 text-base">

La règle : `computeStats()` **avant** de copier.

</div>

<div v-click class="essai">

**Essaie** : trompe-toi exprès. Pour `Pikachu`, écris `computeStat`, sans le `s`, dans la classe **et** dans la définition. Lis l'erreur. Retire ensuite `override` : le programme compile, mais avec combien de PV Pikachu commence-t-il ? À quoi sert donc `override` ?

</div>

<p class="ndp-credit">📄 <a href="/ressources/pokemon_11_heritage/main.cpp" download>main.cpp de l'étape 11</a></p>

<!--
Le combat est juste, car les statistiques sont déjà calculées. Mais
premierAttaquant.computeStats() utiliserait la formule générale de Pokemon.
Essaie : 50 PV au lieu de 55. Sans override, computeStat est une nouvelle
fonction que personne n'appelle, et c'est la formule de la mère qui sert.
Avec override, le compilateur nous prévient.
-->

---
layout: split
breadcrumb: 2 — Pokémon / À vous
---

# À vous (1/3)

<div class="mt-4 text-base">

**1 · Lire avant de lancer** — qu'affiche le premier code, avec le programme de l'étape 11 ?

**2 · Trouver les erreurs** — deux lignes du second code, écrites dans `main()`, sont refusées. Lesquelles, et pourquoi ?

</div>

::right::

```cpp
Pikachu p{};
p.name = "Pikachu";
p.level = 10;
p.computeStats();
p.setHp(p.getHp() - 50);
p.displayState();
```

```cpp
Pikachu p{};
p.level = 10;
p.computeStats();
p.speed = 200;
cout << p.getSpeed() << endl;
p.setSpeed(200);
```

<!--
1. Pikachu : 0 PV. hp vaut 11, puis setHp(-39) ramène à 0.
2. p.speed = 200; speed est protected, main() n'est pas de la famille.
   p.setSpeed(200); cette fonction n'existe pas : on l'a voulu.
-->

---
layout: default
breadcrumb: 2 — Pokémon / À vous
---

# À vous (2/3)

<div class="mt-6 text-base">

**3 · Une nouvelle espèce** — ajoute une classe `Bulbizarre`, avec sa formule et deux attaques. Fais-la combattre contre Pikachu, puis règle ses nombres pour que le combat soit équilibré.

</div>

<div class="mt-6 text-base">

**4 · Encaisser et se soigner** — écris deux fonctions membres de `Pokemon` : `void takeDamage(int degats);` et `void heal(int soin);`. Les deux passent par `setHp`. Utilise la première dans `attack`. Pourquoi n'as-tu pas besoin de revérifier les limites ?

</div>

<!--
3. Aucune ligne de Pokemon à changer : c'est l'intérêt de l'héritage.
4. void Pokemon::takeDamage(int degats) { setHp(hp - degats); }
   void Pokemon::heal(int soin) { setHp(hp + soin); }
   setHp applique déjà la règle : elle est écrite à un seul endroit.
-->

---
layout: default
breadcrumb: 2 — Pokémon / À vous
---

# À vous (3/3)

<div class="mt-4 text-base">

**5 · Protéger les PP** — dans `Move`, rends `pp` et `ppMax` privés. Le compilateur refuse alors `Move eclair{ "Eclair", ... };` : pourquoi, à ton avis ? Remplis les attaques case par case, et écris une fonction `void setPpMax(int value);` qui règle les deux PP d'un coup.

</div>

<div class="mt-5 text-base">

**6 · 🔥 Le vrai maximum** — `setHp` limite les PV à `level * 2`. Un Pikachu de niveau 50 commence à 55 PV, mais il pourrait se soigner jusqu'à 100. Ajoute une case protégée `maxHp`, remplie par `computeStats` dans chaque classe, et utilise-la dans `setHp`.

</div>

<div class="mt-5 text-sm op-75">
<b>🔥</b> = exercice avancé
</div>

<p class="ndp-credit">📄 <a href="/ressources/cours/pdf/03-pokemon-classes.pdf" download>cours complet (PDF)</a> · <a href="/ressources/cours/03-pokemon-classes.md" download>md</a></p>

<!--
5. Les accolades rempliraient des cases privées depuis l'extérieur.
   void Move::setPpMax(int value) { ppMax = value; pp = value; }
6. Dans chaque computeStats : maxHp = ...; hp = maxHp; et dans setHp, retirer
   la ligne int maxHp = level * 2; sinon la variable locale cache la case.
-->

---
layout: statement
breadcrumb: 2 — Pokémon
---

# Un objet range ses données, et protège ses règles.

<!--
La phrase à retenir du bloc. Transition : dans Pong, on avait un écran mais
pas d'objets ; ici, des objets mais pas d'écran. Le Lunar Lander réunit les
deux.
-->
