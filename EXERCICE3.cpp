#include <iostream>
#include <stdexcept> // Pour la gestion des erreurs (bonne pratique)

using namespace std;

/**
 * @class vect
 * Implémentation d'un "vecteur" dynamique d'entiers.
 * Note: Cette version pose problème car elle n'implémente pas la copie profonde.
 */
class vect
{
protected:
    int nelem; // nombre d'éléments
    int* adr;  // pointeur vers le tableau dynamique

public:
    // Constructeur : alloue le tableau dynamique de taille n
    vect (int n); 
    
    // Destructeur : libère la mémoire allouée
    ~vect (); 
    
    // Opérateur [] : permet d'accéder à l'élément à l'indice i
    int & operator [] (int i); 
    
    // Fonction membre demandée : retourne la dimension du vecteur
    int taille() const;
};

// ----------------------------------------------------------------------
// Implémentation des méthodes
// ----------------------------------------------------------------------

// Constructeur
vect::vect (int n) : nelem(n) {
    if (n <= 0) { // S'assurer que la taille est valide
        nelem = 0;
        adr = nullptr;
        if (n < 0) throw runtime_error("Erreur: Taille du vecteur négative.");
    } else {
        adr = new int[nelem]; // Allocation de la mémoire
    }
    cout << "  [INFO] Constructeur appelé (Taille: " << nelem << ")" << endl;
}

// Destructeur
vect::~vect () {
    if (adr != nullptr) {
        delete[] adr; // Libération de la mémoire
    }
    cout << "  [INFO] Destructeur appelé et mémoire libérée." << endl;
}

// Opérateur [] (Retourne une référence pour permettre l'affectation)
int & vect::operator[] (int i) {
    if (i < 0 || i >= nelem) {
        // En cas d'indice hors limites, il faudrait idéalement lever une exception std::out_of_range
        cerr << "Erreur: Indice hors limites (" << i << "). Comportement indéfini." << endl;
    }
    return adr[i];
}

// Fonction taille()
int vect::taille() const {
    return nelem;
}

// ----------------------------------------------------------------------
// Programme d'essai
// ----------------------------------------------------------------------

int main() {
    cout << "--- Début du programme d'essai de la classe vect ---" << endl;

    // 1. Création et utilisation du vecteur A
    cout << "\n[1] Création de vect A (taille 5) et initialisation." << endl;
    vect A(5);

    // Initialisation
    for (int i = 0; i < A.taille(); ++i) {
        A[i] = (i + 1) * 10;
    }

    // Affichage
    cout << "  Taille de A : " << A.taille() << endl;
    cout << "  A[2] (via operator[]) : " << A[2] << endl; 
    
    // 2. Démonstration du problème de copie superficielle (Shallow Copy)
    // C++ appelle le constructeur de recopie par défaut qui copie adr.
    cout << "\n[2] Tentative de copie superficielle (vect B = A;)" << endl;
    vect B = A;
    cout << "  B[2] est initialement: " << B[2] << endl;
    
    // Modification d'un élément dans B
    cout << "  Modification de B[2] à 999..." << endl;
    B[2] = 999; 
    
    // Vérification de A
    cout << "  Valeur de A[2] après modification de B: " << A[2] << endl;
    
    // Résultat : A[2] vaut aussi 999 car A.adr et B.adr pointent vers la même zone mémoire.
    // Cette partie mène à un 'double free' à la fin du main() si le programme est exécuté.

    cout << "\n--- Fin du programme d'essai ---" << endl; 
    // Les destructeurs de A et B seront appelés, entraînant une erreur d'exécution.

    return 0;
}



            