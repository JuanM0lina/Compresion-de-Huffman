#ifndef __COMPRESION
#define __COMPRESION

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#ifdef _WIN32
    #include <windows.h>
#elif __linux__
    #include <unistd.h>
#endif
#include "libs/diseno.h"
#include "libs/lista_arbol.h"

#define MAGIC "HUF1"

typedef unsigned char byte;
typedef uint16_t byte_doble;

typedef struct Cabecera {
    char magic[4];
    byte_doble tam_nombre;
    long int tam_original;
    long int tam_comprimido;
    byte bits_sobrantes;
    byte_doble simbolos_diferentes;
} Cabecera;

typedef struct elemento {
	int frecuencia;
    byte_doble codigo;
    byte tam_codigo;
    byte caracter;
} elemento;

void comprimir_archivo(char* nombre, byte imprimir);
void descomprimir_archivo();

#endif