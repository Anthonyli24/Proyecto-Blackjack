#include "NodoM.h"

NodoM::NodoM(Carta* car, NodoM* sig) :carta(car), siguiente(sig){} // Constructor de la clase NodoM, inicializa los atributos carta y siguiente

// Destructor de la clase NodoM, elimina la carta si no es nula
NodoM::~NodoM(){
	if (carta != nullptr) {
		delete carta;
	}
}

// Getters
Carta* NodoM::getCarta(){return carta;}
NodoM* NodoM::getSiguiente(){return siguiente;}

// Setters
void NodoM::setCarta(Carta* c){carta = c;}
void NodoM::setSiguiente(NodoM* n){siguiente = n;}