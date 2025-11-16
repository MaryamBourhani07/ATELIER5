#include <iostream>
using namespace std;

//----------------------------------------------------------
// Classe erreur : contient simplement un entier num
//----------------------------------------------------------
class erreur {
public:
    int num;
};

//----------------------------------------------------------
// Classe A : son constructeur lance une exception si n == 1
//----------------------------------------------------------
class A {
public:
    A(int n)
    {
        if (n == 1) {
            erreur er;
            er.num = 999;       // on met 999 dans l'objet erreur
            throw er;           // on lance l'exception
        }
    }
};

//----------------------------------------------------------
// Fonction f()
// Elle essaie de créer A(1) → cela lance une exception
//----------------------------------------------------------
void f()
{
    try {
        A a(1);                 // lance l'exception
    }
    catch (erreur er) {
        cout << "dans f : " << er.num << "\n";  // message attrapé dans f()
    }
}

//----------------------------------------------------------
// Programme principal
//----------------------------------------------------------
int main()
{
    try {
        f();  // on appelle f()
    }
    catch (erreur er) {
        cout << "dans main : " << er.num << "\n";  // si f() ne gère pas, ça arrive ici
    }

    cout << "suite main\n";

    return 0;
}

/*
----------------------------------------------------------
        RÉSULTAT DU PROGRAMME (affichage final)
----------------------------------------------------------

dans f : 999
suite main

Explication :
- f() capture l'exception → "dans f : 999"
- comme l'exception est déjà traitée dans f(), rien n’est renvoyé vers main
- main continue l’exécution → "suite main"

----------------------------------------------------------
*/