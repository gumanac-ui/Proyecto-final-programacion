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

void robarCartas(vector<Carta>& baraja, vector<Carta>& mano, int n){
	if (n == 0 || baraja.empty()){
		return;
	}else{
		mano.push_back(baraja.back());
		baraja.pop_back();
		robarCartas(baraja, mano, n - 1);
	}
}

void repartir(vector<Carta>& baraja, vector<vector<Carta> >& manos){
	for(int m = 0; m < (int)manos.size(); m++){
		robarCartas(baraja, manos[m], 2); 
	}
	
}
//evalua si la jugada es valida con un valor booleano
bool esJugadaValida(Carta c, Carta mesa, Color colorActual){
	if (c.color == colorActual) return true;
	if (c.color == NEGRO) return true;
	if ((esNumero(c)) && (esNumero(mesa))  && (c.numero == mesa.numero) ) return true;
	if ((!esNumero(c)) && (!esNumero(mesa)) && (c.tipo == mesa.tipo) ) return true;
	return false;
}

int leerOpcion(int minimo, int maximo){
	int o;
	cin >> o;
	while(cin.fail() || o < minimo || o > maximo){
		cin.clear();
		cin.ignore(1000, '\n');
		cout<<"Jugada invalida Intente ingresar una nueva: ";
		cin >> o;
	}
	return o;
}

void turno(vector<Carta>& baraja, vector<Carta>& descarte, vector<Carta>& mano, Color& colorActual){
	cout<<"carta en la mesa: ";
	mostrarCarta(descarte.back());
	cout<<"Color actual: "<<nombreColor(colorActual)<<endl;
	mostrarMano(mano);
	bool terminado = false;
	while (!terminado){
	int opci = leerOpcion(0, (int)mano.size());
	if(opci == 0){
	cout<<mano.size()<<endl;
	robarCartas(baraja, mano, 1);
	cout<<mano.size()<<endl;
	if(esJugadaValida(mano.back(), descarte.back(), colorActual)){
		descarte.push_back(mano.back());
		mano.pop_back();
		colorActual = descarte.back().color;
		terminado = true;
	}
	terminado = true;
	}else{
		int posi = opci -1;
		if(esJugadaValida(mano[posi], descarte.back(), colorActual)){
			descarte.push_back(mano[posi]);
			mano.erase(mano.begin() + posi);
			colorActual = descarte.back().color;
			terminado = true;
		}else {
			cout<<"Esa carta no se puede jugar"<<endl;
			terminado = false;
		}
	}
}
}

int main() {
	srand(time(0));
	int jugador = 0;
	int direccion = 1;
	bool hayGanador = false;
	Color colorActual;
	vector<Carta> baraja = crearBaraja();
    cout << "Total de cartas: " << baraja.size() << endl;
    barajar(baraja);
    vector<vector<Carta>> manos(3);
    repartir(baraja, manos);

    cout<<baraja.size()<<endl;
    
    vector<Carta> descarte;
    robarCartas(baraja, descarte, 1);
    while (!(esNumero(descarte.back()))){
    	robarCartas(baraja, descarte, 1);
	}
    colorActual = descarte.back().color;
    mostrarCarta(descarte.back());
    cout<<baraja.size()<<endl;
    
    
    while (!hayGanador) {
    cout << "Turno del jugador " << jugador + 1 << endl;
    turno(baraja, descarte, manos[jugador], colorActual);
    if (manos[jugador].empty()) {
        hayGanador = true;
    } else {
        jugador = (jugador + direccion + 3) % 3;
    }
}
	cout << "Gana el jugador " << jugador + 1 << endl;

return 0;
}