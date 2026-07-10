#ifndef PILA_ALERTAS_H
#define PILA_ALERTAS_H

#include <string>
#include "models/Alerta.h"

// =====================================================
// ESTRUCTURA DE DATOS - NODO DE ALERTA
//
// TEMA APLICADO: Punteros
// Cada nodo apunta al siguiente nodo de la pila.
// =====================================================
struct NodoAlerta
{
    Alerta dato;
    NodoAlerta *siguiente;
};

// =====================================================
// ESTRUCTURA DE DATOS - PILA DE ALERTAS
//
// TEMA APLICADO: Pilas
// La pila trabaja bajo el principio LIFO:
// Last In, First Out.
// La última alerta ingresada será la primera en mostrarse.
//
// TEMA APLICADO: Punteros
// Se usa NodoAlerta* cima para controlar la parte superior.
// =====================================================
class PilaAlertas
{
private:
    NodoAlerta *cima;
    int cantidad;

public:
    PilaAlertas();
    ~PilaAlertas();

    void apilar(const Alerta &alerta);
    bool estaVacia() const;
    int obtenerCantidad() const;
    std::string obtenerResumen(int limite = 10) const;
    void limpiar();
};

#endif