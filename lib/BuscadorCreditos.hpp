//∗ ∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗
//∗ P r o j e c t : Practica3
//∗
//∗ Program name : BuscadorCreditos.cpp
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
#ifndef BUSCADORCREDITOS_HPP
#define BUSCADORCREDITOS_HPP

#include <iostream>
#include <vector>
#include <string>
#include <mutex>
#include <atomic>
#include <condition_variable>
#include "ResultadoBusqueda.hpp"
#include "SolicitudPago.hpp"
#include <queue>


class BuscadorCreditos {
private:
    int id;
    std::string palabra;
    std::vector<ResultadoBusqueda> resultados;


public:
    BuscadorCreditos(int id, const std::string& palabra);

    int getId() const;
    const std::vector<ResultadoBusqueda>& getResultados() const;
    const std::string& getPalabra() const;

    void operator()(const std::string& nombreArchivo, std::mutex& m, std::atomic<int>& creditos, bool esGratuito, std::condition_variable& cvPago, std::queue<SolicitudPago>& colaSolicitudes, std::mutex& mPago, std::atomic<bool>& solicitudEnCurso);

};

#endif
