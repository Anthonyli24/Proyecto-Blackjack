#include "JugadorGenerico.h"

// Constructor de la clase JugadorGenerico, inicializa el nombre del jugador y crea una nueva mano
JugadorGenerico::JugadorGenerico(string nom) : nombre(nom){ mano = new ListaMano(); }

// Destructor de la clase JugadorGenerico, elimina la mano del jugador si no es nula
JugadorGenerico::~JugadorGenerico(){
	if (mano != nullptr) { delete mano; }
}