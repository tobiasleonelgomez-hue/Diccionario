#include "Header_texto.h"
#define ERROR_ARCH NULL
#define SIN_MEMORIA_T NULL
#define SIN_MEMORIA_I -5
#define TODO_OK_T 1
#define ESLETRA(X)(((X)>='A'&& (X)<='Z')||((X)>='a'&& (X)<='z'))
///////
int menu()
{
    int operacion;
    printf("\n\n  INGRESE UN COMANDO\n");
    printf("---------------------------------------\n");
    printf("1-MOSTRAR TOTAL PALABRAS - ESPACIO - SIGNOS-COLISIONES\n");
    printf("2-MOSTRAR LISTADO TOTAL DE APARACIONES DE CADA PALABRA\n");
    printf("3-MOSTRAR LISTADO TOTAL DE APARACIONES DE UNA CLAVE \n");
    printf("4-CAMBIAR DE ARCHIVO\n");
    printf("0-SALIR\n");
    printf("---------------------------------------\n");
    printf("INGRESE OPERACION: ");
    scanf("%d",&operacion);
    while(operacion < 0 || operacion > 4)
    {
        printf("---------------------------------------\n\n\n");
        printf("\nOPERACION EQUIVOCADA, REINGRESE OPERACION: \n");
        printf("---------------------------------------\n");
        printf("\n\n  INGRESE UN COMANDO\n");
        printf("---------------------------------------\n");
        printf("1-MOSTRAR TOTAL PALABRAS - ESPACIO - SIGNOS-COLISIONES\n");
        printf("2-MOSTRAR LISTADO TOTAL DE APARACIONES DE CADA PALABRA\n");
        printf("3-MOSTRAR LISTADO TOTAL DE APARACIONES DE UNA CLAVE \n");
        printf("4-CAMBIAR DE ARCHIVO\n");
        printf("0-SALIR\n");
        printf("---------------------------------------\n");
        printf("INGRESE OPERACION: ");

        scanf("%d",&operacion);
    }
    return operacion;
}
int menutexto()
{
    int op;
    printf("Ingrese el numero de texto a trabajar\n");
    printf("---------------------------------------\n");
    printf("1-Archivo1\n");
    printf("2-Archivo2\n");
    printf("3-Archivo3\n");
    printf("4-Archivo4\n");
    printf("---------------------------------------\n");
    printf("INGRESE OPCION : ");
    scanf("%d",&op);
    while(op < 1 || op > 4)
    {
        printf("---------------------------------------\n\n\n");
        printf("\nNUMERO DE ARCHIVO NO VALIDO\n");
        printf("---------------------------------------\n");
        printf("Ingrese el numero de texto a trabajar\n");
        printf("---------------------------------------\n");
        printf("1-Archivo1\n");
        printf("2-Archivo2\n");
        printf("3-Archivo3\n");
        printf("4-Archivo4\n");
        printf("---------------------------------------\n");
        printf("INGRESE OPCION : ");
        scanf("%d",&op);
    }
    return op;
}
//
char* LeerArchivo(const char *Nombre_arch)
{
    char* aux;
    long tam;
    FILE *arch=fopen(Nombre_arch,"r");
    if(!arch)
    {
        printf("No se pudo abrir el archivo\t");
        return ERROR_ARCH;
    }

    fseek(arch, 0, SEEK_END);                       //IR AL FINAL DEL ARCHIVO
    tam = ftell(arch);                              //OBTENER EL TAMAÑO EN BYTES DEL ARCHIVO
    rewind(arch);                                   //VOLVER AL INICIO DEL ARCHIVO

    aux = malloc(tam + 1);                          //RESERVAR MEMORIA PARA EL TEXTO
    if(!aux)
    {
        fclose(arch);
        return SIN_MEMORIA_T;                       //NULL
    }

    fread(aux, tam, 1, arch);
    aux[tam] = '\0';

    fclose(arch);
    return aux;
}
//
void CargarTexto(tDiccionario* dic, char *texto, tContador *cont)
{
    dic->colisiones=0;
    cont->Cont_esp = 0;
    cont->Cont_pal = 0;
    cont->Cont_sig = 0;
    int valorEntrada = 1, cantidad;
    char aux[50], *paux = aux;
    while(*texto)
    {

        if(ESLETRA(*texto))                                     //SI ES LETRA SE CARGA LA PALABRA
        {
            while(ESLETRA(*texto))                              //MIENTRAS SEA LETRA SIGUE CARGANDO
            {
                *paux=tolower(*texto);                          //TOLOWER PARA TENER TODO EN UN FORMATO MINUSCULA Y EVITAR REPETICIONES DE PALABRAS
                paux++;
                texto++;
            }
            *paux='\0';                                         //TERMINAR PALABRA
            if(obtener_dic(dic, aux, &cantidad))
            {
                cantidad++;
                poner_dic(dic, aux, strlen(aux) + 1, &cantidad, sizeof(cantidad));
            }
            else
            {
                poner_dic(dic, aux, strlen(aux) + 1, &valorEntrada, sizeof(cantidad));
            }
            paux = aux;                                         //VOLVER PAUX AL INICIO DEL STRING
            cont->Cont_pal++;                                   //AUMENTAR CONTADOR DE PALABRA
        }
        else
        {
            if(*texto == ' ')                                   //COMPARAR SI ES UN ESPACIO, SI NO ES SIGNIFICA QUE ES UN SIGNO
            {
                cont->Cont_esp++;
            }
            else
            {
                if(*texto != '\n' && *texto != '\0')
                {
                    cont->Cont_sig++;/// debria ser signos
                }
            }
            texto++;
        }
    }
}
/** errores : coregir el tda lista que sea las primitivas de lista .
contador de colisiones , cantidad de nodos - cantidad de lista no vacia
*/
void Mostrar_contadores(tContador *contador,tDiccionario *dic)
{
    printf("\nCANTIDAD DE PALABRAS EN TEXTO = %d", contador->Cont_pal);
    printf("\nCANTIDAD DE ESPACIOS EN TEXTO = %d", contador->Cont_esp);
    printf("\nCANTIDAD DE SIGNOS EN TEXTO = %d", contador->Cont_sig);
    printf("\nCANTIDAD DE COLISIONES EN TEXTO= %d",dic->colisiones);
}
//
void Mostrar_diccionario(tNodo *nodo)
{
    if (!nodo) return;

    tElemento *e = (tElemento*)nodo->info;
    printf("\nPALABRA CLAVE= %s - REPETICIONES = %d", e->clave, *(int*)e->valor);
}

//
void Limpiar_buffer_entrada()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);        //descarta todos los caracteres residuales del búfer hasta encontrar el \n final.
}

void Minuscula(char *aux)
{
    while(*aux)
    {
        *aux=tolower(*aux);
        aux++;
    }
}
