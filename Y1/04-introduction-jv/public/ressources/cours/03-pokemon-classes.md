# Cours 03 — Pokémon, deuxième partie : de la `struct` à la classe

> **Avant** : la première partie, [Un combat avec des `struct`](02-pokemon-struct.md).
>
> **Comment travailler** : repars du programme de l'**étape 5**, celui qui combat avec des copies (dossier `pokemon_5_fonctions`), et retire l'affichage « Les originaux ». Les dossiers `pokemon_7_classe` à `pokemon_11_heritage` contiennent le `main.cpp` complet de chaque étape, pour comparer.

La fiche de la première partie a un défaut : n'importe quelle ligne du programme peut y écrire n'importe quoi.

```cpp
pikachu.hp = -5000;
```

Le compilateur accepte, et le combat affiche des PV négatifs. On voudrait une fiche qui **se défende** : qu'on ne puisse changer les PV qu'en respectant les règles du jeu. C'est ce que permet une **classe**.

## 1. Étape 7 — de `struct` à `class`

Dans `Move` et dans `Pokemon`, remplace le mot `struct` par `class`, sans rien changer d'autre. Compile.

Le compilateur affiche une longue liste d'erreurs, dont celle-ci, sur `dracaufeu.name = "Dracaufeu";` : `name` est un membre **privé** de `Pokemon` (erreur C2248 dans Visual Studio).

C'est la différence entre les deux mots :

- dans une `struct`, tout est **public** au départ : tout le programme peut ouvrir les cases ;
- dans une `class`, tout est **privé** au départ : les cases sont fermées au reste du programme.

Pour les rouvrir, ajoute `public:` au début des deux classes :

```cpp
class Move {
public:
    string name;
    string type;            // Feu, Electrik, Normal...
    int power;
    int accuracy;           // précision, de 0 à 100
    int pp;                 // utilisations restantes
    int ppMax;
    float criticalHitRate;  // taux de coup critique, de 0.0 à 1.0
};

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

Tout ce qui suit `public:` est ouvert à tous. Le programme remarche exactement comme avant : pour l'instant, on n'a rien gagné, mais on peut maintenant **choisir** ce qu'on ferme.

Deux mots de vocabulaire. La **classe**, c'est le modèle : `Pokemon`. Un **objet**, c'est un exemplaire fabriqué à partir du modèle : `pikachu`, `dracaufeu`.

> **Essaie** : déplace `public:` juste sous `string name;` dans `Pokemon`, et compile. Quelles lignes du programme sont refusées ? Remets-le ensuite à sa place.

## 2. Étape 8 — une fonction dans la classe

Une classe peut contenir des cases, mais aussi des **fonctions**. Tu en utilises depuis longtemps : dans `moves.size()` et `moves.push_back(...)`, `size` et `push_back` sont des fonctions rangées dans la classe `vector`.

Donnons à `Pokemon` sa première fonction. Dans la classe, sous `moves` :

```cpp
    void displayState();
```

C'est un prototype, comme ceux que tu connais. La définition va après `main()` :

```cpp
// Affiche le nom et les PV du Pokémon
void Pokemon::displayState() {
    cout << name << " : " << hp << " PV" << endl;
}
```

Et on l'appelle à la fin de chaque tour, juste avant `tour = tour + 1;` :

```cpp
        premierAttaquant.displayState();
        deuxiemeAttaquant.displayState();
```

On appelle cela une **fonction membre**, ou **méthode**.

- `Pokemon::` devant le nom veut dire « la fonction `displayState` **de la classe** `Pokemon` ». Sans lui, ce serait une fonction ordinaire, qui ne connaîtrait ni `name` ni `hp`.
- Elle n'a **pas de paramètre**. Le Pokémon, c'est celui qui est écrit avant le point.
- À l'intérieur, on écrit `name` et non `pikachu.name`. Pendant `premierAttaquant.displayState()`, `name` est le nom de `premierAttaquant` ; à la ligne suivante, c'est celui de `deuxiemeAttaquant`.

Une autre différence compte beaucoup. Une fonction ordinaire reçoit une **photocopie** de la fiche. Une fonction membre travaille **sur l'objet lui-même** : pas de photocopie, et rien à renvoyer. Elle peut donc modifier l'objet, et on s'en sert tout de suite.

> **Essaie** : écris une fonction membre `void displayMoves();` qui affiche la liste des attaques du Pokémon. Appelle-la pour les deux avant le combat.

## 3. Étape 9 — protéger les PV

La règle du jeu : les PV restent **entre 0 et un maximum**. On va fermer la case `hp`, et obliger tout le monde à passer par une fonction qui vérifie.

Dans la classe, retire `int hp;` de sa place, et termine ainsi :

```cpp
    void displayState();

    int getHp() { return hp; }
    void setHp(int value);

private:
    int hp;
};
```

`private:` ferme tout ce qui suit. Seules les fonctions de la classe peuvent encore toucher à `hp`. Le reste du programme dispose de deux guichets :

- `getHp()` (*get*, obtenir) **lit** les PV. Elle est si courte qu'on écrit son code directement dans la classe ;
- `setHp(value)` (*set*, régler) **change** les PV, en appliquant la règle. Sa définition, après `main()` :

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

Le maximum est une règle que l'on choisit : ici, deux fois le niveau.

Compile : le compilateur signale **tous** les endroits qui touchaient à `hp`. Il te fait la liste des corrections. Pour remplir les fiches :

```cpp
    dracaufeu.setHp(100);
```

```cpp
    pikachu.level = 50;
    pikachu.setHp(80);
```

Pikachu passe au niveau 50 : au niveau 25, son maximum serait de 50 PV. Dans la boucle et l'annonce du vainqueur, `.hp` devient `.getHp()` :

```cpp
    while (premierAttaquant.getHp() > 0 && deuxiemeAttaquant.getHp() > 0) {
```

Et dans `attack` :

```cpp
    cible.setHp(cible.getHp() - degats);

    cout << attaquant.name << " utilise " << attaque.name << " !" << endl;
    cout << cible.name << " perd " << degats << " PV, il lui en reste "
         << cible.getHp() << "." << endl;
    return cible;
```

`cible.setHp(cible.getHp() - degats)` se lit de l'intérieur vers l'extérieur : prends les PV actuels, enlève les dégâts, règle les PV sur le résultat.

Relance : un Pokémon K.O. affiche maintenant 0, jamais -4. La règle est écrite **à un seul endroit**, et personne ne peut la contourner. Ce principe s'appelle l'**encapsulation**.

> **Piège** : dans `main()`, `level` doit être rempli **avant** l'appel à `setHp`. Sinon le niveau vaut encore 0, le maximum aussi, et le Pokémon commence le combat K.O.

> **Essaie** : écris `pikachu.hp = -5000;` dans `main()`, et lis l'erreur. Remplace par `pikachu.setHp(-5000);`, puis par `pikachu.setHp(5000);`. Combien de PV a Pikachu dans chaque cas ?

## 4. Étape 10 — des statistiques qui se calculent

Autre règle : les statistiques d'un Pokémon dépendent de son **niveau**. Plutôt que de remplir six nombres à la main, demandons à l'objet de les calculer. Voici la classe complète :

```cpp
class Pokemon {
public:
    string name;
    string type;
    int level;
    vector<Move> moves;     // la liste de ses attaques

    void displayState();
    void computeStats();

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

Les cinq statistiques rejoignent `hp` dans la partie privée. Elles ont chacune un `get`, mais **pas de `set`** : on peut les lire, jamais les changer de l'extérieur. Seule `computeStats` les écrit :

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

Remplir une fiche devient bien plus court :

```cpp
    Pokemon pikachu{};
    pikachu.name = "Pikachu";
    pikachu.type = "Electrik";
    pikachu.level = 50;
    pikachu.computeStats();
```

Fais de même pour Dracaufeu. Puis laisse le compilateur te guider pour le reste : `getSpeed()` dans le choix du premier attaquant, et dans `computeDamage` :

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

Lance plusieurs combats : Pikachu gagne toujours, au deuxième tour. Les deux Pokémon sont au niveau 50, et la formule est la même pour tous : ils ont donc **exactement les mêmes statistiques**. Dracaufeu n'est plus qu'un Pikachu avec un autre nom et d'autres attaques.

> **Essaie** : mets Dracaufeu au niveau 60, puis 80. Qui commence ? Qui gagne ?

## 5. Étape 11 — `Dracaufeu` et `Pikachu` : l'héritage

Il faut une formule par espèce. On pourrait recopier toute la classe `Pokemon` deux fois et changer `computeStats`, mais on se retrouverait avec trois fois le même code.

L'**héritage** évite la copie. On dit : « un Pikachu **est un** Pokémon, avec une différence ». Sous la classe `Pokemon` :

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

`class Pikachu : public Pokemon` se lit « `Pikachu` hérite de `Pokemon` ». La classe **fille** `Pikachu` reçoit tout ce que contient la classe **mère** `Pokemon` : `name`, `moves`, `getHp()`, `setHp()`, `displayState()`… On n'écrit que ce qui change.

Ici, `computeStats` change. Il faut le dire des deux côtés :

- dans la mère, `virtual` : « mes filles ont le droit de remplacer cette fonction » ;
- dans la fille, `override` : « je remplace celle de ma mère ». Si tu te trompes dans le nom, le compilateur te prévient.

Dans `Pokemon`, la ligne devient donc :

```cpp
    virtual void computeStats();
```

Puis chaque espèce reçoit sa formule, après `main()` :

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

Les cases sont des `int` : la partie après la virgule est jetée, comme avec `(int)`.

### `protected` : ouvert à la famille

Compile. Nouvelle erreur : `hp` est privé, et `Pikachu` n'a pas le droit d'y toucher. `private` ferme à **tout le monde**, même aux classes filles. Dans `Pokemon`, remplace `private:` par `protected:`.

| Mot | Qui peut ouvrir la case ? |
|---|---|
| `public` | tout le programme |
| `protected` | la classe et ses filles |
| `private` | la classe seulement |

### Le combat

Dans `main()`, chaque Pokémon prend sa vraie classe :

```cpp
    Dracaufeu dracaufeu{};
```

```cpp
    Pikachu pikachu{};
```

Les statistiques ont changé, donc l'équilibre aussi. Dernier réglage, sur les attaques de Dracaufeu :

```cpp
    Move lanceFlammes{ "Lance-Flammes", "Feu", 30, 100, 15, 15, 0.0f };
    Move dracogriffe{ "Dracogriffe", "Dragon", 20, 100, 25, 25, 0.1f };
```

Et c'est tout : la boucle, `attack`, `computeDamage` et `chooseMove` **n'ont pas bougé d'une ligne**. Elles demandent un `Pokemon`, et un Pikachu **est un** Pokémon. Chacun gagne maintenant environ un combat sur deux.

> **Piège** : `premierAttaquant` est un `Pokemon`, pas un `Pikachu`. Quand on écrit `premierAttaquant = pikachu;`, la photocopie garde tous les nombres, mais oublie l'espèce. Le combat est juste, car les statistiques sont **déjà calculées**. Mais `premierAttaquant.computeStats();` utiliserait la formule générale de `Pokemon`. La règle : on appelle `computeStats()` sur `pikachu` et `dracaufeu`, **avant** de les copier.

> **Essaie** : trompe-toi exprès. Pour `Pikachu`, écris `computeStat`, sans le `s`, dans la classe **et** dans la définition après `main()`. Lis l'erreur. Retire ensuite le mot `override` : le programme compile, mais avec combien de PV Pikachu commence-t-il ? Quelle formule a servi ? À quoi sert donc `override` ?

## Exercices

1. **Lire avant de lancer** — qu'affiche ce code, avec le programme de l'étape 11 ?

   ```cpp
   Pikachu p{};
   p.name = "Pikachu";
   p.level = 10;
   p.computeStats();
   p.setHp(p.getHp() - 50);
   p.displayState();
   ```

2. **Trouver les erreurs** — deux de ces lignes, écrites dans `main()`, sont refusées. Lesquelles, et pourquoi ?

   ```cpp
   Pikachu p{};
   p.level = 10;
   p.computeStats();
   p.speed = 200;
   cout << p.getSpeed() << endl;
   p.setSpeed(200);
   ```

3. **Une nouvelle espèce** — ajoute une classe `Bulbizarre`, avec sa formule et deux attaques. Fais-la combattre contre Pikachu, puis règle ses nombres pour que le combat soit équilibré.

4. **Encaisser et se soigner** — écris deux fonctions membres de `Pokemon` : `void takeDamage(int degats);` et `void heal(int soin);`. Les deux passent par `setHp`. Utilise la première dans `attack`. Pourquoi n'as-tu pas besoin de revérifier les limites ?

5. **Protéger les PP** — dans `Move`, rends `pp` et `ppMax` privés. Le compilateur refuse alors `Move eclair{ "Eclair", ... };` : pourquoi, à ton avis ? Remplis les attaques case par case, et écris une fonction `void setPpMax(int value);` qui règle les deux PP d'un coup.

6. **Le vrai maximum** *(plus costaud)* — `setHp` limite les PV à `level * 2`. Un Pikachu de niveau 50 commence à 55 PV, mais il pourrait se soigner jusqu'à 100. Ajoute une case protégée `maxHp`, remplie par `computeStats` dans chaque classe, et utilise-la dans `setHp`.

## Ce qu'il faut retenir

- Une **classe** est un modèle, un **objet** est un exemplaire : `Pokemon` et `pikachu`.
- Dans une `struct`, tout est public au départ ; dans une `class`, tout est privé.
- Une **fonction membre** appartient à la classe. Elle travaille **sur l'objet lui-même**, celui qui est écrit avant le point, et pas sur une photocopie. Sa définition s'écrit `void Pokemon::displayState()`.
- **Encapsulation** : on ferme les cases sensibles, et on passe par des fonctions comme `getHp` et `setHp`. La règle du jeu est écrite à un seul endroit.
- **Héritage** : `class Pikachu : public Pokemon` veut dire « un Pikachu **est un** Pokémon ». La fille reçoit tout, et n'écrit que ce qui change.
- `virtual` dans la mère autorise le remplacement d'une fonction ; `override` dans la fille l'annonce.
- `public` : tout le monde ; `protected` : la famille ; `private` : la classe seule.

Dans le prochain bloc, les objets passent de la console à l'écran : une sonde spatiale et des étoiles, qui seront toutes des `Sprite`.
