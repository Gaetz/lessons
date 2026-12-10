#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>

using std::string;
using std::vector;
using std::cout;
using std::endl;

struct Move {
    string name;
    string type;            // Feu, Electrik, Normal...
    int power;
    int accuracy;           // précision, de 0 à 100
    int pp;                 // utilisations restantes
    int ppMax;
    float criticalHitRate;  // taux de coup critique, de 0.0 à 1.0
};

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

    vector<Move> moves;     // la liste de ses attaques
};

int main() {
    srand(static_cast<unsigned int>(time(0)));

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

    Move lanceFlammes{ "Lance-Flammes", "Feu", 15, 100, 15, 15, 0.0f };
    Move dracogriffe{ "Dracogriffe", "Dragon", 10, 100, 25, 25, 0.1f };
    dracaufeu.moves.push_back(lanceFlammes);
    dracaufeu.moves.push_back(dracogriffe);

    Pokemon pikachu{};
    pikachu.name = "Pikachu";
    pikachu.type = "Electrik";
    pikachu.level = 25;
    pikachu.hp = 80;
    pikachu.attack = 55;
    pikachu.attackSpe = 50;
    pikachu.defense = 40;
    pikachu.defenseSpe = 50;
    pikachu.speed = 90;

    Move eclair{ "Eclair", "Electrik", 40, 90, 25, 25, 0.2f };
    Move viveAttaque{ "Vive-Attaque", "Normal", 30, 100, 40, 40, 0.1f };
    pikachu.moves.push_back(eclair);
    pikachu.moves.push_back(viveAttaque);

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

    int tour{ 1 };
    while (premierAttaquant.hp > 0 && deuxiemeAttaquant.hp > 0) {
        cout << endl << "--- Tour " << tour << " ---" << endl;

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

        // La riposte, si la cible tient encore debout
        if (deuxiemeAttaquant.hp > 0) {
            // Choisir une attaque au hasard
            int nbAttaques = deuxiemeAttaquant.moves.size();
            int indice = rand() % nbAttaques;
            Move attaque = deuxiemeAttaquant.moves[indice];
            cout << deuxiemeAttaquant.name << " utilise " << attaque.name << " !" << endl;

            // Calculer les dégâts
            float defenseCible{ 0 };
            if (attaque.type == "Normal") {
                defenseCible = premierAttaquant.defense;
            }
            else {
                defenseCible = premierAttaquant.defenseSpe;
            }
            float puissance = deuxiemeAttaquant.attack * attaque.power;
            int degats = (int)(puissance / defenseCible);

            // Blesser la cible
            premierAttaquant.hp = premierAttaquant.hp - degats;
            cout << premierAttaquant.name << " perd " << degats << " PV, il lui en reste "
                 << premierAttaquant.hp << "." << endl;
        }

        tour = tour + 1;
    }

    if (premierAttaquant.hp > 0) {
        cout << premierAttaquant.name << " gagne !" << endl;
    }
    else {
        cout << deuxiemeAttaquant.name << " gagne !" << endl;
    }

    return 0;
}
