//Este programa realiza un backup de un directorio a otro cada 60 segundos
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

void copiarTodosLosArchivos(char* directorio, char* destino);

void manejador(int sig);

volatile sig_atomic_t gb_signal_received = 0;

int main(int argv, char* args[]){
    int infinito = 1;
    if(argv != 3){
        fprintf(stderr,"Error en el numero de argumentos\n");
        exit(-1);
    }


    while(infinito && gb_signal_received == 0){
        printf("Demon\n");
        copiarTodosLosArchivos(args[1], args[2]);

        if(signal(SIGINT,manejador) == SIG_ERR){
            fprintf(stderr,"No se puede establecer el manejador de señales para SIGINT\\n");
            return EXIT_FAILURE;
        }
        sleep(60);
    }
}

//Copia todos los archivos de un directorio a otro
void copiarTodosLosArchivos(char* directorio, char* destino){
    char comando[300];
    //Copiar el directorio al destino
    snprintf(comando, sizeof(comando), "cp -r %s %s", directorio, destino);
    if (system(comando) == -1) {
        fprintf(stderr,"Error al ejecutar el comando cp");
        exit(EXIT_FAILURE);
    }
}

void manejador(int sig){
    if(sig == SIGINT){
        printf("Señal SIGINT recibida en el Backup(Demon)\n");
        gb_signal_received = 1;
    }
}
