#include "structures/PilaAlertas.h"

#include <sstream>

// =====================================================
// CONSTRUCTOR DE LA PILA
//
// TEMA APLICADO: Punteros
// La cima inicia en nullptr porque la pila empieza vacía.
// =====================================================
PilaAlertas::PilaAlertas()
{
    cima = nullptr;
    cantidad = 0;
}

// =====================================================
// DESTRUCTOR DE LA PILA
//
// TEMA APLICADO: Punteros
// Se libera la memoria dinámica creada con new.
// =====================================================
PilaAlertas::~PilaAlertas()
{
    limpiar();
}

// =====================================================
// APILAR ALERTA
//
// TEMA APLICADO: Pilas
// Inserta una alerta en la cima.
//
// TEMA APLICADO: Punteros
// Se crea un nuevo nodo con new y se enlaza con la cima.
// =====================================================
void PilaAlertas::apilar(const Alerta &alerta)
{
    NodoAlerta *nuevoNodo = new NodoAlerta;
    nuevoNodo->dato = alerta;
    nuevoNodo->siguiente = cima;

    cima = nuevoNodo;
    cantidad++;
}

// =====================================================
// VERIFICAR SI LA PILA ESTÁ VACÍA
// =====================================================
bool PilaAlertas::estaVacia() const
{
    return cima == nullptr;
}

// =====================================================
// OBTENER CANTIDAD DE ALERTAS
// =====================================================
int PilaAlertas::obtenerCantidad() const
{
    return cantidad;
}

// =====================================================
// MOSTRAR RESUMEN DE ALERTAS
//
// TEMA APLICADO: Pilas
// Se muestra desde la cima hacia abajo.
//
// TEMA APLICADO: Cadenas
// Se construye un texto con los datos de cada alerta.
// =====================================================
std::string PilaAlertas::obtenerResumen(int limite) const
{
    if (estaVacia())
    {
        return "No hay alertas registradas.";
    }

    std::stringstream resumen;
    NodoAlerta *actual = cima;
    int contador = 0;

    resumen << "ULTIMAS ALERTAS REGISTRADAS\n\n";

    while (actual != nullptr && contador < limite)
    {
        resumen << "Alerta #" << contador + 1 << "\n";
        resumen << "Paciente: " << actual->dato.codigoPaciente << "\n";
        resumen << "Nivel: " << actual->dato.nivel << "\n";
        resumen << "Mensaje: " << actual->dato.mensaje << "\n";
        resumen << "Fecha/Hora: " << actual->dato.fechaHora << "\n";
        resumen << "-----------------------------\n";

        actual = actual->siguiente;
        contador++;
    }

    resumen << "\nTotal de alertas en pila: " << cantidad;

    return resumen.str();
}

// =====================================================
// LIMPIAR PILA
//
// TEMA APLICADO: Punteros
// Se recorre nodo por nodo y se libera memoria con delete.
// =====================================================
void PilaAlertas::limpiar()
{
    while (cima != nullptr)
    {
        NodoAlerta *temporal = cima;
        cima = cima->siguiente;
        delete temporal;
    }

    cantidad = 0;
}