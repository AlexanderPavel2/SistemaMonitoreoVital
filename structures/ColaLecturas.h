#ifndef COLA_LECTURAS_H
#define COLA_LECTURAS_H

#include "models/RegistroVital.h"

// =====================================================
// ESTRUCTURA DE DATOS - NODO DE COLA
//
// TEMA APLICADO: Punteros
// Cada nodo almacena un RegistroVital y apunta al siguiente.
// =====================================================
struct NodoLectura
{
    RegistroVital dato;
    NodoLectura *siguiente;
};

// =====================================================
// ESTRUCTURA DE DATOS - COLA DE LECTURAS
//
// TEMA APLICADO: Colas
// La cola trabaja bajo el principio FIFO:
// First In, First Out.
// La primera lectura que ingresa será la primera en procesarse.
//
// TEMA APLICADO: Punteros
// Se usan los punteros frente y fin para controlar la cola.
// =====================================================
class ColaLecturas
{
private:
    NodoLectura *frente;
    NodoLectura *fin;
    int cantidad;

public:
    ColaLecturas();
    ~ColaLecturas();

    void encolar(const RegistroVital &registro);
    bool desencolar(RegistroVital &registro);
    bool estaVacia() const;
    int obtenerCantidad() const;
    void limpiar();
};

#endif