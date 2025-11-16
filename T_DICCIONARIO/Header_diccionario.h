#ifndef HEADER_DICCIONARIO_H_INCLUDED
#define HEADER_DICCIONARIO_H_INCLUDED
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct sNodo
{
    void *info;
    unsigned taminfo;
    struct sNodo *sig;
} tNodo;

typedef tNodo* tTabla; //RENOMBRAMIENTO

typedef struct
{
    tTabla *tabla;
    int capacidad;
    int colisiones;
} tDiccionario;

typedef struct
{
    char *clave;
    void *valor;
    size_t tamValor;
} tElemento;


///////PROTOTIPOS
tDiccionario* crear_dic(int cap);
int poner_dic(tDiccionario* dicc, const char* clave, size_t tamClave, const void* valor, size_t tamValor);
int obtener_dic(tDiccionario* dicc, const char* clave, void* valor);
int sacar_dic(tDiccionario* dicc, const char* clave, void* valor);
void recorrer_dic(tDiccionario* dicc, void accion(tNodo*));
void vaciar_dic(tDiccionario* dicc);

//AUX
int hash_char(const char *clave, int cap);
void mostrar_valor_char(tNodo* actual);
#endif // HEADER_DICCIONARIO_H_INCLUDED
