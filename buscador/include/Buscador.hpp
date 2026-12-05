#ifndef BUSCADOR_HPP
#define BUSCADOR_HPP

#include <string>
#include <vector>
#include "Resultado_Busqueda.hpp"

class Buscador {
private:
    int id;
    int linea_inicial;
    int linea_final;
    std::string palabra;
    std::vector<std::string> &lineas;
    std::vector<Resultado_Busqueda> resultados_locales;

public:
    // Constructor
    Buscador(int i, int inicio, int fin, std::string p, std::vector<std::string> &l);

    // Método que se ejecuta en cada hilo
    void operator()();
};

#endif
