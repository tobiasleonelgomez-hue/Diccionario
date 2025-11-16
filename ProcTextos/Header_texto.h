#ifndef HEADER_TEXTO_H_INCLUDED
#define HEADER_TEXTO_H_INCLUDED
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../T_DICCIONARIO/Header_diccionario.h"
#define ARCHIVO1 "caso1.txt"
#define ARCHIVO2 "caso2.txt"
#define ARCHIVO3 "caso3.txt"
#define ARCHIVO4 "zzz_Biblia.txt"
typedef struct
{
    int Cont_esp;
    int Cont_sig;
    int Cont_pal;
} tContador;

//PROTOTIPOS
int menu();
int menutexto();
char* LeerArchivo(const char *Nombre_arch);
void CargarTexto(tDiccionario* dicc, char *texto, tContador *cont);
void Mostrar_contadores(tContador *contador,tDiccionario *dic);
void Mostrar_diccionario(tNodo * nodo);
void Limpiar_buffer_entrada();
void Minuscula(char *aux);
int cmpEnteros(const void *a, const void *b);

#endif // HEADER_TEXTO_H_INCLUDED
