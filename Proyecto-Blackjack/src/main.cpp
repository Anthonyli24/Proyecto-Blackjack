#include"Juego.h"

int main() {
	configurarConsola();
	srand(time(NULL)); 
	Juego* Blackjack = new Juego();
	Blackjack->Jugar();
	return 0;
}