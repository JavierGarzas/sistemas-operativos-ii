//∗ ∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗
//∗ P r o j e c t : Practica3
//∗
//∗ Program name : SolicitudPago.hpp
//∗
//∗ Author : Víctor de Manuel Alhambra y Javier Garzás Calero
//∗ Date created : 10/3/2025
//∗
//∗ Purpose : Estructura que representa una solicitud de pago de créditos.
//∗
//∗ Revision History :
//∗
//∗ Date            Author          Ref         R e vi si o n
//∗ 13/05/2025      Víctor y Javi    1
//∗
//∗
#ifndef PAGO_HPP
#define PAGO_HPP

#include <condition_variable>
#include <atomic>

// Estructura que representa una solicitud de pago de créditos
struct SolicitudPago {
    int clienteId;  // ID del cliente que solicita el crédito
    std::condition_variable* cv; // Para notificar al cliente cuando se le asignan créditos
    std::atomic<int>* creditos;  // Puntero al contador de créditos del cliente
};

#endif // PAGO_HPP
