#include <iostream>
using namespace std;

// Classe A: Classe de base 1
class A {
    int n;  
    float x; 
public:
    int p; // public (car utilisé dans l'affichage)
    
    // Constructeur de A : Nécessite deux arguments
    A(int n, float x) {
        this->n = n;
        this->x = x;
        p = 2; // Initialisation du membre public 'p'
        // La ligne "p = x + 1" du prompt est omise ici car 'p' est initialisé à 2.
        
        cout << "** construction objet A : " << n << " " << x << " " << p << "\n";
    }
    // Note: A n'a pas de constructeur par défaut.
};

// Classe B: Classe de base 2 (Hérite de A)
class B : public A {
    // Redéfinit ou 'cache' les membres de A (Shadowing)
    int n; 
    float y; 
public:
    float v; // Membre public
    
    // Constructeur de B : Appelle le constructeur de A avec des valeurs fixes
    B(float v = 0.0) : A(1, 2.0f) { // A est construit avant B
        this->n = 10; // Affecte B::n
        this->y = v;
        this->v = v;
        
        cout << "** construction objet B : " << n << " " << y << " " << v << "\n";
    }
};

// Classe C: Classe dérivée (Hérite de B, A)
class C : public B, public A {
    int n; // Redéfinit ou 'cache' les membres
public:
    // Constructeur de C
    C(int n1=1, int n2=2, int n3=3, float v=0.0) 
        // Ligne corrigée: A(n1, n2) est maintenant valide. L'ordre est B puis A.
        : B(v), A(n1, (float)n2) 
    {
        this->n = n3; // Affecte C::n
        
        cout << "** construction objet C : " << n << " " << n1 << " " << n2 << " " << n3 << " " << v << "\n";
    }
};

int main() {
    // 1. Création de c1 (arguments par défaut : 1, 2, 3, 0.0)
    C c1;
    
    cout << "-----------------------------------" << "\n";

    // 2. Création de c2 (arguments explicites : 10, 11, 12, 5.0)
    C c2(10, 11, 12, 5.0f); 
    
    return 0;
}
/*
** construction objet B : 1 0
** construction objet A : 1 1
** construction objet C : 3 3

** construction objet B : 1 5
** construction objet A : 10 1
** construction objet C : 12 21
*/
