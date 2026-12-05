#include "Mazo.h"

// Constructor de la clase Mazo, inicializa el arreglo de punteros a cartas y el contador de cartas
Mazo::Mazo(){
	can = 0;
	tam = 52;
	VecCartas = new Carta * [tam];
	for (int i = 0; i < tam; i++) {
		VecCartas[i] = nullptr;
	}
}

// Destructor de la clase Mazo, recorre el arreglo de punteros a cartas y elimina cada carta
Mazo::~Mazo(){
	for (int i = 0; i < can; i++) {
		delete VecCartas[i];
	}
	delete[] VecCartas;
}

// Metodo que inicializa el mazo, creando un arreglo de punteros a cartas y llenandolo con todas las cartas posibles
void Mazo::inicializar() {
	if (can < tam) {
		for (int type = 1; type <= 4; type++) {
			for (int num = 1; num <= 13; num++) {
				VecCartas[can] = new Carta(num, type, 0, false);
				can++;
			}
		}
	}
}

// Metodo que muestra el mazo, recorriendo el arreglo de punteros a cartas y llamando al metodo imprimir_Carta de cada carta
void Mazo::mostrarMazo() {
	int mostradas = 0;
	for (int inicio = 0; inicio < tam; inicio += 13) {
		for (int f = 0; f < 5; f++) {
			for (int i = inicio; i < inicio + 13 && i < tam; i++) {
				if (VecCartas[i] != nullptr) {
					cout << VecCartas[i]->fila(f) << " ";
					if (f == 0) { mostradas++; }
				}
			}
			cout << "\n";
		}
	}
	cout << "Cartas en el mazo: " << mostradas << "\n";
}

// Metodo que elimina una carta del mazo, recibiendo un entero que indica la posicion de la carta y eliminando el puntero a la carta correspondiente
void Mazo::eliminar(int i){
	if (i >= 0 && i < this->can) {
		delete this->VecCartas[i];
		for (int j = i; j < this->can; j++)	{
			this->VecCartas[j] = this->VecCartas[j + 1];
		}
		this->can--;
	}
}

// Metodo que obtiene una carta del mazo, recibiendo un entero que indica la posicion de la carta y devolviendo el puntero a la carta correspondiente
Carta* Mazo::getCarta(int i) {
	if (i > can) {
		return nullptr;
	}
	return *(VecCartas + i);
}

// Metodo que baraja el mazo, recorriendo el arreglo de punteros a cartas y cambiando aleatoriamente la posicion de cada carta
void Mazo::barajar(){
	static mt19937 generador(random_device{}());
	shuffle(&VecCartas[0], &VecCartas[52], generador);
}

// Metodo que toma una carta del mazo, eliminando la ultima carta del arreglo de punteros a cartas y devolviendo el puntero a la carta correspondiente
Carta* Mazo::tomarCarta(){
	Carta* aux = nullptr;
	for (int i = 51; i >= 0; i--){
		if (VecCartas[i] != nullptr) {
			aux = VecCartas[i];
			VecCartas[i] = nullptr;
			i = -2;
		}
	}
	return aux;
}