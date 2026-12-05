#pragma once

#include"JugadorGenerico.h"
#include"Jugador.h"
#include"Crupier.h"

class NodoJ{ // Clase que representa un nodo de la lista de jugadores genericos, la cual es utilizada por la clase ListaJugadores
private:
	JugadorGenerico* jugador;
	NodoJ* siguiente;
public:
	NodoJ(JugadorGenerico*, NodoJ*); // Constructor

	virtual~NodoJ(); // Destructor

	// Getters
	JugadorGenerico* getJugador();
	NodoJ* getSiguiente();
	
	// Setters
	void setJugador(JugadorGenerico*);
	void setSiguiente(NodoJ*);
};