//Este programa recibe un argumento que es el nombre de un archivo y lo elimina
//Autor: Javier Garzás Calero
//Fecha: 10/02/2020
#include <stdio.h>
#include <stdlib.h>

#define COMANDO1 "rm -rf  %s"

int main(int argc, char* args[]){
    if (argc != 2) {
        return EXIT_FAILURE;
    }
    //comando para eliminar el archivo
    char comando[100];
    snprintf(comando, sizeof(comando), COMANDO1, args[1]);
    //ejecutar el comando
    if (system(comando) == -1) {
        fprintf(stderr,"Error al ejecutar el comando rm");
        exit(EXIT_FAILURE);
    }
    return 0;
}
