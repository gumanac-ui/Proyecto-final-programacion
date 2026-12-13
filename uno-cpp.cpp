#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

//guarda el tipo y el color de las cartas por numeros
enum Color { ROJO, AMARILLO, VERDE, AZUL, NEGRO };
enum Tipo { NUMERO, SALTO, REVERSA, MAS2, COMODIN, MAS4 };

//define la estructura de las cartas atraves de 3 variables de distinto tipo (aunque dos son enumeraciones)
struct Carta {
    Color color;
    Tipo tipo;
    int numero;   
};

//Cambia los numeros dentro del enum y los transforma en variables de tipo string
string nombreColor(Color c) {
    switch (c) {
        case ROJO:     return "Rojo";
        case AMARILLO: return "Amarillo";
        case VERDE:    return "Verde";
        case AZUL:     return "Azul";
        default:       return "Negro";
    }
}

//Pos muestra una carta 
void mostrarCarta(Carta c) {
    cout << "[" << nombreColor(c.color) << " ";
    if (c.tipo == NUMERO) cout << c.numero;
    else if (c.tipo == SALTO) cout << "Salto";
    else if (c.tipo == REVERSA) cout << "Reversa";
    else if (c.tipo == MAS2) cout << "+2";
    else if (c.tipo == COMODIN) cout << "Comodin";
    else cout << "+4";
    cout << "]" << " ";
}

//muestra las cartas de tu mano en un vector
void mostrarMano(vector<Carta> mano) {
  for (int i = 0; i < (int)mano.size(); i++) {
    cout << i + 1 << ". ";
    mostrarCarta(mano[i]);
}
cout<< endl;
}

//verifica que una carta sea de tipo NUMERO
bool esNumero(Carta c){	
return c.tipo == NUMERO;

}

//crea una barajaa
vector<Carta> crearBaraja(){
	vector<Carta> baraja;
	for (int c = 0; c <= 3; c++){
		Color col = (Color)c;
		for (int i = 1; i < 10; i++){
			Carta nueva = {col, NUMERO, i};
			baraja.push_back(nueva);
			baraja.push_back(nueva);
		}
		
        Carta mas2color = {col, MAS2, 0};
        Carta Saltocolor = {col, SALTO, 0};
        Carta reversacolor = {col, REVERSA, 0};
		Carta nueva0 = {col, NUMERO, 0};
		baraja.push_back(nueva0);
		baraja.push_back(mas2color);
		baraja.push_back(mas2color);
		baraja.push_back(reversacolor);
		baraja.push_back(reversacolor);
		baraja.push_back(Saltocolor);
		baraja.push_back(Saltocolor);
	}
	for (int n = 0; n < 4; n++){
		Carta mas4s = {NEGRO, MAS4, 0};
		Carta comodiness = {NEGRO, COMODIN, 0};
		baraja.push_back(mas4s);
		baraja.push_back(comodiness);
	}
	return baraja;
}

//se baraja la baraja ._.
void barajar(vector<Carta> & baraja){
	for(int i = (int)baraja.size() - 1; i > 0; i--){
		int j = rand() % (i + 1);
		Carta cambio = baraja[i];
		baraja[i] = baraja[j];
		baraja[j] = cambio;
		
	}
}
int main() {
	srand(time(0));
    Carta rojo7 = {ROJO, NUMERO, 7};
    Carta verdereversa = {VERDE, REVERSA, 0};
    Carta mas4a = {NEGRO, MAS4, 0};
    vector<Carta> mano;
    mano.push_back(rojo7);
    mano.push_back(verdereversa);
    mano.push_back(mas4a);
    mostrarMano(mano);
    cout << "Es numero: " << esNumero(rojo7) << endl;
	cout << "Es numero: " << esNumero(verdereversa) << endl;  
	vector<Carta> baraja = crearBaraja();
    cout << "Total de cartas: " << baraja.size() << endl;
    barajar(baraja);
    vector<Carta> prueba;
    for (int i = 0; i < 7; i++) {
        prueba.push_back(baraja[i]);
    }
mostrarMano(prueba);
return 0;
}