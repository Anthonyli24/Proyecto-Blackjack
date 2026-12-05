#include "Jugador.h"

Jugador::Jugador(string nom) : JugadorGenerico(nom){mano = new ListaMano();} // Constructor de la clase Jugador, inicializa el nombre y la mano del jugador

Jugador::~Jugador(){} // Destructor de la clase Jugador

// Getters
string Jugador::getNombre(){return nombre;}
ListaMano* Jugador::getMano(){return mano;}

// Metodo que permite al jugador pedir una carta del mazo, recibe un puntero al mazo como parametro y devuelve un puntero a la carta pedida
bool Jugador::SePasa(JugadorGenerico* n){
	if (n->getMano()->getPuntos() > 21) {
		return true;
	}
	return false;
}

// Metodo que devuelve un string con la informacion del jugador, incluyendo su nombre y su mano
string Jugador::toString(){
	stringstream s;
	s << "Jugador:" << nombre << endl;
	return s.str();
}

void Jugador::guardarJugadores(ofstream& file){file << nombre << '\n';} // Metodo que guarda el nombre del jugador en un archivo de texto

Jugador* Jugador::CargarJugador(string file){return new Jugador(file);} // Metodo estatico que carga un jugador desde un archivo de texto