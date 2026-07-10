#ifndef ARBOL_PACIENTES_H
#define ARBOL_PACIENTES_H

#include <string>
#include "models/Paciente.h"

// =====================================================
// ESTRUCTURA DE DATOS - NODO DE ÁRBOL
//
// TEMA APLICADO: Punteros
// Cada nodo tiene un paciente y dos punteros:
// izquierda y derecha.
// =====================================================
struct NodoPaciente
{
    Paciente dato;
    NodoPaciente *izquierda;
    NodoPaciente *derecha;
};

// =====================================================
// ESTRUCTURA DE DATOS - ÁRBOL BINARIO DE PACIENTES
//
// TEMA APLICADO: Árboles
// Los pacientes se organizan por código.
//
// TEMA APLICADO: Punteros
// Se enlazan nodos usando izquierda y derecha.
//
// TEMA APLICADO: Recursividad
// Se usa para insertar, buscar y recorrer.
// =====================================================
class ArbolPacientes
{
private:
    NodoPaciente *raiz;
    int cantidad;

    NodoPaciente* insertarRecursivo(NodoPaciente *actual, const Paciente &paciente);
    Paciente* buscarRecursivo(NodoPaciente *actual, const std::string &codigo);
    void recorridoInOrdenRecursivo(NodoPaciente *actual, std::string &resultado) const;
    void limpiarRecursivo(NodoPaciente *actual);

public:
    ArbolPacientes();
    ~ArbolPacientes();

    void insertar(const Paciente &paciente);
    Paciente* buscar(const std::string &codigo);
    std::string mostrarInOrden() const;
    bool estaVacio() const;
    int obtenerCantidad() const;
    void limpiar();
};

#endif