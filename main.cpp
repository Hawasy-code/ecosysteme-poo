#include "ecosysteme.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int main() {
    srand(time(nullptr));

    int nbMoutons, nbLoups, nbTours;
    cout << "=== Simulation Ecosysteme ===\n";
    cout << "Grille : " << LARGEUR << " x " << HAUTEUR << "\n";
    cout << "Nombre de moutons : "; cin >> nbMoutons;
    cout << "Nombre de loups   : "; cin >> nbLoups;
    cout << "Nombre de tours   : "; cin >> nbTours;

    if(nbMoutons + nbLoups > LARGEUR * HAUTEUR) {
        cout << "Trop d'animaux ! Max " << LARGEUR * HAUTEUR << "\n";
        return 1;
    }

    Univers u(LARGEUR, HAUTEUR, nbMoutons, nbLoups);
    u.simuler(nbTours);
    return 0;
}