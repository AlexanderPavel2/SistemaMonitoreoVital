#ifndef LISTA_HISTORIAL_H
#define LISTA_HISTORIAL_H

#include <string>
#include "models/RegistroVital.h"

// =====================================================
// ESTRUCTURA DE DATOS - NODO DE HISTORIAL
//
// TEMA APLICADO: Punteros
// Cada nodo almacena un RegistroVital y apunta al siguiente.
// =====================================================
struct NodoHistorial
{
    RegistroVital dato;
    NodoHistorial *siguiente;
};

// =====================================================
// ESTRUCTURA DE DATOS - LISTA ENLAZADA DE HISTORIAL
//
// TEMA APLICADO: Listas
// Permite almacenar dinámicamente los registros vitales.
//
// TEMA APLICADO: Punteros
// Se usan nodos enlazados mediante NodoHistorial*.
// =====================================================
class ListaHistorial
{
private:
    NodoHistorial *cabeza;
    int cantidad;

public:
    ListaHistorial();
    ~ListaHistorial();

    void agregar(const RegistroVital &registro);
    bool estaVacia() const;
    int obtenerCantidad() const;
    std::string obtenerResumen() const;
    void limpiar();
};

#endif