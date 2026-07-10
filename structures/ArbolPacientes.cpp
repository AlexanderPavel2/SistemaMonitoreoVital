#include "structures/ArbolPacientes.h"

#include <sstream>

// =====================================================
// CONSTRUCTOR DEL ÁRBOL
// =====================================================
ArbolPacientes::ArbolPacientes()
{
    raiz = nullptr;
    cantidad = 0;
}

// =====================================================
// DESTRUCTOR DEL ÁRBOL
// Libera la memoria dinámica de todos los nodos.
// =====================================================
ArbolPacientes::~ArbolPacientes()
{
    limpiar();
}

// =====================================================
// INSERTAR RECURSIVO
//
// TEMA APLICADO: Árboles + Recursividad + Punteros
// Si el código es menor, va a la izquierda.
// Si el código es mayor, va a la derecha.
// =====================================================
NodoPaciente* ArbolPacientes::insertarRecursivo(NodoPaciente *actual, const Paciente &paciente)
{
    if (actual == nullptr)
    {
        NodoPaciente *nuevoNodo = new NodoPaciente;
        nuevoNodo->dato = paciente;
        nuevoNodo->izquierda = nullptr;
        nuevoNodo->derecha = nullptr;
        cantidad++;
        return nuevoNodo;
    }

    if (paciente.codigo < actual->dato.codigo)
    {
        actual->izquierda = insertarRecursivo(actual->izquierda, paciente);
    }
    else if (paciente.codigo > actual->dato.codigo)
    {
        actual->derecha = insertarRecursivo(actual->derecha, paciente);
    }

    return actual;
}

// =====================================================
// INSERTAR PACIENTE EN EL ÁRBOL
// =====================================================
void ArbolPacientes::insertar(const Paciente &paciente)
{
    raiz = insertarRecursivo(raiz, paciente);
}

// =====================================================
// BUSCAR RECURSIVO
//
// TEMA APLICADO: Árboles + Cadenas
// Compara códigos usando std::string.
// =====================================================
Paciente* ArbolPacientes::buscarRecursivo(NodoPaciente *actual, const std::string &codigo)
{
    if (actual == nullptr)
    {
        return nullptr;
    }

    if (codigo == actual->dato.codigo)
    {
        return &actual->dato;
    }

    if (codigo < actual->dato.codigo)
    {
        return buscarRecursivo(actual->izquierda, codigo);
    }

    return buscarRecursivo(actual->derecha, codigo);
}

// =====================================================
// BUSCAR PACIENTE POR CÓDIGO
// =====================================================
Paciente* ArbolPacientes::buscar(const std::string &codigo)
{
    return buscarRecursivo(raiz, codigo);
}

// =====================================================
// RECORRIDO INORDEN RECURSIVO
//
// TEMA APLICADO: Árboles
// Muestra los pacientes ordenados por código.
// =====================================================
void ArbolPacientes::recorridoInOrdenRecursivo(NodoPaciente *actual, std::string &resultado) const
{
    if (actual == nullptr)
    {
        return;
    }

    recorridoInOrdenRecursivo(actual->izquierda, resultado);

    resultado += "Código: " + actual->dato.codigo + "\n";
    resultado += "Nombre: " + actual->dato.nombre + "\n";
    resultado += "Edad: " + std::to_string(actual->dato.edad) + "\n";
    resultado += "Distrito: " + actual->dato.distrito + "\n";
    resultado += "-----------------------------\n";

    recorridoInOrdenRecursivo(actual->derecha, resultado);
}

// =====================================================
// MOSTRAR PACIENTES ORDENADOS
// =====================================================
std::string ArbolPacientes::mostrarInOrden() const
{
    if (estaVacio())
    {
        return "No hay pacientes registrados en el árbol.";
    }

    std::string resultado = "PACIENTES EN ÁRBOL BINARIO\n\n";
    recorridoInOrdenRecursivo(raiz, resultado);
    resultado += "\nTotal de pacientes en árbol: " + std::to_string(cantidad);

    return resultado;
}

// =====================================================
// VERIFICAR SI EL ÁRBOL ESTÁ VACÍO
// =====================================================
bool ArbolPacientes::estaVacio() const
{
    return raiz == nullptr;
}

// =====================================================
// OBTENER CANTIDAD DE PACIENTES
// =====================================================
int ArbolPacientes::obtenerCantidad() const
{
    return cantidad;
}

// =====================================================
// LIMPIAR RECURSIVO
//
// TEMA APLICADO: Punteros
// Libera memoria con delete.
// =====================================================
void ArbolPacientes::limpiarRecursivo(NodoPaciente *actual)
{
    if (actual == nullptr)
    {
        return;
    }

    limpiarRecursivo(actual->izquierda);
    limpiarRecursivo(actual->derecha);

    delete actual;
}

// =====================================================
// LIMPIAR ÁRBOL
// =====================================================
void ArbolPacientes::limpiar()
{
    limpiarRecursivo(raiz);
    raiz = nullptr;
    cantidad = 0;
}