#include "Juego.h"
#include <iomanip>

// Constructor de la clase Juego, inicializa la lista de jugadores y el mazo de cartas
Juego::Juego(){
	baraja = nullptr;
	lista = new ListaJugadores();
}

// Destructor de la clase Juego, elimina la lista de jugadores y la baraja si no son nulos
Juego::~Juego(){
	if (lista != nullptr) {delete lista;}
	if (baraja != nullptr) {delete baraja;}
}

// Metodo que crea una nueva baraja de cartas, inicializa el mazo y lo baraja
void Juego::nuevaBaraja() {
	if (baraja != nullptr) {delete baraja;}
	baraja = new Mazo();
	baraja->inicializar();
	baraja->barajar();
}

// Metodos relacionados con el juego
void Juego::Jugar() {
	int opx = 0;
	int canJ = 0;
	string nick;

	do {
		system("cls");
		cout << NEGRITA << VERDE;
		cout << "  =============================================\n";
		cout << "  ||   \u2660 \u2665   BIENVENIDO AL BLACKJACK   \u2666 \u2663   ||\n";
		cout << "  =============================================\n\n" << RESET;

		cout << "========================" << endl;
		cout << "[1]Juego Nuevo" << endl;
		cout << "[2]Cargar Partida" << endl;
		cout << "[3]Salir" << endl;
		cout << "========================" << endl;
		cout << "Ingresa una opcion: ";
		if (!(cin >> opx)) {
			opx = 0;
		}
		switch (opx) {
		case 1: {
			lista->VaciarLista();
			nuevaBaraja();
			system("cls");
			cout << "Digite la cantidad de jugadores que van a participar(MAXIMO:7):\n";
			cout << "Unicamente poner numeros del 1 al 7\n";
			if (!(cin >> canJ) || canJ < 1 || canJ > 7) {
				cin.clear();
				cin.ignore(10000, '\n');
				system("cls");
				cout << "*******************ERROR!!*********************" << endl;
				cout << "La cantidad de jugadores debe ser un numero del 1 al 7" << endl;
				system("pause");
				break;
			}
			for (int i = 0; i < canJ; i++) {
				cout << "Digite el nickname del Jugador " << i + 1 << ":";
				cin >> nick;
				JugadorGenerico* J1 = new Jugador(nick);
				if (nick == "CASA" || !lista->ingresarJugador(J1)) {
					cout << "Ese nickname no esta disponible, digite otro" << endl;
					delete J1;
					i--;
					continue;
				}
				for (int c = 0; c < 2; c++) {J1->getMano()->agregarCarta(baraja);}
			}
			JugadorGenerico* dealer = new Crupier("CASA");
			lista->ingresarJugador(dealer);
			for (int i = 0; i < 2; i++) {dealer->getMano()->agregarCarta(baraja);}

			jugarRonda();
			break;
		}
		case 2: {
			system("cls");
			lista->VaciarLista();
			nuevaBaraja();
			cout << "------CARGAR PARTIDA------" << endl;
			cout << "Cargando la partida..." << endl;
			lista->cargarLista();
			lista->CargarManoJugadores();
			if (lista->RetornaDealer("CASA") == nullptr || lista->cantidadJugadores() < 2) {
				cout << "No hay una partida guardada valida" << endl;
				lista->VaciarLista();
				system("pause");
				break;
			}
			jugarRonda();
			break;
		}
		case 3: {
			system("cls");
			cout << " ---Gracias por haber jugado---" << endl;
			cout << " Esperamos que se haya divertido\n\n";
			system("pause");
			break;
		}
		default: {
			system("cls");
			cout << "---No se ha ingresado ninguno de los numeros correspondientes---\n";
			cout << "--------------------Gracias por haber jugado--------------------\n\n";
			opx = 3;
			break;
		}
		}
	} while (opx != 3);
}

// Metodo que muestra la mesa de juego, recibe un puntero al crupier y un puntero al jugador como parametros y muestra la mano del crupier y del jugador en la consola
void Juego::mostrarMesa(Crupier* dealer, Jugador* JA) {
	system("cls");
	cout << NEGRITA << VERDE << "  ==================== BLACKJACK ====================" << RESET << "\n\n";
	cout << NEGRITA << "  " << dealer->getNombre() << RESET << "   Puntaje: ?\n";
	cout << dealer->getMano()->ImprimirMano() << "\n";
	cout << NEGRITA << CIAN << "  Turno de " << JA->getNombre() << RESET
	     << "   Puntaje: " << NEGRITA << JA->getMano()->getPuntos() << RESET << "\n";
	cout << JA->getMano()->ImprimirMano() << "\n";
	cout << "  ---------------------------------------------------\n";
}

// Metodo que realiza el turno de un jugador, recibe un puntero al jugador y un puntero al crupier como parametros y devuelve un booleano indicando sobrepaso 21 puntos
bool Juego::turnoJugador(Jugador* JA, Crupier* dealer) {
	dealer->getMano()->voltearcarta(true);
	while (true) {
		mostrarMesa(dealer, JA);
		if (JA->SePasa(JA)) {
			cout << ROJO << NEGRITA << "  Se ha pasado de 21" << RESET << endl;
			system("pause");
			return true;
		}
		if (JA->getMano()->getPuntos() == 21) {
			cout << VERDE << NEGRITA << "  \u00A121! Su turno termina" << RESET << endl;
			system("pause");
			return true;
		}
		char op;
		cout << "  [D] Deme carta   [P] Pasar   [G] Guardar partida   [S] Salir\n  > ";
		cin >> op;
		op = toupper(op);
		switch (op) {
		case 'D': {
			JA->getMano()->agregarCarta(baraja);
			break;
		}
		case 'P': {
			return true;
		}
		case 'G': {
			system("cls");
			cout << "-------GUARDANDO PARTIDA, PORFAVOR NO APAGUE EL PROGRAMA-------" << endl;
			lista->guardarLista();
			lista->guardarManoJugadores();
			system("pause");
			break;
		}
		case 'S': {
			return false;
		}
		default: {
			cout << "Opcion no valida" << endl;
			system("pause");
			break;
		}
		}
	}
}

// Metodo que realiza el turno de la casa, recibe un puntero al crupier como parametro y realiza las acciones correspondientes al turno de la casa
void Juego::turnoCasa(Crupier* dealer) {
	dealer->getMano()->voltearcarta(false);
	while (dealer->getMano()->getPuntos() < 17) {
		dealer->getMano()->agregarCarta(baraja);
	}
}

// Metodo que muestra los resultados de la ronda, recibe un puntero al crupier como parametro y muestra los resultados de cada jugador en la consola
void Juego::mostrarResultados(Crupier* dealer) {
	system("cls");
	cout << NEGRITA << VERDE << "  ==================== BLACKJACK ====================" << RESET << "\n\n";
	cout << NEGRITA << "  " << dealer->getNombre() << RESET << "   Puntaje: " << NEGRITA << dealer->getMano()->getPuntos() << RESET << "\n";
	cout << dealer->getMano()->ImprimirMano() << "\n";
	if (Perder(dealer)) {
		cout << ROJO << NEGRITA << "  La casa se ha pasado de 21" << RESET << "\n\n";
	}
	cout << NEGRITA << "  ==================== RESULTADOS ====================" << RESET << "\n";
	cout << "  " << left << setw(16) << "Jugador" << setw(9) << "Puntaje" << "Resultado\n";
	cout << "  ---------------------------------------------------\n";
	NodoJ* aux = lista->getPrimero();
	while (aux != nullptr) {
		Jugador* JA = dynamic_cast<Jugador*>(aux->getJugador());
		if (JA != nullptr) {
			string resultado = ganar(JA, dealer);
			string color = AMARILLO;//empate
			if (resultado.rfind("Gana", 0) == 0) {color = VERDE;}
			if (resultado.rfind("Pierde", 0) == 0) {color = ROJO;}
			cout << "  " << left << setw(16) << JA->getNombre() << setw(9) << JA->getMano()->getPuntos()
			     << color << NEGRITA << resultado << RESET << "\n";
		}
		aux = aux->getSiguiente();
	}
	cout << "  ===================================================\n\n";
	cout << "  ----GRACIAS POR JUGAR----" << endl;
	system("pause");
}

// Metodo que realiza una ronda completa del juego, incluyendo el turno de cada jugador y el turno de la casa
void Juego::jugarRonda() {
	Crupier* dealer = lista->RetornaDealer("CASA");
	bool alguienSigue = false;
	NodoJ* aux = lista->getPrimero();
	while (aux != nullptr) {
		Jugador* JA = dynamic_cast<Jugador*>(aux->getJugador());
		if (JA != nullptr) {
			if (!turnoJugador(JA, dealer)) {
				system("cls");
				cout << "----PARTIDA TERMINADA----" << endl;
				lista->VaciarLista();
				system("pause");
				return;
			}
			if (!JA->SePasa(JA)) {alguienSigue = true;}
		}
		aux = aux->getSiguiente();
	}
	if (alguienSigue) {
		turnoCasa(dealer);
	}
	else {
		dealer->getMano()->voltearcarta(false);
	}
	mostrarResultados(dealer);
	lista->VaciarLista();
}

// Metodo que verifica si un jugador gana, recibe dos punteros a jugadores genericos como parametros y devuelve un string indicando el resultado del juego
string Juego::ganar(JugadorGenerico* n, JugadorGenerico* x){

	if (Perder(n)) {return "Pierde (se paso de 21)";}
	if (Perder(x)) {return "Gana (la casa se paso de 21)";}
	if (n->getMano()->getPuntos() > x->getMano()->getPuntos()) {return "Gana";}
	if (n->getMano()->getPuntos() < x->getMano()->getPuntos()) {return "Pierde";}
	return "Empate";
}

// Metodo que verifica si un jugador pierde, recibe un puntero a un jugador generico como parametro y devuelve un booleano indicando si el jugador perdio o no
bool Juego::Perder(JugadorGenerico* n){
	return n->SePasa(n);
}