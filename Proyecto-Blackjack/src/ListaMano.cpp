#include "ListaMano.h"

ListaMano::ListaMano(){primero = nullptr;} // Constructor de la clase ListaMano, inicializa el puntero primero en nullptr

// Destructor de la clase ListaMano, recorre la lista y elimina cada nodo
ListaMano::~ListaMano(){
	NodoM* aux = primero;
	while (aux != nullptr) {
		primero = primero->getSiguiente();
		delete aux;
		aux = primero;
	}
}

// Metodo que agrega una carta al final de la lista
bool ListaMano::agregarCarta(Mazo* m){
	NodoM* aux = primero;
	if (primero == nullptr) {
		primero = new NodoM(m->tomarCarta(), nullptr);
	}
	else {
		while (aux->getSiguiente() != nullptr) {
			aux = aux->getSiguiente();
		}
		aux->setSiguiente(new NodoM(m->tomarCarta(), nullptr));
	}
	return false;
}

// Metodo que agrega una carta cargada a la lista
bool ListaMano::agregarCartaCargada(Carta* m){
	NodoM* aux = primero;
	if (primero == nullptr) {
		primero = new NodoM(m, nullptr);
	}
	else {
		while (aux->getSiguiente() != nullptr) {
			aux = aux->getSiguiente();
		}
		aux->setSiguiente(new NodoM(m, nullptr));
		return true;
	}
	return false;
}

// Metodo que limpia la lista, eliminando todos los nodos de la misma
void ListaMano::limpiar(){
	NodoM* aux = primero;
	while (aux != nullptr) {
		primero = aux->getSiguiente();
		delete aux;
		aux = primero;
	}
}

// Metodo que elimina la tercera carta de la mano del jugador, si es que existe
int ListaMano::getPuntos(){
	int punt = 0;
	NodoM* aux = primero;
	while (aux != nullptr) {
		punt = aux->getCarta()->getPuntos() + punt;
		aux = aux->getSiguiente();
	}
	if (buscarAs() == true && (punt + 10) <= 21) {
		punt = punt + 10;
	}
	return punt;
}

// Metodo que busca un As en la lista, recorriendo la misma y verificando si alguna carta tiene valor 1
bool ListaMano::buscarAs() {
	NodoM* aux = primero;
	while (aux != NULL)
	{
		if (aux->getCarta()->getValor() == 1)
		{
			return true;
			break;
		}
		aux = aux->getSiguiente();
	}
	return false;
}

// Metodo que imprime la mano del jugador, recorriendo la lista y llamando al metodo imprimir_Carta de cada carta
string ListaMano::ImprimirMano(){
	stringstream s;
	for (int fila = 0; fila < 5; fila++) {
		s << "  ";
		NodoM* aux = primero;
		while (aux != nullptr) {
			s << aux->getCarta()->fila(fila) << " ";
			aux = aux->getSiguiente();
		}
		s << "\n";
	}
	return s.str();
}

// Metodo que voltea la segunda carta de la mano del dealer
void ListaMano::voltearcarta(bool BoA) {
	NodoM* aux = primero->getSiguiente();
	aux->getCarta()->setBocaAbajo(BoA);
}

// Metodos relacionados con guardar y cargar la mano del jugador en archivos
void ListaMano::guardarMano(ofstream& file){
	NodoM* aux = primero;
	while (aux != nullptr) {
		file << aux->getCarta()->getValor() << "|";
		file << aux->getCarta()->getPalo() << "|";
		file << aux->getCarta()->getPuntos() << "|";
		file << aux->getCarta()->getBocaAbajo() << "\n";
		aux = aux->getSiguiente();
	}
}

void ListaMano::cargarMano(ifstream& file){
	Carta* aux = nullptr;
	Carta* aux2 = nullptr;

	string Memoria;
	string valor1;
	string palo1;
	string puntos1;

	bool bocaabajo1;

	while (getline(file, Memoria)) {
		istringstream line{ Memoria };
		getline(line, valor1, '|');
		getline(line, palo1, '|');
		getline(line, puntos1, '|');
		line >> bocaabajo1;
		aux2 = aux->cargarCarta(valor1, palo1, puntos1, bocaabajo1);
		aux2->setBocaAbajo(false);
		agregarCartaCargada(aux2);
	}
}