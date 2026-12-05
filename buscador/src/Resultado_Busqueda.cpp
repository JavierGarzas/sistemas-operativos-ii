/// ∗∗∗∗∗∗∗∗∗∗∗ ∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗
//∗ Project: Practica2 Sistemas Operativos II
//∗
//∗ Program name: Resultado_Busqueda.cpp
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
#include "Resultado_Busqueda.hpp"

Resultado_Busqueda::Resultado_Busqueda(int l, std::string ant, std::string post)
    : linea(l), palabra_anterior(ant), palabra_posterior(post) {}

void Resultado_Busqueda::imprimir(int hilo_id, int inicio, int fin, std::string palabra) const {
    std::cout << "[Hilo " << hilo_id + 1 << " inicio:" << inicio << " – final:" << fin << "] :: línea " << linea
              << " :: ... " << palabra_anterior << " " << palabra << " " <<palabra_posterior << " ..." << std::endl;
}
