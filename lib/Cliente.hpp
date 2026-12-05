//∗ ∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗
//∗ P r o j e c t : Practica3
//∗
//∗ Program name : Cliente.hpp
//∗
//∗ Author : Víctor de Manuel Alhambra y Javier Garzás Calero
//∗ Date created : 10/3/2025
//∗
//∗ Purpose :
//∗
//∗ Revision History :
//∗
//∗ Date            Author          Ref         R e vi si o n
//∗ 13/05/2025      Víctor y Javi    1
//∗
//∗

#ifndef CLIENTE_HPP
#define CLIENTE_HPP

#include <string>
#include <vector>
#include <mutex>
#include <semaphore>
#include <atomic>
#include <queue>
#include <SolicitudPago.hpp>

enum class TipoCliente {
    GRATUITO,
    ILIMITADO,
    LIMITADO
};

class Cliente {
public:
    // Constructor
    Cliente(int id,
            TipoCliente tipo,
            const std::string& palabra,
            const std::vector<std::string>& libros,
            std::counting_semaphore<>& semaforo,
            std::condition_variable& cvPago,
            std::queue<SolicitudPago>& colaSolicitudes,
            std::mutex& mPago);

    // Operador para ejecutar la lógica del cliente en un hilo
    void operator()();

    // Getters
    int getId() const;
    TipoCliente getTipo() const;
    std::string getPalabra() const;
    std::vector<std::string> getLibros() const;



private:
    int id;
    TipoCliente tipo;
    std::string palabra;
    std::vector<std::string> libros;
    std::counting_semaphore<>& semaforo;

    // Atributos internos del cliente
    std::atomic<int> creditos{0};  // Variable atómica para los créditos
    std::mutex mutexAcceso;        // Mutex para control de acceso
    std::mutex mutexCreditos;      // Mutex para control de créditos

    //Atributos para el sistema de pago
    std::condition_variable& cvPago; // Variable de condición para el pago
    std::queue<SolicitudPago>& colaSolicitudes; // Cola de solicitudes de pago
    std::mutex& mPago; // Mutex para la cola de solicitudes de pago
};

#endif
