#include <iostream>
#include <set>
#include <vector>
#include <list>
using namespace std;

// ========================================================
//  Fonction générique de recherche avec itérateurs (TEMPLATE)
//  -> Marche pour set, vector, list, tableau classique, ...
// ========================================================
template <typename It, typename T>
bool rechercher(It debut, It fin, T valeur)
{
    for(It it = debut; it != fin; it++)
    {
        if(*it == valeur)
            return true;
    }
    return false;
}

int main()
{
    // ========================================================
    // 1) Création d’un set<int> rempli de 1 à 100
    // ========================================================
    set<int> s;
    for(int i = 1; i <= 100; i++)
        s.insert(i);

    cout << "Recherche 50 dans le set : "
         << (rechercher(s.begin(), s.end(), 50) ? "Trouve" : "Non trouve")
         << endl;



    // ========================================================
    // 2) Exemple avec une LISTE d’entiers
    // ========================================================
    list<int> lst = { 3, 8, 14, 20 };

    cout << "Recherche 14 dans la liste : "
         << (rechercher(lst.begin(), lst.end(), 14) ? "Trouve" : "Non trouve")
         << endl;



    // ========================================================
    // 3) Exemple avec un VECTEUR
    // ========================================================
    vector<int> v = { 10, 20, 30, 40 };

    cout << "Recherche 33 dans le vecteur : "
         << (rechercher(v.begin(), v.end(), 33) ? "Trouve" : "Non trouve")
         << endl;



    // ========================================================
    // 4) Exemple avec un TABLEAU classique
    // ========================================================
    float tab[] = { 1.2, 5.4, 9.9 };
    int taille = 3;

    cout << "Recherche 5.4 dans le tableau : "
         << (rechercher(tab, tab + taille, 5.4f) ? "Trouve" : "Non trouve")
         << endl;



    return 0;
}