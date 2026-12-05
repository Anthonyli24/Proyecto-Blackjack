// Configuracion de la consola de Windows para mostrar simbolos de cartas y colores
#include <windows.h>
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#ifdef _WIN32
#endif
#endif

void configurarConsola() {
#ifdef _WIN32
	SetConsoleOutputCP(CP_UTF8);
	HANDLE salida = GetStdHandle(STD_OUTPUT_HANDLE);
	DWORD modo = 0;
	if (GetConsoleMode(salida, &modo)) {
		SetConsoleMode(salida, modo | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
	}
#endif
}