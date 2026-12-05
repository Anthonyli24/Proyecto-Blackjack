#pragma once

#include"NodoM.h"

class ListaMano{ // Clase que representa la lista de cartas de un jugador generico, la cual es utilizada por las clases Jugador y Crupier
private:
	NodoM* primero;
public:
	ListaMano(); // Constructor

	virtual~ListaMano(); // Destructor

	bool agregarCarta(Mazo*); // Metodo que agrega una carta a la lista, recibe un puntero a un mazo como parametro y devuelve un booleano indicando si se agrego o no
	bool agregarCartaCargada(Carta*); // Metodo que agrega una carta a la lista, recibe un puntero a una carta como parametro y devuelve un booleano indicando si se agrego o no

	void limpiar(); // Metodo que limpia la lista, eliminando todos los nodos de la misma

	int getPuntos(); // Metodo que calcula y devuelve la cantidad de puntos de la mano del jugador, recorriendo la lista y sumando los puntos de cada carta

	bool buscarAs(); // Metodo que busca un As en la lista, recorriendo la misma y verificando si alguna carta tiene valor 1

	string ImprimirMano(); // Metodo que imprime la mano del jugador, recorriendo la lista y llamando al metodo imprimir_Carta de cada carta

	void voltearcarta(bool); // Metodo que voltea la segunda carta de la mano del dealer

	// Metodos relacionados con guardar y cargar la mano del jugador en archivos
	void guardarMano(ofstream&); 
	void cargarMano(ifstream&); 
	
	void eliminarTercera(); // Metodo que elimina la tercera carta de la mano del jugador, si es que existe
};