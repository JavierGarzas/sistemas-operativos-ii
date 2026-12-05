//∗ ∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗
//∗ P r o j e c t : Practica3
//∗
//∗ Program name : Buscador.cpp
//∗
//∗ Author : Víctor de Manuel Alhambra y Javier Garzás Calero
//∗ Date created : 10/3/2025
//∗
//∗ Purpose : Se encarga de buscar una palabra en un libro y devolver los resultados.
//∗
//∗ Revision History :
//∗
//∗ Date            Author          Ref         R e vi si o n
//∗ 13/05/2025      Víctor y Javi    1
//∗
//∗
#include "Buscador.hpp"
#include <fstream>
#include <sstream>
#include <mutex>


Buscador::Buscador(int id, const std::string& palabra)
    : id(id), palabra(palabra) {}

void Buscador::operator()(const std::string& nombreArchivo, std::mutex& m) {

    std::ifstream archivo(nombreArchivo);
    if (!archivo) {
        std::cerr << "Error al abrir el archivo: " << nombreArchivo << std::endl;
        return;
    }

    std::string linea, palabraAnterior, palabraPosterior;
    int numLinea = 0;

    while (std::getline(archivo, linea)) {
        numLinea++;
        std::istringstream separadorPalabras(linea); //istringstream para separar las palabras de la línea
        std::string palabraActual, anterior;

        // Recorrer las palabras de la línea
        while (separadorPalabras >> palabraActual) {
            // Si la palabra actual es la buscada, guardar la anterior y la posterior si existe
            //Usamos un mutex para evitar problemas de condiciones de carrera los resultados
            if (palabraActual == palabra) {
                palabraAnterior = anterior;
                if (separadorPalabras >> palabraPosterior) {
                    std::lock_guard<std::mutex> lock(m);
                    resultados.push_back(ResultadoBusqueda(numLinea, palabraAnterior, palabraPosterior, nombreArchivo));
                } else {
                    std::lock_guard<std::mutex> lock(m);
                    resultados.push_back(ResultadoBusqueda(numLinea, palabraAnterior, "N/A", nombreArchivo));
                }
            }
            // Guardar la palabra actual para la siguiente iteración en caso de no ser la buscada
            anterior = palabraActual;
        }

    }
}

int Buscador::getId() const {
    return id;
}
const std::vector<ResultadoBusqueda>& Buscador::getResultados() const {
    return resultados;
}

const std::string& Buscador::getPalabra() const {
    return palabra;
}
