#pragma once

#include"Mazo.h"
	
class NodoM{ // Clase que representa un nodo de la lista de cartas de un jugador generico, la cual es utilizada por las clases Jugador y Crupier
private:
	Carta* carta;
	NodoM* siguiente;
public:
	NodoM(Carta*, NodoM*); // Constructor

	virtual~NodoM(); // Destructor

	// Getters
	Carta* getCarta();
	NodoM* getSiguiente();

	// Setters
	void setCarta(Carta*);
	void setSiguiente(NodoM*);
};