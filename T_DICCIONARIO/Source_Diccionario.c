#include "Header_diccionario.h"
#define SIN_MEMORIA NULL
#define TODO_OK 1
#define LISTA_LLENA -1
#define NO_ENCONTRADO NULL
/////////////FUNCIONES
//AUX
int hash_char(const char *clave, int cap)
{
    long unsigned hashh = 0;
    while(*clave)
    {
        hashh = hashh * 31 + (unsigned char)*clave;     //SUMATORIA UTILIZANDO VALOR ASCII DEL CARACTER Y MULTIPLICANDO HASHH POR UN NRO PRIMO
        clave++;
    }
    return (int)(hashh % cap);                          //RESIDUO DE LA SUMATORIA PARA INDICAR EL INDICE
}

void mostrar_valor_char(tNodo* actual)
{
    if(!actual)
        return;
    tElemento *e = (tElemento*)actual->info;
    printf("%s: %d\n", e->clave,*(int*)e->valor);
}

//DICCIONARIO
tDiccionario *crear_dic(int cap)
{
    tDiccionario *dicc = malloc(sizeof(tDiccionario));  //RESERVA MEMORIA PARA DICCIONARIO
    if(!dicc)
    {
        return SIN_MEMORIA;
    }

    dicc->tabla = calloc(cap, sizeof(tNodo*)); //RESERVA MEMORIA PARA LA TABLA DE LISTAS SETEANDO TODAS EN "NULL"
    if(!dicc->tabla)
    {
        free(dicc);
        return SIN_MEMORIA;
    }

    dicc->capacidad = cap;                              //ASIGNA LA CAPACIDAD DEL DICCIONARIO
    dicc->colisiones=0;
    return dicc;
}
//
int ponerAlComienzo(tTabla *p, void *dato, unsigned tam)
{
    tNodo *nue;

    // reservar memoria para el nodo y para la info
    if ((nue = (tNodo*)malloc(sizeof(tNodo))) == NULL ||
        (nue->info = malloc(tam)) == NULL)
    {
        free(nue);
        return 0;
    }

    // copiar los datos al nodo
    memcpy(nue->info, dato, tam);
    nue->taminfo = tam;

    // insertar al inicio de la lista
    nue->sig = *p;
    *p = nue;

    return 1;
}

int poner_dic(tDiccionario* dicc, const char* clave, size_t tamClave, const void* valor, size_t tamValor)
{
    int indice = hash_char(clave, dicc->capacidad);
    tNodo *nue = dicc->tabla[indice];  // nodo auxiliar para recorrer
    if (dicc->tabla[indice] != NULL)
        dicc->colisiones++;
    // 1. Buscar clave existente
    while(nue)
    {
        tElemento *elem = (tElemento*)nue->info;  // accedemos a la info
        if(strcmp(elem->clave, clave) == 0)
        {
            // Reemplazar valor
            free(elem->valor);
            elem->valor = malloc(tamValor);
            if(!elem->valor)
            {
                return 0;
            }
            memcpy(elem->valor, valor, tamValor);
            elem->tamValor = tamValor;
            return 1;
        }
        nue = nue->sig;
    }

    // 2. Crear nuevo elemento
    tElemento elemTemp;
    elemTemp.clave = malloc(tamClave);
    if(!elemTemp.clave)
    {
        return 0;
    }
    memcpy(elemTemp.clave, clave, tamClave);
    elemTemp.valor = malloc(tamValor);
    if(!elemTemp.valor)
    {
        free(elemTemp.clave);
        return 0;
    }
    memcpy(elemTemp.valor, valor, tamValor);
    elemTemp.tamValor = tamValor;

    // 3. Insertar usando la primitiva
    if(!ponerAlComienzo(&dicc->tabla[indice], &elemTemp, sizeof(tElemento)))
    {
        free(elemTemp.clave);
        free(elemTemp.valor);
        return 0;
    }

    // 4. nue apunta al nodo recién insertado
    nue = dicc->tabla[indice];

    return 1;
}


//
int obtener_dic(tDiccionario* dicc, const char* clave, void* valor)
{
    int indice = hash_char(clave, dicc->capacidad);
    tNodo *actual = dicc->tabla[indice];  // empezamos desde el primer nodo de la lista

    while(actual)
    {
        tElemento *e = (tElemento*)actual->info;  // convertir info a tElemento
        if(strcmp(e->clave, clave) == 0)          // comparar la clave
        {
            memcpy(valor, e->valor, e->tamValor); // copiar el valor al parámetro
            return 1;                              // clave encontrada
        }
        actual = actual->sig;                      // siguiente nodo en la lista
    }

    return 0; // clave no encontrada
}

int sacar_dic(tDiccionario* dicc, const char* clave, void* valor)
{
    int indice = hash_char(clave, dicc->capacidad);
    tNodo **actual = &dicc->tabla[indice];
    tNodo *elim;

    while(*actual)
    {
        tElemento *e = (tElemento*)(*actual)->info;  // convertir info a tElemento
        if(strcmp(e->clave, clave) == 0)            // comparar la clave
        {
            elim = *actual;                          // guardar nodo a eliminar
            memcpy(valor, e->valor, e->tamValor);   // copiar valor
            *actual = (*actual)->sig;               // enlazar nodo anterior con el siguiente

            // liberar memoria
            free(e->clave);
            free(e->valor);
            free(e);
            free(elim);

            return 1;
        }
        actual = &(*actual)->sig;
    }
    return 0; // clave no encontrada
}

//
void recorrer_dic(tDiccionario* dicc, void accion(tNodo*))
{
    int indice;
    tNodo **actual;

    for(indice = 0; indice < dicc->capacidad; indice++)
    {
        actual = &dicc->tabla[indice];

        while(*actual)
        {
            accion(*actual);
            actual = &(*actual)->sig;
        }
    }
}
//
void vaciar_dic(tDiccionario* dicc)
{
    int indice;
    tNodo *actual;
    tNodo *elim;

    for(indice = 0; indice < dicc->capacidad; indice++)
    {
        actual = dicc->tabla[indice];

        while(actual)
        {
            elim = actual;
            actual = actual->sig;

            tElemento *e = (tElemento*)elim->info;
            free(e->clave);  // liberar clave
            free(e->valor);  // liberar valor
            free(e);         // liberar estructura tElemento
            free(elim);      // liberar nodo
        }
    }

    free(dicc->tabla);
    dicc->tabla = NULL;
    free(dicc);
}

