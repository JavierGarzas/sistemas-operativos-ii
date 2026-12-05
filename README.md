# Sistemas Operativos II

Dos prácticas de programación de sistemas en Linux. El proyecto principal es **SSOOIIGLE**, un buscador de texto que reparte un documento entre varios hilos y reúne las coincidencias en orden de lectura.

| Práctica | Tecnologías | Qué demuestra |
| --- | --- | --- |
| [Buscador multihilo](buscador/) | C++17, GNU Make, `std::thread`, mutex y variable de condición | División del trabajo por tramos y sincronización de resultados |
| [Procesos POSIX](procesos-posix/) | C11, POSIX, GNU Make | Creación y ejecución de procesos, tuberías, señales y copias de seguridad |

## Demo del buscador

En Linux, con GNU Make y un compilador compatible con C++17:

```bash
cd buscador
make
./exec/SSOOIIGLE ejemplo.txt red 3
```

El texto de muestra contiene tres coincidencias de `red`, en las líneas **1, 3 y 6**. Cada coincidencia muestra el tramo asignado a su hilo, el número de línea y las palabras que la rodean. La búsqueda distingue mayúsculas y compara tokens delimitados por espacios en blanco.

```mermaid
flowchart LR
    A["Archivo de texto"] --> B["Lectura y reparto por tramos"]
    B --> C["Hilo 1"]
    B --> D["Hilo 2"]
    B --> E["Hilo 3"]
    C --> F["Resultados publicados por turno"]
    D --> F
    E --> F
```

Cada hilo busca en su propio tramo y acumula coincidencias localmente. Una variable de condición establece el turno de salida para que los bloques se impriman en orden. El coordinador espera a todos los hilos con `join`.

## Variante experimental

La rama [`experimental/creditos`](https://github.com/JavierGarzas/sistemas-operativos-ii/tree/experimental/creditos) contiene una práctica en C++20 realizada en equipo con Víctor de Manuel Alhambra. Simula clientes concurrentes con distintos niveles de acceso y un servicio de créditos. El flujo de créditos presenta bloqueos intermitentes.

## Autoría

Prácticas de la asignatura Sistemas Operativos II de Javier Garzás Calero. La práctica experimental acredita a sus dos autores en su propio README. Los textos y datos usados en las demos son sintéticos.
