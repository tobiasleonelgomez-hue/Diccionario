#include "Header_diccionario.h"

int main()
{
    tDiccionario* dic = crear_dic(20);
    char valor[50];

    char claves[][30] = {
        "nombre",
        "apellido",
        "edad",
        "ciudad",
        "ocupacion",
        "email",
        "telefono",
        "pais",
        "lenguaje",
        "hobby"
    };

    char valores[][30] = {
        "Lucia",
        "Gomez",
        "31",
        "Buenos Aires",
        "Desarrolladora",
        "lucia.gomez@example.com",
        "+54 9 11 2345-6789",
        "Argentina",
        "C",
        "Fotografia"
    };

    for(int i = 0; i < 10; i++)
    {
        poner_dic(dic, claves[i], sizeof(claves[i]) , valores[i], sizeof(valores[i]));
    }

    for(int i = 0; i < 10; i++)
    {
        obtener_dic(dic, claves[i], &valor);
        printf("%s\n", valor);
    }
    puts("");

    recorrer_dic(dic, mostrar_valor_char);
    vaciar_dic(dic);

    return 0;
}
