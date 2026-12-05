#include "Carta.h"

// Constructor por defecto
Carta::Carta(){
    valor = 0;
    palo = 0;
    puntos = 0;
    bocaAbajo = false;
}

// Constructor que recibe los atributos de la carta como parametros
Carta::Carta(int val, int pal, int point, bool BA) :valor(val), palo(pal), bocaAbajo(BA){
    puntos = (val > 10) ? 10 : val;
}

Carta::~Carta(){} // Destructor de la clase Carta

// Getters
int Carta::getValor(){return valor;}
int Carta::getPalo(){return palo;}
int Carta::getPuntos(){return puntos;}
bool Carta::getBocaAbajo(){return bocaAbajo;}

void Carta::setBocaAbajo(bool a){bocaAbajo = a;} // Setter para cambiar el estado de la carta, recibe un booleano que indica si la carta debe estar boca arriba o boca abajo

void Carta::voltear(bool Bo){bocaAbajo = Bo ? true : false;} // Metodo para voltear la carta, recibe un booleano que indica si la carta debe estar boca arriba o boca abajo

// Metodo para cargar una carta desde un archivo de texto, recibe los atributos de la carta como strings y devuelve un puntero a la carta correspondiente
Carta* Carta::cargarCarta(string v, string pa, string pun, bool BA){
    int valor2 = conversion(v);
    int palo2 = conversion(pa);
    int puntos2 = conversion(pun);
    return new Carta(valor2, palo2, puntos2, BA);
}

// Texto del valor de la carta: A, 2-10, J, Q, K
static string rangoTexto(int valor) {
    if (valor == 1) return "A";
    if (valor == 11) return "J";
    if (valor == 12) return "Q";
    if (valor == 13) return "K";
    return to_string(valor);
}

// Simbolo del palo de la carta: ♦, ♠, ♣, ♥
static string simboloPalo(int palo) {
    if (palo == 1) return "\u2666";
    if (palo == 2) return "\u2660";
    if (palo == 3) return "\u2663";
    return "\u2665";
}

// Metodos de la clase Carta para imprimir la carta en forma de fila, recibe un entero que indica la fila a obtener y devuelve un string con la fila correspondiente
string Carta::fila(int f) {
    const string H = "\u2500\u2500\u2500\u2500\u2500\u2500\u2500";
    const string V = "\u2502";
    if (f == 0) return "\u250C" + H + "\u2510";
    if (f == 4) return "\u2514" + H + "\u2518";
    if (bocaAbajo) return V + "\u2591\u2591\u2591\u2591\u2591\u2591\u2591" + V;

    string r = rangoTexto(valor);
    string color = (palo == 1 || palo == 4) ? ROJO : "";
    string fin = color.empty() ? "" : RESET;
    string espacios(7 - r.size(), ' ');
    if (f == 1) return V + color + r + espacios + fin + V;
    if (f == 2) return V + "   " + color + simboloPalo(palo) + fin + "   " + V;
    return V + color + espacios + r + fin + V;
}