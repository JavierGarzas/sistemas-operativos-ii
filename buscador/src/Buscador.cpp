/// ∗∗∗∗∗∗∗∗∗∗∗ ∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗
//∗ Project: Practica2 Sistemas Operativos II
//∗
//∗ Program name: Buscador.cpp
//∗
//∗ Author: Javier Garzás Calero
//∗
//∗ Date created: 10/03/2025
//∗
//∗ Purpose:.
//∗
//∗ Revision History:
//∗
//∗ Date        Author      Ref        Revision
//  21/02/2019  Garzás      1
//∗
//∗
//∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗/

#include "Buscador.hpp"
#include <sstream>
#include <mutex>
#include <condition_variable>

std::mutex mtx;
std::condition_variable cv;
int turno;
Buscador::Buscador(int i, int inicio, int fin, std::string p, std::vector<std::string> &l)
    : id(i), linea_inicial(inicio), linea_final(fin), palabra(p), lineas(l) {}

void Buscador::operator()() {
    for (int i = linea_inicial; i < linea_final; ++i) {
        std::istringstream iss(lineas[i]);
        std::string anterior, actual, siguiente;
        bool hay_actual = static_cast<bool>(iss >> actual);

        while (hay_actual) {
            const bool hay_siguiente = static_cast<bool>(iss >> siguiente);
            if (actual == palabra) {
                std::string contexto = siguiente;
                if (!hay_siguiente) {
                    contexto = "(fin de texto)";
                    if (static_cast<std::size_t>(i + 1) < lineas.size()) {
                        std::istringstream proxima_linea(lineas[i + 1]);
                        proxima_linea >> contexto;
                    }
                }
                resultados_locales.emplace_back(i + 1, anterior, contexto);
            }
            anterior = actual;
            actual = siguiente;
            hay_actual = hay_siguiente;
        }
    }

    std::unique_lock<std::mutex> lock(mtx);
    cv.wait(lock, [this] { return id == turno; });
    for (const auto& resultado : resultados_locales) {
        resultado.imprimir(id, linea_inicial, linea_final, palabra);
    }
    ++turno;
    cv.notify_all();
}
