# SSOOIIGLE

Buscador concurrente de palabras en archivos de texto. Usa C++17, GCC o un compilador compatible, y GNU Make.

```bash
make
./exec/SSOOIIGLE ejemplo.txt red 3
make clean
```

Los argumentos son el nombre del archivo en `Libros/`, la palabra exacta y el número solicitado de hilos. Cada hilo recibe un tramo de líneas y procesa las coincidencias localmente. El resultado incluye el contexto inmediato y se imprime por orden de tramo. Una coincidencia al final de línea puede tomar como contexto la primera palabra de la siguiente línea.

Puedes repetir el ejemplo con uno o tres hilos. El resultado esperado contiene la palabra `red` en las líneas 1, 3 y 6 en ambos casos.
