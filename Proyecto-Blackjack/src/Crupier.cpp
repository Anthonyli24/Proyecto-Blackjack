#include "Crupier.h"

// Constructor de la clase Crupier, inicializa el nombre y la mano del crupier
Crupier::Crupier(string nom) :JugadorGenerico(nom){
	mano = new ListaMano();
}

Crupier::~Crupier(){} // Destructor de la clase Crupier

// Getters
string Crupier::getNombre(){return nombre;}
ListaMano* Crupier::getMano(){return mano;}

// Metodos de la clase Crupier para verificar si se pasa de 21 puntos
bool Crupier::SePasa(JugadorGenerico* n){
	if (n->getMano()->getPuntos() > 21) {
		return true;
	}
	return false;
}

// Metodos de la clase Crupier para imprimir la informacion del crupier
string Crupier::toString(){
	stringstream s;
	s << "Dealer:" << nombre << endl;
	return s.str();
}

// Metodos de la clase Crupier relacionados con archivos
void Crupier::guardarJugadores(ofstream& file){file << nombre << '\n';}

// Metodo estatico de la clase Crupier para cargar un crupier desde un archivo de texto
Crupier* Crupier::CargarDealer(string file){return new Crupier(file);}