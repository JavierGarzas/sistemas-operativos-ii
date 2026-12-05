//Este programa se encarga de crear directorios para los estudiantes
//Autor: Javier Garzás Calero
//Fecha: 10/02/2020
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <string.h>
#include <ctype.h>
#include <sys/stat.h>
#include <signal.h>

void CrearDirectorios(FILE* archivo);

void manejador(int sig);


int main(int argv, char* args[]){

    if(argv != 2){
        fprintf(stderr,"Error en el numero de argumentos\n");
        exit(-1);
    }

    if(signal(SIGINT,manejador) == SIG_ERR){
        fprintf(stderr,"Error en la señal");
        exit(EXIT_FAILURE);
    }

    FILE *archivo = fopen(args[1], "r");
    if(archivo == NULL){
        fprintf(stderr,"No se puede abrir el archivo %s\n", "estudiante.txt");
        exit(-1);
    }

    printf("Empieza el proceso PA\n");

    CrearDirectorios(archivo);
}
//Crear directorios para los estudiantes
void CrearDirectorios(FILE* archivo){
    char dni[10], modelo_examen, ruta[100];
    int numero = 0;
    const char *baseDir = "estudiantes";
    while(fscanf(archivo, "%s %c %d", dni, &modelo_examen, &numero) == 3){

        printf("El DNI del estudiante es: %s\n",dni);
        //Crear el directorio para el estudiante
        snprintf(ruta, sizeof(ruta), "%s/%s", baseDir, dni);
        mkdir(ruta,0744);

    }
    fclose(archivo);
}

void manejador(int sig){
    if(sig == SIGINT){
        printf("Señal SIGINT recibida\n");
        exit(EXIT_SUCCESS);
    }
}
