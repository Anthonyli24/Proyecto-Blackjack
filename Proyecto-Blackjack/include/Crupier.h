#pragma once

#include"JugadorGenerico.h"

class Crupier :public JugadorGenerico{ // Clase que representa al crupier del juego hereda de la clase JugadorGenerico
public:
	Crupier(string); // Constructor que recibe el nombre del crupier como parametro
	
	virtual ~Crupier(); // Destructor

	Carta* volteaSegunda(); // Metodo que voltea la segunda carta del crupier

	// Getters
	virtual string getNombre();	
	virtual ListaMano* getMano();
	
	virtual bool SePasa(JugadorGenerico*); // Metodo que verifica si el crupier se pasa de 21 puntos, recibe un puntero a un jugador generico como parametro y devuelve un booleano indicando si se paso o no

	virtual string toString(); // Metodo que devuelve un string con la informacion del crupier, incluyendo su nombre y su mano

    // Metodos relacionados con archivos
	virtual void guardarJugadores(ofstream&);
	static Crupier* CargarDealer(string);
};