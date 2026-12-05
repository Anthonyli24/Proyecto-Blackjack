#include "NodoJ.h"

NodoJ::NodoJ(JugadorGenerico* jug, NodoJ* sig) :jugador(jug), siguiente(sig){} // Constructor de la clase NodoJ, inicializa los atributos jugador y siguiente

// Destructor de la clase NodoJ, elimina el jugador generico si no es nulo
NodoJ::~NodoJ(){
	if (jugador != nullptr) {
		delete jugador;
	}
}

// Getters
JugadorGenerico* NodoJ::getJugador(){return jugador;}
NodoJ* NodoJ::getSiguiente(){return siguiente;}

// Setters
void NodoJ::setJugador(JugadorGenerico* j){jugador = j;}
void NodoJ::setSiguiente(NodoJ* n){siguiente = n;}