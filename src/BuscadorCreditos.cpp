//∗ ∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗
//∗ P r o j e c t : Practica3
//∗
//∗ Program name : BuscadorCreditos.cpp
//∗
//∗ Author : Víctor de Manuel Alhambra y Javier Garzás Calero
//∗ Date created : 10/3/2025
//∗
//∗ Purpose : Se encarga de buscar una palabra en un libro y devolver los resultados teniendo en cuenta el credito del cliente.
//∗
//∗ Revision History :
//∗
//∗ Date            Author          Ref         R e vi si o n
//∗ 13/05/2025      Víctor y Javi    1
//∗
//∗
#include "BuscadorCreditos.hpp"
#include <fstream>
#include <sstream>
#include <mutex>


BuscadorCreditos::BuscadorCreditos(int id, const std::string& palabra)
    : id(id), palabra(palabra) {}

void BuscadorCreditos::operator()(const std::string& nombreArchivo, std::mutex& m, std::atomic<int>& creditos, bool esGratuito, std::condition_variable& cvPago, std::queue<SolicitudPago>& colaSolicitudes, std::mutex& mPago, std::atomic<bool>& solicitudEnCurso) {

    std::ifstream archivo(nombreArchivo);
    if (!archivo) {
        std::cerr << "Error al abrir el archivo: " << nombreArchivo << std::endl;
        return;
    }

    std::string linea, palabraAnterior, palabraPosterior;
    int numLinea = 0;
    std::condition_variable cvLocal;
    std::mutex mLocal;

    while (std::getline(archivo, linea)) {
        numLinea++;
        std::istringstream separadorPalabras(linea); //istringstream para separar las palabras de la línea
        std::string palabraActual, anterior;
        std::mutex mLocal;
        if(creditos <= 0 && esGratuito){
            return;
        }

        // Recorrer las palabras de la línea
        while (separadorPalabras >> palabraActual) {
            // Si la palabra actual es la buscada, guardar la anterior y la posterior si existe
            //Usamos un mutex para evitar problemas de condiciones de carrera los resultados
            if(creditos <= 0 && esGratuito){
                return;
            }
            if (creditos <= 0 && !esGratuito) {
                {
                    std::lock_guard<std::mutex> lock(mLocal);
                    if (!solicitudEnCurso) {
                        solicitudEnCurso = true; // Marcar que ya se ha hecho una solicitud

                        {
                            std::lock_guard<std::mutex> lockPago(mPago);
                            colaSolicitudes.push(SolicitudPago{ id, &cvLocal, &creditos });
                        }

                        cvPago.notify_one(); // Notificar al servidor
                    }
                }

                // Esperar a que haya créditos disponibles
                std::unique_lock<std::mutex> lock(mLocal);
                cvLocal.wait(lock, [&creditos]() { return creditos > 0; });
            }
            if (palabraActual == palabra) {
                creditos--;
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

int BuscadorCreditos::getId() const {
    return id;
}
const std::vector<ResultadoBusqueda>& BuscadorCreditos::getResultados() const {
    return resultados;
}

const std::string& BuscadorCreditos::getPalabra() const {
    return palabra;
}
