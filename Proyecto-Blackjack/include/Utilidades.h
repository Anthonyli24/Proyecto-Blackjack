#include<algorithm> 
#include<iostream>
#include<fstream>
#include<sstream>
#include<random>
#include<string>
#pragma once

// Metodos para convertir los strings a variables necesarias
using namespace std;

int conversion(string);

bool conversionBool(string);

// Metodo para crear la carpeta donde se guardaran las partidas
void crearCarpetaPartidas();

// Metodo para preparar la consola para mostrar simbolos (UTF-8) y colores en Windows
void configurarConsola();

// Codigos de color ANSI para la consola
const string ROJO = "\033[31m";
const string VERDE = "\033[32m";
const string AMARILLO = "\033[33m";
const string CIAN = "\033[36m";
const string NEGRITA = "\033[1m";
const string RESET = "\033[0m";