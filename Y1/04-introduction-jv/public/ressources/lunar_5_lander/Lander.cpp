#include "Lander.h"

// Fait tomber la sonde, ou la pousse si le moteur est allumé
void Lander::update() {
    vy = vy + ACCELERATION;
    if (engineOn) {
        vy = vy + THRUST;
    }

    y = y + vy;
}
