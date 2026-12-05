#include <algorithm>
#include <stdexcept>
#include <iostream>
#include <fstream>
#include <vector>
#include <thread>
#include <mutex>
#include <sstream>
#include <condition_variable>
#include "Buscador.hpp"
#include "Resultado_Busqueda.hpp"

using namespace std;

int main(int argc, char *argv[]) {
    if (argc != 4) {
        cerr << "Uso: " << argv[0] << " <archivo> <palabra> <num_hilos>" << endl;
        return 1;
    }

    std::string nom_fichero = argv[1];
    std::string palabra = argv[2];
    int num_hilos;
    try {
        size_t caracteres_leidos = 0;
        num_hilos = stoi(argv[3], &caracteres_leidos);
        if (argv[3][caracteres_leidos] != '\0' || num_hilos < 1) {
            throw invalid_argument("numero de hilos no valido");
        }
    } catch (const logic_error&) {
        cerr << "El numero de hilos debe ser un entero positivo." << endl;
        return 1;
    }
    std::string directorio = "Libros/";
    std::ifstream fichero(directorio + nom_fichero);
    if (!fichero) {
        cerr << "Error al abrir el archivo: " << nom_fichero << endl;
        return 1;
    }

    std::vector<string> lineas;
    std::string linea;
    while (getline(fichero, linea)) {
        lineas.push_back(linea);
    }
    fichero.close();

    int num_lineas = lineas.size();
    if (num_lineas == 0) {
        return 0;
    }
    num_hilos = min(num_hilos, num_lineas);
    int fragmento = num_lineas / num_hilos;
    std::vector<thread> hilos;

    for (int i = 0; i < num_hilos; ++i) {
        int inicio = i * fragmento;
        int fin = (i == num_hilos - 1) ? num_lineas : (i + 1) * fragmento;
        hilos.emplace_back(Buscador(i, inicio, fin, palabra, ref(lineas)));
    }

    for (auto &hilo : hilos) {
        hilo.join();
    }

    return 0;
}
