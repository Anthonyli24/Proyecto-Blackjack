#pragma once

#include"ListaJugadores.h"
#include"Utilidades.h"

class Juego{ // Clase que representa el juego de blackjack, la cual es utilizada por el main para iniciar el juego
private:
	ListaJugadores* lista; // Lista de jugadores que participan en el juego
	Mazo* baraja; // Mazo de cartas que se utiliza en el juego

	void mostrarMesa(Crupier*, Jugador*); // Metodo que muestra la mesa de juego, recibe un puntero al crupier y un puntero al jugador como parametros y muestra la mano del crupier y del jugador en la consola
	bool turnoJugador(Jugador*, Crupier*); // Metodo que realiza el turno de un jugador, recibe un puntero al jugador y un puntero al crupier como parametros y devuelve un booleano indicando sobrepaso 21 puntos
	void turnoCasa(Crupier*); // Metodo que realiza el turno de la casa, recibe un puntero al crupier como parametro y realiza las acciones correspondientes al turno de la casa
	void mostrarResultados(Crupier*); // Metodo que muestra los resultados de la ronda, recibe un puntero al crupier como parametro y muestra los resultados de cada jugador en la consola
	void jugarRonda(); // Metodo que realiza una ronda completa del juego, incluyendo el turno de cada jugador y el turno de la casa
	void nuevaBaraja(); // Metodo que crea una nueva baraja de cartas, inicializa el mazo y lo baraja
public:
	Juego(); // Constructor que inicializa la lista de jugadores y el mazo de cartas

	virtual ~Juego(); // Destructor

	void Jugar(); // Metodo que inicia el juego, muestra el menu principal y permite al usuario seleccionar las opciones disponibles

	bool Perder(JugadorGenerico*); // Metodo que verifica si un jugador pierde, recibe un puntero a un jugador generico como parametro y devuelve un booleano indicando si el jugador perdio o no
	string ganar(JugadorGenerico*, JugadorGenerico*); // Metodo que verifica si un jugador gana, recibe dos punteros a jugadores genericos como parametros y devuelve un string indicando el resultado del juego
};