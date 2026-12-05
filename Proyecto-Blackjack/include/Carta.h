#pragma once

#include"Utilidades.h"

class Carta{ // Clase que representa una carta del mazo, la cual es utilizada por las clases Mazo, Jugador y Crupier
private:
	int valor;
	int palo;
	int puntos;
	bool bocaAbajo;
public:
	// Constructor
	Carta();
	Carta(int, int, int, bool);

	virtual ~Carta(); // Destructor

	// Getters
	int getValor();
	int getPalo();
	int getPuntos();
	bool getBocaAbajo();

	// Setters
	void setBocaAbajo(bool);

	string fila(int); // Metodo para obtener la fila de la carta, recibe un entero que indica la fila a obtener y devuelve un string con la fila correspondiente

	void voltear(bool); // Metodo para voltear la carta, recibe un booleano que indica si la carta debe estar boca arriba o boca abajo

	static Carta* cargarCarta(string, string, string, bool); // Metodo para cargar una carta desde un archivo de texto, recibe los atributos de la carta como strings y devuelve un puntero a la carta correspondiente
};