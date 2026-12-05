#pragma once

#include"JugadorGenerico.h"

class Jugador :public JugadorGenerico{ // Clase que representa a un jugador del juego hereda de la clase JugadorGenerico
public:
	Jugador(string); // Constructor que recibe el nombre del jugador como parametro

	virtual ~Jugador(); // Destructor

	// Getters
	virtual string getNombre();
	virtual ListaMano* getMano();

	virtual bool SePasa(JugadorGenerico*); // Metodo que verifica si el jugador se pasa de 21 puntos, recibe un puntero a un jugador generico como parametro y devuelve un booleano indicando si se paso o no

	virtual string toString(); // Metodo que devuelve un string con la informacion del jugador, incluyendo su nombre y su mano

    // Metodos relacionados con archivos
	virtual void guardarJugadores(ofstream&);
	static Jugador* CargarJugador(string);
};