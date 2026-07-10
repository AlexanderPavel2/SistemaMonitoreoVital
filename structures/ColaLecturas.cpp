#include "structures/ColaLecturas.h"

// =====================================================
// CONSTRUCTOR DE LA COLA
//
// TEMA APLICADO: Punteros
// frente y fin empiezan como nullptr porque la cola está vacía.
// =====================================================
ColaLecturas::ColaLecturas()
{
    frente = nullptr;
    fin = nullptr;
    cantidad = 0;
}

// =====================================================
// DESTRUCTOR DE LA COLA
//
// TEMA APLICADO: Punteros
// Se libera la memoria dinámica creada con new.
// =====================================================
ColaLecturas::~ColaLecturas()
{
    limpiar();
}

// =====================================================
// ENCOLAR LECTURA
//
// TEMA APLICADO: Colas
// Inserta una lectura al final de la cola.
//
// TEMA APLICADO: Punteros
// Se crea un nodo y se enlaza al final.
// =====================================================
void ColaLecturas::encolar(const RegistroVital &registro)
{
    NodoLectura *nuevoNodo = new NodoLectura;
    nuevoNodo->dato = registro;
    nuevoNodo->siguiente = nullptr;

    if (estaVacia())
    {
        frente = nuevoNodo;
        fin = nuevoNodo;
    }
    else
    {
        fin->siguiente = nuevoNodo;
        fin = nuevoNodo;
    }

    cantidad++;
}

// =====================================================
// DESENCOLAR LECTURA
//
// TEMA APLICADO: Colas
// Extrae la lectura que está al frente.
//
// TEMA APLICADO: Punteros
// Se elimina el nodo frontal y se libera memoria.
// =====================================================
bool ColaLecturas::desencolar(RegistroVital &registro)
{
    if (estaVacia())
    {
        return false;
    }

    NodoLectura *temporal = frente;
    registro = temporal->dato;

    frente = frente->siguiente;

    if (frente == nullptr)
    {
        fin = nullptr;
    }

    delete temporal;
    cantidad--;

    return true;
}

// =====================================================
// VERIFICAR SI LA COLA ESTÁ VACÍA
// =====================================================
bool ColaLecturas::estaVacia() const
{
    return frente == nullptr;
}

// =====================================================
// OBTENER CANTIDAD DE LECTURAS PENDIENTES
// =====================================================
int ColaLecturas::obtenerCantidad() const
{
    return cantidad;
}

// =====================================================
// LIMPIAR COLA
//
// TEMA APLICADO: Punteros
// Se recorre nodo por nodo y se libera memoria con delete.
// =====================================================
void ColaLecturas::limpiar()
{
    while (frente != nullptr)
    {
        NodoLectura *temporal = frente;
        frente = frente->siguiente;
        delete temporal;
    }

    fin = nullptr;
    cantidad = 0;
}