#include "structures/ListaHistorial.h"

#include <sstream>
#include <iomanip>

// =====================================================
// CONSTRUCTOR DE LISTA
//
// TEMA APLICADO: Punteros
// La cabeza inicia en nullptr porque la lista está vacía.
// =====================================================
ListaHistorial::ListaHistorial()
{
    cabeza = nullptr;
    cantidad = 0;
}

// =====================================================
// DESTRUCTOR DE LISTA
//
// TEMA APLICADO: Punteros
// Se libera la memoria dinámica usada por los nodos.
// =====================================================
ListaHistorial::~ListaHistorial()
{
    limpiar();
}

// =====================================================
// AGREGAR REGISTRO AL HISTORIAL
//
// TEMA APLICADO: Listas
// Inserta un nuevo registro al final de la lista.
//
// TEMA APLICADO: Punteros
// Se usa new para crear un nodo y enlazarlo.
// =====================================================
void ListaHistorial::agregar(const RegistroVital &registro)
{
    NodoHistorial *nuevoNodo = new NodoHistorial;
    nuevoNodo->dato = registro;
    nuevoNodo->siguiente = nullptr;

    if (estaVacia())
    {
        cabeza = nuevoNodo;
    }
    else
    {
        NodoHistorial *actual = cabeza;

        while (actual->siguiente != nullptr)
        {
            actual = actual->siguiente;
        }

        actual->siguiente = nuevoNodo;
    }

    cantidad++;
}

// =====================================================
// VERIFICAR SI LA LISTA ESTÁ VACÍA
// =====================================================
bool ListaHistorial::estaVacia() const
{
    return cabeza == nullptr;
}

// =====================================================
// OBTENER CANTIDAD DE REGISTROS
// =====================================================
int ListaHistorial::obtenerCantidad() const
{
    return cantidad;
}

// =====================================================
// OBTENER RESUMEN DEL HISTORIAL
//
// TEMA APLICADO: Listas
// Recorre la lista desde la cabeza hasta el final.
//
// TEMA APLICADO: Cadenas
// Construye un resumen textual con stringstream.
// =====================================================
std::string ListaHistorial::obtenerResumen() const
{
    if (estaVacia())
    {
        return "No hay registros en la lista enlazada de historial.";
    }

    std::stringstream resumen;
    NodoHistorial *actual = cabeza;
    int contador = 1;

    resumen << "HISTORIAL EN LISTA ENLAZADA\n\n";

    while (actual != nullptr)
    {
        resumen << "Registro #" << contador << "\n";
        resumen << "Paciente: " << actual->dato.nombrePaciente
                << " (" << actual->dato.codigoPaciente << ")\n";
        resumen << "BPM: " << actual->dato.bpm << "\n";
        resumen << "SpO2: " << std::fixed << std::setprecision(1)
                << actual->dato.spo2 << "%\n";
        resumen << "Temperatura: " << std::fixed << std::setprecision(1)
                << actual->dato.temperatura << " C\n";
        resumen << "Estado: " << actual->dato.estado << "\n";
        resumen << "Tendencia: " << actual->dato.tendencia << "\n";
        resumen << "Fecha/Hora: " << actual->dato.fechaHora << "\n";
        resumen << "-----------------------------\n";

        actual = actual->siguiente;
        contador++;
    }

    resumen << "\nTotal de registros en lista: " << cantidad;

    return resumen.str();
}

// =====================================================
// LIMPIAR LISTA
//
// TEMA APLICADO: Punteros
// Recorre la lista y libera cada nodo con delete.
// =====================================================
void ListaHistorial::limpiar()
{
    while (cabeza != nullptr)
    {
        NodoHistorial *temporal = cabeza;
        cabeza = cabeza->siguiente;
        delete temporal;
    }

    cantidad = 0;
}