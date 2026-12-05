# SSOOIIGLE con clientes y créditos

Versión experimental de Sistemas Operativos II de **Víctor de Manuel Alhambra y Javier Garzás Calero**. Amplía la práctica de búsqueda concurrente con clientes gratuitos y prémium, un límite de concurrencia mediante un semáforo de C++20 y un servicio de recarga de créditos simulado.

```bash
make
```

Requiere GNU Make y un compilador con soporte para C++20 y `std::counting_semaphore`. Para explorar la simulación en Linux, puede acotarse su ejecución con:

```bash
timeout 15s ./exec/SSOOIIGLE 4
```

Las peticiones y tipos de cliente pueden variar entre ejecuciones. La coordinación del modelo de créditos presenta bloqueos intermitentes y el hilo de pagos puede seguir esperando al finalizar los clientes. Si el programa vence el límite de tiempo, `timeout` devuelve el código 124. La versión de búsqueda independiente está en [`main`](https://github.com/JavierGarzas/sistemas-operativos-ii/tree/main).

Los textos incluidos son muestras sintéticas.
