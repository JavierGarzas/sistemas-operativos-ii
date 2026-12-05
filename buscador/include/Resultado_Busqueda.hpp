#ifndef RESULTADO_BUSQUEDA_HPP
#define RESULTADO_BUSQUEDA_HPP

#include <iostream>
#include <mutex>

class Resultado_Busqueda {
public:
    int linea;
    std::string palabra_anterior;
    std::string palabra_posterior;

    Resultado_Busqueda(int l, std::string ant, std::string post);
    void imprimir(int hilo_id, int inicio, int fin ,std::string palabra) const;

private:
    static std::mutex mtx;
};

#endif
