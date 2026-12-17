#include <iostream>
#include <string>
#include <vector>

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

    Move lanceFlammes{ "Lance-Flammes", "Feu", 90, 100, 15, 15, 0.0f };
    Move dracogriffe{ "Dracogriffe", "Dragon", 70, 100, 25, 25, 0.1f };
    dracaufeu.moves.push_back(lanceFlammes);
    dracaufeu.moves.push_back(dracogriffe);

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

    Move eclair{ "Eclair", "Electrik", 40, 90, 25, 25, 0.2f };
    Move viveAttaque{ "Vive-Attaque", "Normal", 30, 100, 40, 40, 0.1f };
    pikachu.moves.push_back(eclair);
    pikachu.moves.push_back(viveAttaque);

    cout << "Attaques de " << dracaufeu.name << " :" << endl;
    for (int i = 0; i < dracaufeu.moves.size(); i++) {
        cout << "- " << dracaufeu.moves[i].name
             << " (puissance " << dracaufeu.moves[i].power << ")" << endl;
    }

    return 0;
}
