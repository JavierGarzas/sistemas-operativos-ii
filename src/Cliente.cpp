//∗ ∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗
//∗ P r o j e c t : Practica3
//∗
//∗ Program name : Cliente.cpp
//∗
//∗ Author : Víctor de Manuel Alhambra y Javier Garzás Calero
//∗ Date created : 10/3/2025
//∗
//∗ Purpose : Clase cliente que representa a un cliente que busca una palabra en varios libros.
//∗
//∗ Revision History :
//∗
//∗ Date            Author          Ref         R e vi si o n
//∗ 13/05/2025      Víctor y Javi    1
//∗
//∗

#include "Cliente.hpp"
#include <iostream>
#include <thread>
#include <vector>
#include "Buscador.hpp"
#include "BuscadorCreditos.hpp" // Ensure this header file exists and defines BuscadorCreditos



// Constructor
Cliente::Cliente(int id,
                 TipoCliente tipo,
                 const std::string& palabra,
                 const std::vector<std::string>& libros,
                 std::counting_semaphore<>& semaforo,
                 std::condition_variable& cvPago,
                 std::queue<SolicitudPago>& colaSolicitudes,
                 std::mutex& mPago)
    : id(id), tipo(tipo), palabra(palabra), libros(libros), semaforo(semaforo), cvPago(cvPago), colaSolicitudes(colaSolicitudes), mPago(mPago) {}


// Operador que se ejecuta como hilo
void Cliente::operator()() {
    std::mutex mutexAcc;

    std::scoped_lock lock(mutexAcceso);  // Control de acceso
    std::cout << "[Cliente " << id << "] realizando búsqueda de \"" << palabra << "\"\n";
    // Lógica de búsqueda simulada
    std::this_thread::sleep_for(std::chrono::milliseconds(500));

    std::vector<std::thread> hilos;
    std::vector<std::unique_ptr<Buscador>> buscadores;
    std::vector<std::unique_ptr<BuscadorCreditos>> buscadoresCreditos;
    std::atomic<bool> solicitudEnCurso = false; // Variable para controlar si hay una solicitud de pago en curso


    switch (TipoCliente(tipo))  // Cambia esto según el tipo de cliente
    {
    case TipoCliente::ILIMITADO:
        for (int i = 0; i < libros.size(); ++i) {
            // Crear un nuevo objeto Buscador dinámicamente con un id único y la palabra que se busca
            auto buscador = std::make_unique<Buscador>(i + 1, palabra);

            // Lanzar un hilo con la referencia al objeto Buscador (usando * para desreferenciar el unique_ptr)
            hilos.emplace_back(std::ref(*buscador), libros[i], std::ref(mutexAcc));

            // Guardar el puntero único en el vector para mantenerlo con vida durante la ejecución del hilo
            buscadores.push_back(std::move(buscador));
        }


        // Esperar a que todos los hilos terminen

        for (auto& hilo : hilos) {
            hilo.join();
        }

        // imprimer resultados

        for (const auto& b : buscadores) {
            for (const auto& r : b->getResultados()) {
                std::cout << "[Cliente " << id << "] Buscador " << b->getId() << " encontró la palabra \"" << palabra << "\" en el libro \"" << r.getNombreArchivo() << "En la linea "<< r.getLinea()<< " :: ..." << r.getPalabraAnterior() << " " << palabra << " " << r.getPalabraPosterior() << "..."<< "\"\n";
            }
        }
        break;

    case TipoCliente::LIMITADO:
        creditos = 30;
        for (int i = 0; i < libros.size(); ++i) {
            // Crear un nuevo objeto Buscador dinámicamente con un id único y la palabra que se busca
            auto buscador = std::make_unique<BuscadorCreditos>(i + 1, palabra);

            // Lanzar un hilo con la referencia al objeto Buscador (usando * para desreferenciar el unique_ptr)
            hilos.emplace_back(std::ref(*buscador), libros[i], std::ref(mutexAcc), std::ref(creditos), false, std::ref(cvPago), std::ref(colaSolicitudes), std::ref(mPago), std::ref(solicitudEnCurso));

            // Guardar el puntero único en el vector para mantenerlo con vida durante la ejecución del hilo
            buscadoresCreditos.push_back(std::move(buscador));
        }


        // Esperar a que todos los hilos terminen

        for (auto& hilo : hilos) {
            hilo.join();
        }

        // imprimir resultados

        for (const auto& b : buscadoresCreditos) {
            for (const auto& r : b->getResultados()) {
                std::cout << "[Cliente " << id << "] Buscador " << b->getId() << " encontró la palabra \"" << palabra << "\" en el libro \"" << r.getNombreArchivo() << "En la linea "<< r.getLinea()<< " :: ..." << r.getPalabraAnterior() << " " << palabra << " " << r.getPalabraPosterior() << "..."<< "\"\n";
            }
        }
        break;

    case TipoCliente::GRATUITO:
        // Inicializar los créditos
        creditos = 15;  // Por ejemplo, 15 créditos para el cliente gratuito
        for (int i = 0; i < libros.size(); ++i) {
            // Crear un nuevo objeto Buscador dinámicamente con un id único y la palabra que se busca
            auto buscador = std::make_unique<BuscadorCreditos>(i + 1, palabra);

            // Lanzar un hilo con la referencia al objeto Buscador (usando * para desreferenciar el unique_ptr)
            hilos.emplace_back(std::ref(*buscador), libros[i], std::ref(mutexAcc), std::ref(creditos), true, std::ref(cvPago), std::ref(colaSolicitudes), std::ref(mPago), std::ref(solicitudEnCurso));

            // Guardar el puntero único en el vector para mantenerlo con vida durante la ejecución del hilo
            buscadoresCreditos.push_back(std::move(buscador));
        }


        // Esperar a que todos los hilos terminen

        for (auto& hilo : hilos) {
            hilo.join();
        }

        // imprimer resultados
        //Meter en un método
        for (const auto& b : buscadoresCreditos) {
            for (const auto& r : b->getResultados()) {
                std::cout << "[Cliente " << id << "] Buscador " << b->getId() << " encontró la palabra \"" << palabra << "\" en el libro \"" << r.getNombreArchivo() << "En la linea "<< r.getLinea()<< " :: ..." << r.getPalabraAnterior() << " " << palabra << " " << r.getPalabraPosterior() << "..."<< "\"\n";
            }
        }
        if (creditos <= 0) {
            std::cout << "[Cliente " << id << "] Se ha quedado sin créditos." << std::endl;
        } else {
            std::cout << "[Cliente " << id << "] Créditos restantes: " << creditos.load() << std::endl;
        }
        break;

    default:
        break;
    }
    std::this_thread::sleep_for(std::chrono::seconds(3));
    semaforo.release();  // Libera el semáforo
}

// Getters
int Cliente::getId() const {
    return id;
}

TipoCliente Cliente::getTipo() const {
    return tipo;
}

std::string Cliente::getPalabra() const {
    return palabra;
}

std::vector<std::string> Cliente::getLibros() const {
    return libros;
}
