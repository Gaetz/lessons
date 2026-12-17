#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>

using std::string;
using std::vector;
using std::cout;
using std::endl;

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
    vector<Move> moves;     // la liste de ses attaques

    void displayState();
    virtual void computeStats();

    int getHp() { return hp; }
    int getAttack() { return attack; }
    int getAttackSpe() { return attackSpe; }
    int getDefense() { return defense; }
    int getDefenseSpe() { return defenseSpe; }
    int getSpeed() { return speed; }

    void setHp(int value);

protected:
    int hp;
    int attack;
    int attackSpe;
    int defense;
    int defenseSpe;
    int speed;
};

class Dracaufeu : public Pokemon {
public:
    void computeStats() override;
};

class Pikachu : public Pokemon {
public:
    void computeStats() override;
};

Move chooseMove(Pokemon attaquant);
int computeDamage(Pokemon attaquant, Move attaque, Pokemon cible);
Pokemon attack(Pokemon attaquant, Pokemon cible);

int main() {
    srand(static_cast<unsigned int>(time(0)));

    Dracaufeu dracaufeu{};
    dracaufeu.name = "Dracaufeu";
    dracaufeu.type = "Feu";
    dracaufeu.level = 50;
    dracaufeu.computeStats();

    Move lanceFlammes{ "Lance-Flammes", "Feu", 30, 100, 15, 15, 0.0f };
    Move dracogriffe{ "Dracogriffe", "Dragon", 20, 100, 25, 25, 0.1f };
    dracaufeu.moves.push_back(lanceFlammes);
    dracaufeu.moves.push_back(dracogriffe);

    Pikachu pikachu{};
    pikachu.name = "Pikachu";
    pikachu.type = "Electrik";
    pikachu.level = 50;
    pikachu.computeStats();

    Move eclair{ "Eclair", "Electrik", 40, 90, 25, 25, 0.2f };
    Move viveAttaque{ "Vive-Attaque", "Normal", 30, 100, 40, 40, 0.1f };
    pikachu.moves.push_back(eclair);
    pikachu.moves.push_back(viveAttaque);

    cout << "Debut du combat entre " << dracaufeu.name << " et " << pikachu.name << " !" << endl;

    // Le plus rapide attaque en premier
    Pokemon premierAttaquant{};
    Pokemon deuxiemeAttaquant{};

    if (dracaufeu.getSpeed() > pikachu.getSpeed()) {
        premierAttaquant = dracaufeu;
        deuxiemeAttaquant = pikachu;
    }
    else {
        premierAttaquant = pikachu;
        deuxiemeAttaquant = dracaufeu;
    }

    int tour{ 1 };
    while (premierAttaquant.getHp() > 0 && deuxiemeAttaquant.getHp() > 0) {
        cout << endl << "--- Tour " << tour << " ---" << endl;

        deuxiemeAttaquant = attack(premierAttaquant, deuxiemeAttaquant);

        if (deuxiemeAttaquant.getHp() > 0) {
            premierAttaquant = attack(deuxiemeAttaquant, premierAttaquant);
        }

        premierAttaquant.displayState();
        deuxiemeAttaquant.displayState();

        tour = tour + 1;
    }

    if (premierAttaquant.getHp() > 0) {
        cout << premierAttaquant.name << " gagne !" << endl;
    }
    else {
        cout << deuxiemeAttaquant.name << " gagne !" << endl;
    }

    return 0;
}

// Affiche le nom et les PV du Pokémon
void Pokemon::displayState() {
    cout << name << " : " << hp << " PV" << endl;
}

// Calcule les statistiques à partir du niveau
void Pokemon::computeStats() {
    hp = level;
    attack = level;
    attackSpe = level;
    defense = level;
    defenseSpe = level;
    speed = level;
}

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
        defenseCible = cible.getDefense();
    }
    else {
        defenseCible = cible.getDefenseSpe();
    }
    float puissance = attaquant.getAttack() * attaque.power;
    return (int)(puissance / defenseCible);
}

// Joue une attaque et renvoie la fiche de la cible, blessée
Pokemon attack(Pokemon attaquant, Pokemon cible) {
    Move attaque = chooseMove(attaquant);
    int degats = computeDamage(attaquant, attaque, cible);
    cible.setHp(cible.getHp() - degats);

    cout << attaquant.name << " utilise " << attaque.name << " !" << endl;
    cout << cible.name << " perd " << degats << " PV, il lui en reste "
         << cible.getHp() << "." << endl;
    return cible;
}
