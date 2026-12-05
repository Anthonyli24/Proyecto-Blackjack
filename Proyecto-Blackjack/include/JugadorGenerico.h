#pragma once

#include"ListaMano.h"
#include"Mazo.h"

class JugadorGenerico{ // Clase abstracta que representa a un jugador generico del juego, de la cual heredan las clases Jugador y Crupier
protected:
	string nombre;
	ListaMano* mano;
public:
	JugadorGenerico(string); // Constructor que recibe el nombre del jugador generico como parametro

	virtual ~JugadorGenerico(); // Destructor

	// Getters	
	virtual string getNombre() = 0;	
	virtual ListaMano* getMano() = 0; 

	virtual bool SePasa(JugadorGenerico*) = 0; // Metodo virtual puro que verifica si el jugador generico se pasa de 21 puntos, recibe un puntero como parametro y devuelve un booleano indicando si se paso o no

	virtual string toString() = 0; // Metodo virtual puro que devuelve un string con la informacion del jugador generico, incluyendo su nombre y su mano

	virtual void guardarJugadores(ofstream&) = 0; 	// Metodo relacionado con archivos
};