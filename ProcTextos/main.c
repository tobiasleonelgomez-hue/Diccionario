#include "Header_texto.h"

int main()
{
    //DECLARACION DE VARIABLES
    tDiccionario *dic=crear_dic(5);
    tContador cont;
    int op, numtex, cantidad;
    char *texto,aux[50];
    //INICIO DEL PROGRAMA
    numtex=menutexto();
    if(numtex==1)
    {
        printf("\nEl archivo selecionado es el Archivo1\n");
        texto = LeerArchivo(ARCHIVO1);
    }
    else if(numtex==2)
    {
        printf("\nEl archivo selecionado es el Archivo2\n");
        texto = LeerArchivo(ARCHIVO2);
    }
    else if(numtex==3)
    {
        printf("\nEl archivo selecionado es el Archivo3\n");
        texto = LeerArchivo(ARCHIVO3);
    }
    else
    {
        printf("\nEl archivo selecionado es el Archivo4\n");
        texto = LeerArchivo(ARCHIVO4);
    }

    CargarTexto(dic, texto, &cont);       //CARGA DEL DICCIONARIO Y CONTADORES
    free(texto);
    op = menu();
    while(op)
    {
        switch (op)
        {
        case 1: //CONTADORES
            Mostrar_contadores(&cont,dic);
            break;
        case 2: ////listado de apariciones por palabra;
            recorrer_dic(dic, Mostrar_diccionario);
            break;
        case 3: //BUSCAR PALABRA POR CLAVE
            printf("\nINGRESE UNA CLAVE: ");
            Limpiar_buffer_entrada();
            fgets(aux, sizeof(aux), stdin);
            aux[strcspn(aux, "\n")] = '\0';             //SE POSICIONA DONDE ESTA EL \n Y LO SUSTITUYE POR UN \0
            Minuscula(aux);
            if (obtener_dic(dic, aux, &cantidad))
            {
                printf("\nLa palabra '%s' se encontro %d veces.\n", aux, cantidad);
            }
            else
            {
                printf("\nLa palabra '%s' no fue encontrada.\n", aux);
            }
            break;
        case 4: //Carga el nuevo archivo
                numtex=menutexto();
                if(numtex==1)
                {
                    printf("\nEl archivo selecionado es el Archivo1\n");
                    texto = LeerArchivo(ARCHIVO1);
                }
                else if(numtex==2)
                {
                    printf("\nEl archivo selecionado es el Archivo2\n");
                    texto = LeerArchivo(ARCHIVO2);
                }
                else if(numtex==3)
                {
                    printf("\nEl archivo selecionado es el Archivo3\n");
                    texto = LeerArchivo(ARCHIVO3);
                }
                else
                {
                    printf("\nEl archivo selecionado es el Archivo4\n");
                    texto = LeerArchivo(ARCHIVO4);
                }
                CargarTexto(dic, texto, &cont);       //CARGA DEL DICCIONARIO Y CONTADORES
                free(texto);
                break;

        }
        op = menu();
    }

    vaciar_dic(dic);
    puts("\nHASTA LUEGO!");
    return 0;
}
