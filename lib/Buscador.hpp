//∗ ∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗
//∗ P r o j e c t : Practica3
//∗
//∗ Program name : Buscador.cpp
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
#ifndef BUSCADOR_HPP
#define BUSCADOR_HPP

#include <iostream>
#include <vector>
#include <string>
#include <mutex>
#include "ResultadoBusqueda.hpp"

class Buscador {
private:
    int id;
    std::string palabra;
    std::vector<ResultadoBusqueda> resultados;


public:
    Buscador(int id, const std::string& palabra);

    int getId() const;
    const std::vector<ResultadoBusqueda>& getResultados() const;
    const std::string& getPalabra() const;

    void operator()(const std::string& nombreArchivo, std::mutex& m);

};

#endif
