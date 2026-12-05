//Este programa copia el modelo de examen a los estudiantes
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

void CopiarModelo(FILE* Estudiantes);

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

    printf("Empieza el proceso PB\n");
    CopiarModelo(archivo);
}
//Copiar el modelo de examen a los estudiantes
void CopiarModelo(FILE* Estudiantes){
    char DNI[20], modelo_examen;
    int numero = 0;
    //Copiar los modelos de examen a los estudiantes
    while (fscanf(Estudiantes, "%s %c %d", DNI, &modelo_examen, &numero) == 3) {
        printf("Copiado %c.pdf con dni %s con nota %i\n", modelo_examen, DNI, numero);
        char ruta_estudiante[100], comando_cp[200];
        //Ruta del estudiante
        snprintf(ruta_estudiante, sizeof(ruta_estudiante), "%s/%s", "estudiantes", DNI);
        //Copiar el modelo de examen al estudiante
        snprintf(comando_cp, sizeof(comando_cp), "cp %s/MODELO%c.pdf %s/", "examenes", modelo_examen, ruta_estudiante);
        system(comando_cp);
        printf("Copiado %c.pdf a %s\n", modelo_examen, ruta_estudiante);
    }
}

void manejador(int sig){
    if(sig == SIGINT){
        printf("Señal SIGINT recibida\n");
        exit(EXIT_SUCCESS);
    }
}
