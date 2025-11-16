// point_conditional.cpp
#include <iostream>
#include <type_traits> // std::is_same
using namespace std;

template <class T>
class point {
    T x, y;
public:
    point(T abs, T ord) : x(abs), y(ord) {}
    void affiche();
};

template <class T>
void point<T>::affiche() {
    if (std::is_same<T, char>::value) {
        // si T est char, afficher les codes numériques
        cout << "Coordonnees : " << int(x) << " " << int(y) << "\n";
    } else {
        // comportement par défaut
        cout << "Coordonnees : " << x << " " << y << "\n";
    }
}

int main() {
    point<int> p1(6, 7);
    p1.affiche();           // Coordonnees : 6 7

    point<char> pc(60, 65);
    pc.affiche();           // Coordonnees : 60 65

    return 0;
}