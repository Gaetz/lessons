# QCM — Introduction au jeu vidéo : Pong, Pokémon, Lunar Lander

10 questions de compréhension, une idée par question, sans piège. La bonne réponse est donnée sous les choix, sur une ligne à part : les choix se copient tels quels dans le système QCM d'École Directe.

**Q1.** Quels sont les trois temps que la boucle de jeu répète à chaque image ?

- Ouvrir la fenêtre (`setup()`), dessiner (`draw()`), fermer la fenêtre (`clean()`)
- Préparer (`setup()`), mettre à jour (`update()`), nettoyer (`clean()`)
- Lire les actions du joueur (`handleInputs()`), mettre à jour (`update()`), dessiner (`draw()`)
- Charger les images (`load()`), les afficher (`draw()`), les détruire (`clean()`)

**Réponse :** Lire les actions du joueur (`handleInputs()`), mettre à jour (`update()`), dessiner (`draw()`) *(`setup()` et `clean()` ne sont appelées qu'une fois, avant et après la boucle)*

**Q2.** À chaque image, le jeu exécute cette ligne. Au départ, `x` vaut 100 et `vitesse` vaut -4. Que vaut `x` après deux images ?

```cpp
x = x + vitesse;
```

- 96
- 92
- 104
- 108

**Réponse :** 92 *(la vitesse est ce qu'on ajoute à la position à chaque image : 100, puis 96, puis 92)*

**Q3.** À quel moment la mémoire de la variable `bonus` est-elle libérée ?

```cpp
int main()
{
    int score { 0 };
    if (score == 0)
    {
        int bonus { 10 };
        score = score + bonus;
    }
    return 0;
}
```

- Jamais : il faut la libérer soi-même
- Juste après la ligne où elle est créée
- Quand `score` change de valeur
- À l'accolade fermante du `if`

**Réponse :** À l'accolade fermante du `if` *(`bonus` est dans la pile : elle est libérée toute seule, à la sortie de son bloc)*

**Q4.** Que contient la variable `window` ?

```cpp
SDL_Window* window = SDL_CreateWindow("Pong", 800, 600, 0);
```

- L'adresse mémoire de la fenêtre
- La fenêtre entière
- Une copie de la fenêtre
- Le titre de la fenêtre

**Réponse :** L'adresse mémoire de la fenêtre *(l'étoile annonce un pointeur : une carte de visite, qui porte l'adresse de l'objet)*

**Q5.** Qu'affiche ce programme ?

```cpp
#include <iostream>
using namespace std;

struct Pokemon
{
    int hp;
};

int main()
{
    Pokemon a { 39 };
    Pokemon b = a;
    b.hp = 0;
    cout << a.hp;
    return 0;
}
```

- 0
- Rien
- 39
- Le programme ne compile pas

**Réponse :** 39 *(`b` est une photocopie de `a` : la modifier ne change pas l'original)*

**Q6.** Qu'affiche ce programme ?

```cpp
#include <iostream>
using namespace std;

struct Pokemon
{
    int hp;
};

void blesser(Pokemon cible)
{
    cible.hp = cible.hp - 10;
}

int main()
{
    Pokemon pikachu { 35 };
    blesser(pikachu);
    cout << pikachu.hp;
    return 0;
}
```

- 35
- 25
- 10
- Le programme ne compile pas

**Réponse :** 35 *(la fonction reçoit une photocopie : elle blesse la copie, l'original garde ses 35 PV)*

**Q7.** Si on n'écrit ni `public:` ni `private:`, quelle est la différence entre une `struct` et une `class` ?

- Il n'y en a aucune
- Les membres d'une `struct` sont privés, ceux d'une `class` sont publics
- Une `struct` ne peut pas contenir de fonctions
- Les membres d'une `struct` sont publics, ceux d'une `class` sont privés

**Réponse :** Les membres d'une `struct` sont publics, ceux d'une `class` sont privés *(la `struct` est ouverte au départ, la `class` est fermée : on choisit ensuite ce qu'on ouvre avec `public:`)*

**Q8.** Dans `main()`, quelle ligne affiche les PV de `pikachu` ?

```cpp
class Pokemon
{
public:
    int getHp() { return hp; }

private:
    int hp { 35 };
};

int main()
{
    Pokemon pikachu {};
    // ...
}
```

- `cout << pikachu.getHp();`
- `cout << pikachu.hp;`
- `cout << getHp();`
- `cout << Pokemon.hp;`

**Réponse :** `cout << pikachu.getHp();` *(c'est l'encapsulation : `hp` est privée, le reste du programme la lit en passant par son getter)*

**Q9.** Que vaut `hp` après l'appel `pikachu.setHp(-20);` ?

```cpp
void Pokemon::setHp(int value)
{
    if (value < 0)
    {
        hp = 0;
    }
    else
    {
        hp = value;
    }
}
```

- -20
- 0
- 20
- L'ancienne valeur de `hp`, inchangée

**Réponse :** 0 *(`setHp` applique la règle du jeu : les PV ne descendent jamais sous 0)*

**Q10.** Que veut dire cette ligne ?

```cpp
class Lander : public Sprite
```

- Un `Lander` contient une liste de `Sprite`
- Un `Sprite` est un `Lander`
- Un `Lander` est un `Sprite` : il reçoit tout ce que contient `Sprite`
- `Lander` est une copie de `Sprite`, sous un autre nom

**Réponse :** Un `Lander` est un `Sprite` : il reçoit tout ce que contient `Sprite` *(c'est l'héritage : la classe fille reçoit tout de la mère, et ajoute ce qui lui est propre)*
