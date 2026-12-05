#pragma once

#include"NodoJ.h"

class ListaJugadores{ // Clase que representa la lista de jugadores genericos, la cual es utilizada por las clases Jugador y Crupier
private:
	NodoJ* primero;
public:
	ListaJugadores(); // Constructor que inicializa la lista de jugadores

	virtual~ListaJugadores(); // Destructor

	NodoJ* getPrimero(); // Metodo que devuelve un puntero al primer nodo de la lista

	bool ingresarJugador(JugadorGenerico*); // Metodo que ingresa un jugador a la lista, recibe un puntero a un jugador generico como parametro y devuelve un booleano indicando si se ingreso correctamente o no

	bool EliminarJugador(string); // Metodo que elimina un jugador de la lista, recibe un string con el nombre del jugador a eliminar y devuelve un booleano indicando si se elimino correctamente o no

	string mostrarPersonas(); // Metodo que muestra todos los jugadores de la lista

	Jugador* RetornaJugador(int); // Metodo que retorna un puntero a un jugador de la lista, recibe un entero con la posicion del jugador en la lista y devuelve un puntero al jugador correspondiente

	bool NombreRepetido(JugadorGenerico*); // Metodo que verifica si el nombre de un jugador ya existe en la lista

	// Metodos para verificar si la lista esta vacia y para vaciar la lista
	bool ListaVacia();
	void VaciarLista();

	// Metodos relacionados con archivos
	void guardarLista();
	void cargarLista();

	// Metodos relacionados con cargar y guardar la mano de los jugadores
	void guardarManoJugadores();
	void CargarManoJugadores();
	
	int cantidadJugadores(); // Metodo que devuelve la cantidad de jugadores en la lista

	Crupier* RetornaDealer(string); // Metodo que retorna un puntero a un crupier de la lista, recibe un string con el nombre del crupier y devuelve un puntero al crupier correspondiente
};