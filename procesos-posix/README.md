# Coordinador de procesos POSIX

Práctica en C para Linux. El programa distribuye un trabajo por lotes entre ejecutables coordinados por `Manager`. Usa registros y documentos de ejemplo generados para la demo.

| Proceso | Tarea |
| --- | --- |
| `PA` | Crea un directorio para cada registro de muestra. |
| `PB` | Copia el modelo de documento asignado a cada registro. |
| `PC` | Calcula la nota necesaria y devuelve la media de la primera prueba por una tubería. |
| `BackupWorker` | Copia los archivos generados y espera la señal de fin. |
| `PD` | Limpia el directorio de los archivos de trabajo al interrumpir el coordinador. |

## Demostración

```bash
make
make start
```

Mientras está en ejecución, revisa `log.txt`, `estudiantes/` y `backup/` desde otro terminal. Pulsa **Ctrl+C** para terminar y ejecuta `make clean` para limpiar. Usa el conjunto de datos sintéticos incluido. El formato de cada fila es `identificador modelo nota`, con identificadores de ocho cifras, un modelo A, B o C y una nota entera.
