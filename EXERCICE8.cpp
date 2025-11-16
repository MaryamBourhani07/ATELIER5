#include <iostream>
#include <exception>
using namespace std;

//  Stack
class StackException : public exception {
    const char* msg;
public:
    StackException(const char* m) : msg(m) {}
    const char* what() const noexcept { return msg; }
};

class Stack {
private:
    int* tab;  
    int size;  
    int top;   

public:
    // constructeur
    Stack(int n = 20) {
        if (n <= 0) throw StackException("Taille invalide");
        size = n;
        tab = new int[size];
        top = -1;
    }

    // destructeur
    ~Stack() {
        delete[] tab;
    }

    // interdiction de la copie
    Stack(const Stack& p) = delete;
    Stack& operator=(const Stack& p) = delete;

    // p << n  (inserer)
    Stack& operator<<(int n) {
        if (top >= size - 1)
            throw StackException("Pile pleine");
        tab[++top] = n;
        return *this;
    }

    // t >> p  (retirer)
    friend int& operator>>(int& t, Stack& p) {
        if (p.top < 0)
            throw StackException("Pile vide");
        t = p.tab[p.top--];
        return t;
    }

    // +p  (1 si non vide, 0 sinon)
    friend int operator+(Stack& p) {
        return (p.top >= 0) ? 1 : 0;
    }

    // ++p  (pré-incrémentation)
    int operator++() {
        if (top >= size - 1) return 0;
        tab[++top] = 1;
        return 1;
    }

    // p++  (post-incrémentation)
    int operator++(int) {
        int old = (top >= 0) ? 1 : 0;
        if (top >= size - 1) return 0;
        tab[++top] = 1;
        return old;
    }

    // affichage
    void afficher() const {
        cout << "[ ";
        for (int i = 0; i <= top; i++)
            cout << tab[i] << " ";
        cout << "]";
    }
};

// ---------------------------
//          MAIN
// ---------------------------
int main() {
    try {
        Stack p(5);

        p << 10 << 20 << 30;
        cout << "Pile : "; p.afficher(); cout << "\n";

        int x = 0;
        x >> p;   // retire 30
        cout << "x = " << x << "\n";

        cout << "+p = " << +p << "\n";

        ++p;   // ajoute 1
        p++;   // ajoute 1 aussi
        cout << "Pile après ++p et p++ : ";
        p.afficher();
        cout << "\n";

        // Cette insertion va provoquer "Pile pleine"
        p << 50 << 60;

    }
    catch (StackException& e) {
        cout << "Erreur : " << e.what() << "\n";
    }

    return 0;
}

/*
----------------------------
   EXECUTION EXPECTÉE
----------------------------
Pile : [ 10 20 30 ]
x = 30
+p = 1
Pile après ++p et p++ : [ 10 20 1 1 ]
Erreur : Pile pleine
*/