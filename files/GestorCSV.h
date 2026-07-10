#ifndef GESTOR_CSV_H
#define GESTOR_CSV_H

#include <string>
#include <vector>

#include "models/RegistroVital.h"

// =====================================================
// FILES - GESTOR CSV
//
// TEMA APLICADO: Files
// Esta clase se encarga de guardar y leer archivos CSV.
//
// TEMA APLICADO: Vectores
// Recibe y devuelve registros almacenados en vector.
//
// TEMA APLICADO: Estructuras
// Trabaja con struct RegistroVital.
// =====================================================
class GestorCSV
{
private:
    std::vector<std::string> dividirLinea(const std::string &linea, char separador);

public:
    bool guardarHistorial(
        const std::string &rutaArchivo,
        const std::vector<RegistroVital> &historial,
        std::string &mensaje
    );

    bool cargarHistorial(
        const std::string &rutaArchivo,
        std::vector<RegistroVital> &historial,
        std::string &mensaje
    );
};

#endif