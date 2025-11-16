#include <iostream>
#include <stdexcept>   // pour exceptions standard
using namespace std;

class Test {
public:
    static int tableau[];

public:
    static int division(int indice, int diviseur) {

        // Vérifier indice hors limites
        if (indice < 0 || indice >= 10)
            throw out_of_range("Erreur : indice hors limites !");

        // Vérifier division par zéro
        if (diviseur == 0)
            throw runtime_error("Erreur : division par zero !");

        return tableau[indice] / diviseur;
    }
};

// Initialisation du tableau statique
int Test::tableau[] = {17, 12, 15, 38, 29, 157, 89, -22, 0, 5};

int main() {

    int x, y;

    try {
        cout << "Entrez l’indice de l’entier a diviser : ";
        cin >> x;

        cout << "Entrez le diviseur : ";
        cin >> y;

        cout << "Le resultat de la division est : "
             << Test::division(x, y) << endl;
    }
    catch (const exception &e) {
        // Affiche l’erreur et arrete le programme
        cerr << e.what() << endl;
        cerr << "Arret du programme." << endl;
        return 1;
    }

    return 0;
}