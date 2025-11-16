#include <iostream>
using namespace std;

// Template qui retourne le carré d'une valeur T.
// On prend l'argument par const reference pour éviter copie inutile sur types complexes.
template <typename T>
T carre(const T& v) {
    return v * v; // nécessite que l'opérateur * soit défini pour T
}

int main() {
    cout << "carre(3) = " << carre(3) << "\n";           // int -> 9
    cout << "carre(2.5) = " << carre(2.5) << "\n";       // double -> 6.25
    // fonctionne aussi pour types utilisateurs si opérateur* est défini
    return 0;
}