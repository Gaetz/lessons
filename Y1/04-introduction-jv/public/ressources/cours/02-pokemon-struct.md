# Cours 02 — Pokémon, première partie : un combat avec des `struct`

> **Avant** : les variables, `if`, `while`, `for`, `rand()`, les `string`, les `vector` et les fonctions.
>
> **Comment travailler** : un projet *Application console* dans Visual Studio, tout dans `main.cpp`. Le programme tourne à la fin de chaque étape. Les dossiers `pokemon_1_fiche` à `pokemon_6_carte_de_visite` contiennent le `main.cpp` complet de chaque étape, pour comparer.

On va programmer un combat entre Dracaufeu et Pikachu, en texte, dans la console. À la fin, il ressemblera à ceci :

```
--- Tour 1 ---
Pikachu utilise Eclair !
Dracaufeu perd 20 PV, il lui en reste 80.
Dracaufeu utilise Lance-Flammes !
Pikachu perd 25 PV, il lui en reste 55.
```

## 1. Le problème : trop de variables

Un Pokémon a un nom, un type, un niveau, des points de vie (PV) et cinq statistiques. Avec ce que tu connais, il faut une variable pour chaque information :

```cpp
string dracaufeuName{ "Dracaufeu" };
int dracaufeuHp{ 100 };
int dracaufeuAttack{ 84 };
// ... six autres variables pour Dracaufeu

string pikachuName{ "Pikachu" };
int pikachuHp{ 35 };
// ... sept autres pour Pikachu
```

Cela fait dix-huit variables pour deux Pokémon. Pour en ajouter un troisième, il faut tout recopier. Et pour le programme, rien ne relie `pikachuName` à `pikachuHp` : seul leur nom nous dit qu'elles vont ensemble.

Dans la vraie vie, on ferait une **fiche** par Pokémon, avec toujours les mêmes cases à remplir. En C++, cette fiche s'appelle une `struct`.

## 2. Étape 1 — la fiche

Au début de `main.cpp`, **avant** `main()` :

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

Ce code ne crée aucun Pokémon. Il décrit le **modèle** de la fiche, comme un formulaire vierge : quelles cases, et de quel type.

- `struct Pokemon` crée un nouveau **type**. `int` et `string` existaient déjà ; `Pokemon`, c'est toi qui l'inventes. On lui met une majuscule pour le reconnaître.
- Chaque ligne entre les accolades est un **champ** : une case de la fiche, avec son type et son nom.
- Le **point-virgule** après la dernière accolade est obligatoire.

Maintenant, remplissons deux fiches dans `main()` :

```cpp
int main() {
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

    cout << dracaufeu.name << " (niveau " << dracaufeu.level << ") : "
         << dracaufeu.hp << " PV" << endl;
    cout << pikachu.name << " (niveau " << pikachu.level << ") : "
         << pikachu.hp << " PV" << endl;

    return 0;
}
```

- `Pokemon dracaufeu{};` crée une variable de type `Pokemon`, exactement comme `int score{};` crée une variable de type `int`. Les accolades vides mettent les nombres à 0 et les textes à vide.
- Le **point** ouvre une case de la fiche : `dracaufeu.hp` se lit « les PV de Dracaufeu ».
- `dracaufeu.hp` et `pikachu.hp` sont deux cases différentes : chaque Pokémon a **sa** fiche.

> **Essaie** : ajoute un champ `string nickname;` au modèle. Donne un surnom à Pikachu, pas à Dracaufeu, et affiche les deux. Qu'affiche celui que tu n'as pas rempli ?

## 3. Étape 2 — les attaques

Une attaque aussi regroupe plusieurs informations : un nom, un type, une puissance… Il lui faut donc sa propre fiche. Ajoute `#include <vector>` et `using std::vector;` en haut du fichier, puis cette `struct` **au-dessus** de `struct Pokemon` :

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

Un Pokémon connaît plusieurs attaques : il lui faut une **liste** d'attaques. Ajoute un champ à la fin de `struct Pokemon` :

```cpp
    vector<Move> moves;     // la liste de ses attaques
```

Tu connais `vector<int>` et `vector<string>`. `vector<Move>` marche pareil, puisque `Move` est un type comme un autre. `Move` doit être écrite avant `Pokemon`, car le compilateur lit le fichier de haut en bas.

Dans `main()`, après avoir rempli la fiche de Dracaufeu :

```cpp
    Move lanceFlammes{ "Lance-Flammes", "Feu", 90, 100, 15, 15, 0.0f };
    Move dracogriffe{ "Dracogriffe", "Dragon", 70, 100, 25, 25, 0.1f };
    dracaufeu.moves.push_back(lanceFlammes);
    dracaufeu.moves.push_back(dracogriffe);
```

Et après celle de Pikachu :

```cpp
    Move eclair{ "Eclair", "Electrik", 40, 90, 25, 25, 0.2f };
    Move viveAttaque{ "Vive-Attaque", "Normal", 30, 100, 40, 40, 0.1f };
    pikachu.moves.push_back(eclair);
    pikachu.moves.push_back(viveAttaque);
```

Les accolades remplissent ici toute la fiche d'un coup, **dans l'ordre des champs** : `name`, puis `type`, puis `power`… C'est plus court, mais il faut connaître l'ordre. Avec une dizaine de champs, comme pour `Pokemon`, remplir case par case reste plus lisible.

Remplace les deux affichages de l'étape 1 par la liste des attaques de Dracaufeu :

```cpp
    cout << "Attaques de " << dracaufeu.name << " :" << endl;
    for (int i = 0; i < dracaufeu.moves.size(); i++) {
        cout << "- " << dracaufeu.moves[i].name
             << " (puissance " << dracaufeu.moves[i].power << ")" << endl;
    }
```

`dracaufeu.moves[i].name` se lit de gauche à droite : la fiche de Dracaufeu, sa liste d'attaques, l'attaque numéro `i`, son nom.

> **Essaie** : affiche aussi les attaques de Pikachu, avec leurs PP au format `Eclair (25/25 PP)`.

## 4. Étape 3 — le premier coup

### Qui commence ?

Le plus rapide. Le reste du combat ne doit pas se demander sans cesse s'il s'agit de Dracaufeu ou de Pikachu : on crée donc deux variables, `premierAttaquant` et `deuxiemeAttaquant`. Remplace l'affichage des attaques par :

```cpp
    cout << "Debut du combat entre " << dracaufeu.name << " et " << pikachu.name << " !" << endl;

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

`premierAttaquant = pikachu;` **photocopie toute la fiche** : le nom, les nombres et la liste d'attaques. Une seule ligne suffit, quel que soit le nombre de champs.

### L'attaque

Ajoute `#include <cstdlib>` et `#include <ctime>` en haut du fichier, et cette ligne au tout début de `main()`, pour que le hasard change à chaque lancement :

```cpp
    srand(static_cast<unsigned int>(time(0)));
```

Puis, à la suite du `if` / `else` :

```cpp
    // Choisir une attaque au hasard
    int nbAttaques = premierAttaquant.moves.size();
    int indice = rand() % nbAttaques;
    Move attaque = premierAttaquant.moves[indice];
    cout << premierAttaquant.name << " utilise " << attaque.name << " !" << endl;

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
    cout << deuxiemeAttaquant.name << " perd " << degats << " PV, il lui en reste "
         << deuxiemeAttaquant.hp << "." << endl;
```

- **Choisir** : `rand() % nbAttaques` donne un numéro entre 0 et `nbAttaques - 1`, donc toujours une attaque qui existe.
- **Calculer** : plus l'attaquant est fort, plus les dégâts montent ; plus la cible se défend, plus ils baissent. Une attaque Normal se heurte à la défense, les autres à la défense spéciale.
- `(int)(...)` transforme le résultat en nombre entier, en jetant ce qui suit la virgule : 20.18 devient 20.

C'est une version simplifiée : la formule des vrais jeux est plus compliquée.

### Et l'original ?

Ajoute cet affichage juste avant `return 0;` :

```cpp
    cout << "Les originaux : " << dracaufeu.name << " " << dracaufeu.hp << " PV, "
         << pikachu.name << " " << pikachu.hp << " PV" << endl;
```

Résultat :

```
Debut du combat entre Dracaufeu et Pikachu !
Pikachu utilise Vive-Attaque !
Dracaufeu perd 21 PV, il lui en reste 79.
Les originaux : Dracaufeu 100 PV, Pikachu 35 PV
```

Dracaufeu a perdu 21 PV… et `dracaufeu.hp` vaut toujours 100. C'est normal : on a écrit sur la **photocopie**, `deuxiemeAttaquant`. La fiche originale, `dracaufeu`, n'a pas bougé.

Ce n'est pas un défaut. On peut lancer un combat, puis un autre, et retrouver chaque fois des Pokémon en pleine forme.

> **Essaie** : donne 10 de vitesse à Pikachu. Qui attaque ? As-tu eu besoin de modifier le code de l'attaque ?

## 5. Étape 4 — le combat complet

Le combat continue **tant que** les deux Pokémon tiennent debout : c'est un `while`. Dans le code ci-dessous, les deux commentaires entre crochets sont à remplacer par du code :

```cpp
    int tour{ 1 };
    while (premierAttaquant.hp > 0 && deuxiemeAttaquant.hp > 0) {
        cout << endl << "--- Tour " << tour << " ---" << endl;

        // [le bloc d'attaque de l'étape 3]

        // La riposte, si la cible tient encore debout
        if (deuxiemeAttaquant.hp > 0) {
            // [le même bloc, en échangeant premierAttaquant et deuxiemeAttaquant]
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

Le `if` avant la riposte est important : sans lui, un Pokémon K.O. attaquerait encore. Retire aussi l'affichage des originaux, on le remettra à l'étape 5.

### Équilibrer

Lance plusieurs fois. Dracaufeu gagne toujours, au premier tour : il inflige au moins 117 dégâts, et Pikachu n'a que 35 PV. Le code est juste, mais le jeu est raté. Régler les nombres pour que le combat soit intéressant, c'est l'**équilibrage**, et cela fait partie du métier.

Change trois valeurs :

```cpp
    Move lanceFlammes{ "Lance-Flammes", "Feu", 15, 100, 15, 15, 0.0f };
    Move dracogriffe{ "Dracogriffe", "Dragon", 10, 100, 25, 25, 0.1f };
```

```cpp
    pikachu.hp = 80;
```

Le combat dure maintenant quatre ou cinq tours, et chacun peut gagner.

> **Essaie** : lance dix combats et compte les victoires. Qui est avantagé ? Change **une seule** valeur pour rapprocher les chances, puis recompte.

## 6. Étape 5 — ranger dans des fonctions

Le bloc d'attaque est écrit deux fois. Pour changer la formule des dégâts, il faudrait penser à la modifier aux deux endroits. Le remède, tu le connais : une fonction.

Une `struct` est un type comme un autre. Une fonction peut donc la recevoir en paramètre, et la renvoyer. Les prototypes, entre `struct Pokemon` et `main()` :

```cpp
Move chooseMove(Pokemon attaquant);
int computeDamage(Pokemon attaquant, Move attaque, Pokemon cible);
Pokemon attack(Pokemon attaquant, Pokemon cible);
```

Les définitions, après `main()` :

```cpp
// Choisit une attaque au hasard dans la liste de l'attaquant
Move chooseMove(Pokemon attaquant) {
    int nbAttaques = attaquant.moves.size();
    int indice = rand() % nbAttaques;
    return attaquant.moves[indice];
}

// Calcule les dégâts, sans blesser personne
int computeDamage(Pokemon attaquant, Move attaque, Pokemon cible) {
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

Reste à jouer l'attaque entière :

```cpp
// Joue une attaque et renvoie la fiche de la cible, blessée
Pokemon attack(Pokemon attaquant, Pokemon cible) {
    Move attaque = chooseMove(attaquant);
    int degats = computeDamage(attaquant, attaque, cible);
    cible.hp = cible.hp - degats;

    cout << attaquant.name << " utilise " << attaque.name << " !" << endl;
    cout << cible.name << " perd " << degats << " PV, il lui en reste "
         << cible.hp << "." << endl;
    return cible;
}
```

La boucle de combat devient très courte :

```cpp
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

Pourquoi `deuxiemeAttaquant = attack(...)`, et pas simplement `attack(...)` ? Parce qu'une fonction reçoit elle aussi une **photocopie** :

1. `attack` reçoit une photocopie de la fiche de la cible ;
2. elle baisse les PV sur cette photocopie ;
3. `return cible;` rend la photocopie modifiée ;
4. le `=` remplace l'ancienne fiche par la nouvelle.

> **Piège** : écris `attack(premierAttaquant, deuxiemeAttaquant);` sans le `deuxiemeAttaquant =`. Le programme compile, les dégâts s'affichent, mais les PV ne baissent jamais d'un tour à l'autre : la photocopie est jetée. Si tu oublies les deux `=`, le combat ne finit jamais (Ctrl + C pour l'arrêter).

La règle à garder : **la fonction renvoie, celui qui l'appelle range le résultat.**

> **Essaie** : remets l'affichage des originaux avant `return 0;`. Puis écris une fonction `void displayState(Pokemon pokemon)` qui affiche `Pikachu : 55 PV`, et appelle-la pour les deux Pokémon à la fin de chaque tour. Pourquoi n'a-t-elle rien à renvoyer ?

## 7. Étape 6 — blesser l'original : la carte de visite

Après le combat, `dracaufeu` et `pikachu` sont toujours intacts. Mais imagine une aventure, où un Pokémon **garde ses blessures** jusqu'au prochain centre de soins. Il faut alors que le combat touche la vraie fiche.

Une photocopie ne suffit plus. Au lieu de donner une copie de Pikachu, on va donner **son adresse**.

### Le pointeur

Tu en as déjà croisé dans *Pong*, avec `SDL_Window*` et `&event`. Un **pointeur** contient une **adresse mémoire** : c'est une **carte de visite**. Elle n'est pas la personne : elle indique où la trouver. De même, un pointeur ne contient pas le Pokémon : il indique l'endroit de la mémoire où sa fiche est vraiment rangée.

| On écrit | Cela veut dire |
|---|---|
| `Pokemon* carte` | `carte` est une carte de visite qui mène à un `Pokemon` |
| `nullptr` | une carte vierge, sans adresse |
| `&pikachu` | l'adresse mémoire de `pikachu`, à écrire sur une carte |
| `carte->hp` | va à l'adresse de la carte, et ouvre la case `hp` |
| `*carte` | va à l'adresse de la carte : la fiche entière |

L'étoile a deux rôles : après un **type**, elle annonce une carte de visite ; devant une **variable**, elle demande d'aller à l'adresse.

Dans *Pong*, la carte `window` menait à une fenêtre rangée dans le tas. Ici, `dracaufeu` et `pikachu` sont des variables ordinaires, rangées dans la **pile** de `main()`. Une carte peut mener à l'une ou à l'autre mémoire. Et comme la pile se libère toute seule, il n'y a rien à détruire.

### Dans le combat

`premierAttaquant` et `deuxiemeAttaquant` deviennent des cartes de visite :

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

Plus aucune fiche n'est photocopiée ici : il n'existe que deux Pokémon, et deux cartes qui y mènent. Dans la boucle et l'annonce du vainqueur, le point devient une flèche :

```cpp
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

Les trois fonctions ne changent pas : elles travaillent toujours sur des photocopies. Seul le rangement change. `*deuxiemeAttaquant = ...` veut dire : « va à l'adresse de la carte, et range la nouvelle fiche **là-bas** ».

Relance, et regarde la dernière ligne :

```
Pikachu gagne !
Les originaux : Dracaufeu -4 PV, Pikachu 7 PV
```

Cette fois, les originaux sont blessés.

> **Piège** : suivre une carte vierge. Si un pointeur vaut encore `nullptr`, `premierAttaquant->hp` n'a nulle part où aller, et le programme plante. Il faut toujours remplir la carte avant de la suivre.

### Photocopie ou carte de visite ?

Pose-toi une question : **faut-il modifier l'original ?**

- **Non** : fais une copie. C'est plus simple, et tu ne risques pas d'abîmer l'original.
- **Oui** : essaie d'abord de renvoyer le résultat avec `return`, comme à l'étape 5. Si cela ne suffit pas, utilise une carte de visite.

Dans la suite du cours, on revient aux copies.

> **Essaie** : après le combat, affiche `premierAttaquant->name` et `pikachu.name`. Change ensuite `pikachu.name`, et affiche de nouveau les deux. Combien y a-t-il de fiches Pikachu en mémoire ?

## Exercices

1. **Lire avant de lancer** — qu'affiche ce code, et pourquoi ?

   ```cpp
   Pokemon a{};
   a.name = "Salameche";
   a.hp = 39;

   Pokemon b = a;
   b.hp = 0;

   cout << a.hp << " " << b.hp << endl;
   ```

2. **Lire avant de lancer, avec une carte** — même question. Qu'est-ce qui a changé ?

   ```cpp
   Pokemon a{};
   a.name = "Salameche";
   a.hp = 39;

   Pokemon* b = &a;
   b->hp = 0;

   cout << a.hp << " " << b->hp << endl;
   ```

3. **Un nouveau combattant** — écris une fonction `Pokemon createBulbizarre()` qui crée une fiche, la remplit, lui ajoute deux attaques et la renvoie. Fais-le combattre à la place de Pikachu. Quelles lignes du combat as-tu dû changer ?

4. **Le coup critique** — le champ `criticalHitRate` ne sert pas encore. Dans `computeDamage`, tire un nombre entre 0 et 99. S'il est plus petit que `attaque.criticalHitRate * 100`, double les dégâts et affiche `Coup critique !`.

5. **Raté !** — même idée avec `accuracy` : une attaque de précision 90 échoue une fois sur dix. Dans quelle fonction placer le test ? Que doit renvoyer `attack` quand le coup échoue ?

6. **Les PP** *(plus costaud)* — chaque utilisation d'une attaque lui coûte 1 PP. Attention : `chooseMove` renvoie une **photocopie** de l'attaque, baisser ses PP ne changerait pas la liste. Indice : fais choisir un **numéro** d'attaque, et modifie `moves[numero].pp` dans la fiche de l'attaquant.

## Ce qu'il faut retenir

- Une `struct` est un **modèle de fiche** : elle regroupe sous un seul nom les informations qui vont ensemble. Ne pas oublier le point-virgule final.
- `Pokemon pikachu{};` crée une fiche ; `pikachu.hp` ouvre une de ses cases.
- Une `struct` est un type comme un autre : on peut la mettre dans un `vector`, dans une autre `struct`, la donner à une fonction et la renvoyer.
- `=` et le passage à une fonction font une **photocopie** : modifier la copie ne change pas l'original.
- **La fonction renvoie, celui qui l'appelle range le résultat** : `cible = attack(attaquant, cible);`
- Un **pointeur** contient l'**adresse mémoire** d'un objet : c'est une carte de visite, pas l'objet entier. `&` donne l'adresse, `->` et `*` y vont.
- Copie d'abord. La carte de visite, seulement quand il faut toucher l'original.

Il reste un défaut : Dracaufeu peut finir à **-4 PV**, et rien n'empêche d'écrire `pikachu.hp = -5000;`. La fiche accepte n'importe quoi. La deuxième partie y répond avec les **classes**.
