//∗ ∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗
//∗ P r o j e c t : Practica3
//∗
//∗ Program name : Resultado Busqueda.cpp
//∗
//∗ Author : Víctor de Manuel Alhambra y Javier Garzás Calero
//∗ Date created : 10/3/2025
//∗
//∗ Purpose : Estructura que representa un resultado de búsqueda en un libro.
//∗
//∗ Revision History :
//∗
//∗ Date            Author          Ref         R e vi si o n
//∗ 13/05/2025      Víctor y Javi    1
//∗
//∗
#include "ResultadoBusqueda.hpp"

ResultadoBusqueda::ResultadoBusqueda(int linea, const std::string& anterior, const std::string& posterior,const std::string& nombreArchivo)
    : linea(linea), palabraAnterior(anterior), palabraPosterior(posterior), nombreArchivo(nombreArchivo) {}

int ResultadoBusqueda::getLinea() const {
    return linea;
}

std::string ResultadoBusqueda::getPalabraAnterior() const {
    return palabraAnterior;
}

std::string ResultadoBusqueda::getPalabraPosterior() const {
    return palabraPosterior;
}

std::string ResultadoBusqueda::getNombreArchivo() const {
    return nombreArchivo;
}
