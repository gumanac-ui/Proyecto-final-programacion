#include <iostream>
#include <string>
using namespace std;

enum Color { ROJO, AMARILLO, VERDE, AZUL, NEGRO };
enum Tipo { NUMERO, SALTO, REVERSA, MAS2, COMODIN, MAS4 };

struct Carta {
    Color color;
    Tipo tipo;
    int numero;   
};

string nombreColor(Color c) {
    switch (c) {
        case ROJO:     return "Rojo";
        case AMARILLO: return "Amarillo";
        case VERDE:    return "Verde";
        case AZUL:     return "Azul";
        default:       return "Negro";
    }
}

void mostrarCarta(Carta c) {
    cout << "[" << nombreColor(c.color) << " ";
    if (c.tipo == NUMERO) cout << c.numero;
    else if (c.tipo == SALTO) cout << "Salto";
    else if (c.tipo == REVERSA) cout << "Reversa";
    else if (c.tipo == MAS2) cout << "+2";
    else if (c.tipo == COMODIN) cout << "Comodin";
    else cout << "+4";
    cout << "]" << endl;
}

int main() {
    Carta rojo7 = {ROJO, NUMERO, 7};
    Carta b = {VERDE, REVERSA, 0};
    Carta a = {NEGRO, MAS4, 0};
    mostrarCarta(rojo7);
    mostrarCarta(b);
    mostrarCarta(a);
    return 0;
}