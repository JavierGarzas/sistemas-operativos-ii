//Este programa es el encargado de gestionar los procesos PA, PB, PC y BackUp. ademas tambien se encarga de hacer el log.txt
//Autor: Javier Garzás Calero
//Fecha: 10/02/2020
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>
#include <fcntl.h>
#include <time.h>
#include <sys/time.h>

#define FILENAME "estudiantes.txt"
#define LOGFILE "log.txt"
#define DIR "estudiantes"
#define DIR_BACKUP "backup"
#define NOTA_CORTE 5.0


void manejador(int);

void escribir_log(const char *);

void escribir_log_sin_tiempo(const char *);

int main() {
    pid_t pid_PA, pid_PB, pid_PC, pid_BackUp;
    int pipe_fd[2];

    if (pipe(pipe_fd) == -1) {
        fprintf(stderr,"Error creando pipe");
        exit(EXIT_FAILURE);
    }

    if(signal(SIGINT,manejador) == SIG_ERR){
        fprintf(stderr,"Error en la señal");
        exit(EXIT_FAILURE);
    }
    escribir_log_sin_tiempo("******** Log del sistema ********");

    // Crear proceso PA
    pid_PA = fork();
    if (pid_PA == 0) {
        execl("./PA", "PA", FILENAME, NULL);
        fprintf(stderr,"Error ejecutando PA");
        exit(EXIT_FAILURE);
    }

    waitpid(pid_PA, NULL, 0);
    escribir_log("Creación de directorios finalizada");

    // Crear procesos PB y PC en paralelo
    pid_PB = fork();
    if (pid_PB == 0) {
        execl("./PB", "PB", FILENAME, NULL);
        fprintf(stderr,"Error ejecutando PB");
        exit(EXIT_FAILURE);
    }

    pid_PC = fork();
    if (pid_PC == 0) {
        close(pipe_fd[0]); // Cerrar lectura
        dup2(pipe_fd[1], STDOUT_FILENO); // Redirigir salida al pipe
        execl("./PC", "PC", FILENAME, NULL);
        fprintf(stderr,"Error ejecutando PC");
        exit(EXIT_FAILURE);
    }
    close(pipe_fd[1]); // Cerrar escritura en el padre
    waitpid(pid_PB, NULL, 0);
    escribir_log("Copia de modelos de examen, finalizada");

    waitpid(pid_PC, NULL, 0);
    escribir_log("Creación de archivos con nota necesaria para alcanzar la nota de corte, finalizada ");

    pid_BackUp = fork();
    if (pid_BackUp == 0) {
        execl("./BackupWorker", "BackupWorker", DIR, DIR_BACKUP, NULL);
        fprintf(stderr,"Error ejecutando BackUp");
        exit(EXIT_FAILURE);
    }

    // Leer media de notas desde el pipe
    char buffer[256];
    ssize_t leidos = read(pipe_fd[0], buffer, sizeof(buffer) - 1);
    close(pipe_fd[0]);

    if (leidos > 0) {
        buffer[leidos] = '\0';
        escribir_log_sin_tiempo(buffer);
    }
    escribir_log_sin_tiempo("FIN DEL PROGRAMA");

    waitpid(pid_BackUp, NULL, 0);

    return 0;
}

void manejador(int sig) {
    (void)sig;
    pid_t pid_PD;
    escribir_log("Señal SIGINT recibida");
    pid_PD = fork();
    if (pid_PD == 0) {
        execl("./PD", "PD", DIR, NULL);
        fprintf(stderr,"Error ejecutando PD");
        exit(EXIT_FAILURE);
    }
    exit(EXIT_SUCCESS);
}
void escribir_log(const char *mensaje) {
    FILE *log = fopen(LOGFILE, "a");
    if (log == NULL) {
        fprintf(stderr,"Error abriendo log");
        exit(EXIT_FAILURE);
    }
    struct timeval tv;
    gettimeofday(&tv, NULL);
    double ms = (double)tv.tv_usec / 1000.0;

    fprintf(log, "%s (tiempo invertido: %.3fms)\n", mensaje, ms);
    fclose(log);
}

void escribir_log_sin_tiempo(const char *mensaje) {
    FILE *log = fopen(LOGFILE, "a");
    if (log == NULL) {
        fprintf(stderr,"Error abriendo log");
        exit(EXIT_FAILURE);
    }
    fprintf(log, "%s\n", mensaje);
    fclose(log);
}
