//Este programa se encarga de calcular la nota necesaria para que el alumno saque una media de 5 entre los dos examenes la nota necesaria la guarda en un txt dentro
//del directorio correspondiente a cada alumno, ademas hace la medía de las notas y la manda al manager.
//Autor: Javier Garzás Calero
//Fecha: 10/02/2020
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <string.h>
#include <ctype.h>
#include <signal.h>

void CalcularNota(FILE* Estudiantes);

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

    CalcularNota(archivo);

    return 0;
}
//Calcula la nota que necesita el estudiante para aprobar
void CalcularNota(FILE* Estudiantes){
    char DNI[20], modelo_examen;
    int numero = 0;
    int media = 0;
    int total_notas = 0;
    int registros = 0;
    while (fscanf(Estudiantes, "%s %c %d", DNI, &modelo_examen, &numero) == 3) {
        char ruta_estudiante[100], comando[300];
        //Ruta del archivo donde se escribirá la nota necesaria
        snprintf(ruta_estudiante, sizeof(ruta_estudiante), "%s/%s/%s", "estudiantes", DNI,"extension.txt");

        media = 10 - numero;
        //Escribir en el archivo la nota que necesita el estudiante
        snprintf(comando, sizeof(comando), "echo 'La nota que debes obtener en este nuevo examen para superar la prueba es %d.' > \"%s\"", media, ruta_estudiante);
        if (system(comando) == -1) {
            fprintf(stderr,"Error al ejecutar el comando echo");
            exit(EXIT_FAILURE);
        }
        total_notas += numero;
        ++registros;
    }
    if (registros > 0) {
        printf("La media de las notas es: %.2f\n", (double)total_notas / registros);
    }
}
//Manejador de señales
void manejador(int sig){
    if(sig == SIGINT){
        printf("Señal SIGINT recibida\n");
        exit(EXIT_SUCCESS);
    }
}
