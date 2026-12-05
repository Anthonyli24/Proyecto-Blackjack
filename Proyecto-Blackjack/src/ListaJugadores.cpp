#include "ListaJugadores.h"

ListaJugadores::ListaJugadores(){primero = nullptr;} // Constructor de la clase ListaJugadores, inicializa el puntero al primer nodo como nullptr

// Destructor de la clase ListaJugadores, recorre la lista y elimina cada nodo
ListaJugadores::~ListaJugadores(){
	NodoJ* aux = primero;
	while (aux != nullptr) {
		primero = aux->getSiguiente();
		delete aux;
		aux = primero;
	}
}

NodoJ* ListaJugadores::getPrimero(){return primero;} // Metodo que devuelve un puntero al primer nodo de la lista

// Metodo que ingresa un jugador a la lista
bool ListaJugadores::ingresarJugador(JugadorGenerico* n) {
	NodoJ* aux = primero;
	// Si la lista esta vacia crea el primer nodo con el jugador y lo mete a la lista
	if (primero == nullptr) {
		primero = new NodoJ(n, nullptr);
		return true;
	}
	// Si la lista no esta vacia recorre la lista hasta el final y agrega el jugador al final de la lista
	if (primero != nullptr) {
		while (aux->getSiguiente() != nullptr) {
			aux = aux->getSiguiente();
		}
		// Verifica si el nombre del jugador ya existe en la lista, si es asi no lo agrega y retorna false, de lo contrario lo agrega y retorna true
		if (NombreRepetido(n) == true) {
			return false;
		}
		else {
			aux->setSiguiente(new NodoJ(n, nullptr));
			return true;
		}
	}
	return false;
}

// Metodo que elimina un jugador de la lista
bool ListaJugadores::EliminarJugador(string nom){
	NodoJ* aux = primero;
	NodoJ* anterior = nullptr;
	// Si es el primero elimina el nodo y el jugador
	if (primero != nullptr && primero->getJugador()->getNombre() == nom) {
		NodoJ* actual = primero;
		primero = actual->getSiguiente();
		delete actual;
		return true;
	}
	// Si no es el primero recorre la lista hasta encontrar una coincidencia, acomoda los enlaces y borra el Nodo deseado
	else {
		while (aux != nullptr && aux->getJugador()->getNombre() != nom) {
			anterior = aux;
			aux = aux->getSiguiente();
		}
		anterior->setSiguiente(aux->getSiguiente());
		delete aux;
		return true;
	}
	return false;
}

// Metodo que muestra las personas del juego
string ListaJugadores::mostrarPersonas(){
	stringstream s;
	NodoJ* aux = primero;
	while (aux != nullptr) {
		s << aux->getJugador()->toString() << endl;
		aux = aux->getSiguiente();
	}
	return s.str();
}

// Metodo que retorna un puntero a un jugador de la lista
Jugador* ListaJugadores::RetornaJugador(int pos){
	NodoJ* aux = primero;
	while (aux != nullptr) {
		for (int i = 0; i <= pos; i++) {
			if (i == pos) {
				return dynamic_cast<Jugador*>(aux->getJugador());
			}
			aux = aux->getSiguiente();
		}
	}
	return nullptr;
}

// Metodo que verifica si el nombre de un jugador ya existe en la lista
bool ListaJugadores::NombreRepetido(JugadorGenerico* n){
	NodoJ* aux = primero;
	while (aux != nullptr) {
		if (n->getNombre() == aux->getJugador()->getNombre()) {
			return true;
		}
		aux = aux->getSiguiente();
	}
	return false;
}

// Metodo que verifica si la lista esta vacia
bool ListaJugadores::ListaVacia(){
	if (primero == nullptr) {
		return true;
	}
	return false;
}

// Metodo que vacia la lista
void ListaJugadores::VaciarLista(){
		NodoJ* tmp;
		while (primero != nullptr) {
			tmp = primero;
			primero = primero->getSiguiente();
			delete tmp;
		}
}

// Metodo que guarda la lista de jugadores en un archivo
void ListaJugadores::guardarLista(){
	ofstream file;
	crearCarpetaPartidas();
	NodoJ* aux = primero;
	file.open("partidas/Jugadores.txt");
	if (file.is_open()) {
		while (aux != nullptr) {
			aux->getJugador()->guardarJugadores(file);
			aux = aux->getSiguiente();
		}
	}
	else {
		cout << "No se abrio el archivo" << endl;
	}
	file.close();
}

// Metodo que carga la lista de jugadores desde un archivo
void ListaJugadores::cargarLista(){
	ifstream file;
	string tipo = "";
	file.open("partidas/Jugadores.txt");
	if (file.is_open()) {
		while (getline(file, tipo, '\n')) {
			if (tipo == "CASA") {
				JugadorGenerico* aux = Crupier::CargarDealer(tipo);
				if (aux->getNombre() != "") {
					ingresarJugador(aux);
				}
			}
			else {
				JugadorGenerico* aux2 = Jugador::CargarJugador(tipo);
				if (aux2->getNombre() != "") {
					ingresarJugador(aux2);
				}
			}
		}
	}
	else {
		cout << "No se abrio el archivo" << endl;
	}
	file.close();
}

// Metodos relacionados con guardar y cargar la mano de los jugadores
void ListaJugadores::guardarManoJugadores() {
	NodoJ* aux = primero;
	ofstream file;
	crearCarpetaPartidas();
	string nombre;
	while (aux != nullptr) {
		nombre = "partidas/Mano" + aux->getJugador()->getNombre() + ".txt";
		file.open(nombre);
		if (!file.is_open()) {
			std::cout << "Error al abrir el archivo...\n";
		}
		aux->getJugador()->getMano()->guardarMano(file);
		aux = aux->getSiguiente();
		file.close();
	}
}

// Metodo que carga la mano de los jugadores desde un archivo
void ListaJugadores::CargarManoJugadores(){
	NodoJ* aux = primero;
	ifstream file;
	string nombre;
	while (aux != nullptr) {
		nombre = "partidas/Mano" + aux->getJugador()->getNombre() + ".txt";
		file.open(nombre, ios::in);
		if (!file.is_open()) {
			std::cout << "Error al abrir el archivo...\n";
		}
		aux->getJugador()->getMano()->cargarMano(file);
		aux = aux->getSiguiente();
		file.close();
	}
}

// Metodo que devuelve la cantidad de jugadores en la lista
int ListaJugadores::cantidadJugadores(){
	NodoJ* aux = primero;
	int cont = 0;
	while (aux != nullptr) {
		cont++;
		aux = aux->getSiguiente();
	}
	return cont;
}

// Metodo que retorna un puntero a un crupier de la lista
Crupier* ListaJugadores::RetornaDealer(string nom){
	NodoJ* aux = primero;
	while (aux != nullptr) {
		if (aux->getJugador()->getNombre() == nom) {
			return dynamic_cast<Crupier*>(aux->getJugador());
		}
		else {
			aux = aux->getSiguiente();
		}
	}
	return nullptr;
}