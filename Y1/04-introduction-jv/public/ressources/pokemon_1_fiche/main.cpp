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
