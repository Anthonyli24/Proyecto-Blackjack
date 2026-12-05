#pragma once

#include"Carta.h"

class Mazo{ // Clase que representa el mazo de cartas del juego, la cual es utilizada por las clases Jugador y Crupier
private:
	Carta** VecCartas;
	int can;
	int tam;
public:
	Mazo(); // Constructor

	virtual ~Mazo(); // Destructor

	void inicializar(); // Metodo que inicializa el mazo, creando un arreglo de punteros a cartas y llenandolo con todas las cartas posibles

	void mostrarMazo(); // Metodo que muestra el mazo, recorriendo el arreglo de punteros a cartas y llamando al metodo imprimir_Carta de cada carta

	void eliminar(int); // Metodo que elimina una carta del mazo, recibiendo un entero que indica la posicion de la carta y eliminando el puntero a la carta correspondiente

	Carta* getCarta(int); // Metodo que obtiene una carta del mazo, recibiendo un entero que indica la posicion de la carta y devolviendo el puntero a la carta correspondiente

	void barajar(); // Metodo que baraja el mazo, recorriendo el arreglo de punteros a cartas y cambiando aleatoriamente la posicion de cada carta

	Carta* tomarCarta(); // Metodo que toma una carta del mazo, eliminando la ultima carta del arreglo de punteros a cartas y devolviendo el puntero a la carta correspondiente
};