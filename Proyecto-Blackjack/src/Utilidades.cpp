#include "Utilidades.h"

int conversion(string aux) {
	stringstream s(aux);
	int v;
	s >> v;
	return v;
}

bool conversionBool(string aux) {
	stringstream r(aux);
	int c;
	r >> c;
	return c;
}

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

void crearCarpetaPartidas() {
#ifdef _WIN32
	_mkdir("partidas");
#else
	mkdir("partidas", 0755);
#endif
}
