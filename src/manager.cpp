//∗ ∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗
//∗ P r o j e c t : Practica3
//∗
//∗ Program name : manager.cpp
//∗
//∗ Author : Víctor de Manuel Alhambra y Javier Garzás Calero
//∗ Date created : 10/3/2025
//∗
//∗ Purpose : Se encarga de crear los clientes y hijos de servidor de busqueda y sistema de pago
//∗
//∗ Revision History :
//∗
//∗ Date            Author          Ref         R e vi si o n
//∗ 13/05/2025      Víctor y Javi    1
//∗
//∗
//
#include <iostream>
#include <thread>
#include <vector>
#include <mutex>
#include <fstream>
#include <queue>
#include "Buscador.hpp"
#include "BuscadorCreditos.hpp"
#include "Cliente.hpp"
#include <unistd.h>
#include <filesystem>
#include <semaphore>
#include <condition_variable>
#include <SolicitudPago.hpp>


namespace fs = std::filesystem;

std::mutex M;
std::vector<Buscador> BUSCADORES;
std::vector<std::string> LIBROS;

std::counting_semaphore S_CONTADOR(4);
std::vector<std::unique_ptr<Cliente>> CLIENTES;

//Para el sistema de pago
std::mutex mPago;
std::condition_variable cvPago;
std::queue<SolicitudPago> colaSolicitudes;

void servidorPago() {
    while (true) {
        std::unique_lock<std::mutex> lock(mPago);
        cvPago.wait(lock, [] { return !colaSolicitudes.empty(); });

        auto solicitud = colaSolicitudes.front();
        colaSolicitudes.pop();
        lock.unlock();

        std::cout << "[SERVIDOR PAGO] Procesando pago para Cliente " << solicitud.clienteId << "\n";

        std::this_thread::sleep_for(std::chrono::seconds(2));
        solicitud.creditos->store(20); // Recargar créditos

        std::cout << "[SERVIDOR PAGO] Créditos recargados para Cliente " << solicitud.clienteId << "\n";
        solicitud.cv->notify_all();

    }
}

void comprobarArgumentos(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Uso: make run" << std::endl;
        exit(1);
    }
}


int contarArchivosEnDirectorio(const std::string& rutaDirectorio) {
    int contador = 0;
    try {
        for (const auto& entry : fs::directory_iterator(rutaDirectorio)) {
            if (fs::is_regular_file(entry.status())) {
                contador++;
                LIBROS.push_back(entry.path());
            }
        }
    } catch (const fs::filesystem_error& e) {
        std::cerr << "Error al acceder al directorio: " << e.what() << std::endl;
        return -1;
    }
    return contador;
}


void esperarHilos(std::vector<std::thread>& hilos) {
    for (auto& hilo : hilos) {
        hilo.join();
    }
}

void crearClientes(std::vector<std::string>& diccionario, int numClientes) {
    std::srand(std::time(0));

    for(int i = 0; i < numClientes; i++) {
        int numAleatorio = std::rand() % diccionario.size();
        std::string palabra = diccionario[numAleatorio];

        //Añadir clientes de forma aleatoria
        TipoCliente tipo;
        int tipoCliente = std::rand() % 3;
        switch (tipoCliente) {
            case 0:
                tipo = TipoCliente::GRATUITO;
                break;
            case 1:
                tipo = TipoCliente::LIMITADO;
                break;
            case 2:
                tipo = TipoCliente::ILIMITADO;
                break;

        }
        CLIENTES.push_back(std::make_unique<Cliente>(i + 1, tipo, palabra, LIBROS, S_CONTADOR, cvPago, colaSolicitudes, mPago));


    }
    std::cout << "Clientes creados: " << CLIENTES.size() << std::endl;
    sleep(3);

}
void servidorBusqueda() {
    std::vector<std::thread> hilosClientes;
    // Separar clientes por tipo
    std::queue<Cliente*> colaPremium;
    std::queue<Cliente*> colaGratuitos;

    for (auto& cliente : CLIENTES) {
        if (cliente->getTipo() == TipoCliente::GRATUITO) {
            colaGratuitos.push(cliente.get());
        } else {
            colaPremium.push(cliente.get());
        }
    }

    // Contadores para mantener la relación 80/20
    int premiumCount = 0;
    int gratuitoCount = 0;
    const int ventana = 10;

    while (!colaPremium.empty() || !colaGratuitos.empty()) {
        // Decidir si toca un cliente gratuito o premium
        bool usarPremium = true;

        // Si ya alcanzamos 8 premium, debemos forzar 2 gratuitos
        if (premiumCount >= 8 && gratuitoCount < 2 && !colaGratuitos.empty()) {
            usarPremium = false;
        }

        // Si no hay premium, pero hay gratuitos
        if (colaPremium.empty() && !colaGratuitos.empty()) {
            usarPremium = false;
        }


        // Si no hay gratuitos, forzar premium si hay
        if (colaGratuitos.empty() && !colaPremium.empty()) {
            usarPremium = true;
        }

        // Esperar por disponibilidad
        S_CONTADOR.acquire();

        // Lanzar cliente correspondiente
        if (usarPremium && !colaPremium.empty()) {
            Cliente* cliente = colaPremium.front(); colaPremium.pop();
            hilosClientes.emplace_back(std::ref(*cliente));
            std::cout << "[SERVIDOR] Cliente Premium " << cliente->getId()
                      << " buscando '" << cliente->getPalabra() << "'" << std::endl;
            premiumCount++;
        } else if (!colaGratuitos.empty()) {
            Cliente* cliente = colaGratuitos.front(); colaGratuitos.pop();
            hilosClientes.emplace_back(std::ref(*cliente));
            std::cout << "[SERVIDOR] Cliente Gratuito " << cliente->getId()
                      << " buscando '" << cliente->getPalabra() << "'" << std::endl;
            gratuitoCount++;
        }

        // Resetear la ventana cada 10
        if ((premiumCount + gratuitoCount) >= ventana) {
            premiumCount = 0;
            gratuitoCount = 0;
        }
    }
    // Esperar a que todos terminen

    // Esperar a que todos los hilos terminen
    for (auto& hilo : hilosClientes) {
        hilo.join();
    }

    std::cout << "Servidor: Todos los clientes han finalizado." << std::endl;
    std::cout << "[SERVIDOR] Todos los clientes han finalizado." << std::endl;
}
int main(int argc, char* argv[]) {
    int numClientes = 0;
    numClientes = atoi(argv[1]);
    comprobarArgumentos(argc, argv);
    contarArchivosEnDirectorio("8-libros-txt/");
    // Crear sistema de pago bloqueante
    std::thread hiloServidorPago(servidorPago);
    // Array de palabras
    std::vector<std::string> diccionario = {"verdad", "amor", "odio", "paz", "vida", "libre","hola", "ola", "sol", "luna"};

    // Creacion de clientes (for)
    crearClientes(diccionario, numClientes);

    // Crear el servidor de busqueda, se le pasa el vector de clientes y el decide cual se ejecuta
    std::thread servidor(servidorBusqueda);
    servidor.join();
    hiloServidorPago.join(); // Desvincular el hilo del servidor de pago

    return 0;
}
