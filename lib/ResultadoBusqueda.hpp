//∗ ∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗∗
//∗ P r o j e c t : Practica3
//∗
//∗ Program name : ResultadoBusqueda.hpp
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
#ifndef RESULTADOBUSQUEDA_HPP
#define RESULTADOBUSQUEDA_HPP

#include <string>

class ResultadoBusqueda {
private:
    int linea;
    std::string palabraAnterior;
    std::string palabraPosterior;
    std::string nombreArchivo;

public:
    ResultadoBusqueda(int linea, const std::string& anterior, const std::string& posterior, const std::string& nombreArchivo);

    int getLinea() const;
    std::string getPalabraAnterior() const;
    std::string getPalabraPosterior() const;
    std::string getNombreArchivo() const;
};

#endif
