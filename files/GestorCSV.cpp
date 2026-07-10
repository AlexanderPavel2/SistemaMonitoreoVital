#include "files/GestorCSV.h"

// =====================================================
// FILES - IMPLEMENTACIÓN DEL GESTOR CSV
// Aquí se aplica lectura y escritura de archivos.
// =====================================================

#include <fstream>
#include <sstream>
#include <filesystem>

// =====================================================
// DIVIDIR LÍNEA CSV
//
// TEMA APLICADO: Cadenas
// Divide una línea del archivo usando comas.
// =====================================================
std::vector<std::string> GestorCSV::dividirLinea(const std::string &linea, char separador)
{
    std::vector<std::string> partes;
    std::stringstream ss(linea);
    std::string dato;

    while (std::getline(ss, dato, separador))
    {
        partes.push_back(dato);
    }

    return partes;
}

// =====================================================
// GUARDAR HISTORIAL EN CSV
//
// TEMA APLICADO: Files
// Se usa ofstream para escribir en un archivo.
//
// TEMA APLICADO: Vectores
// Recorre el vector historial.
//
// TEMA APLICADO: Estructuras
// Guarda los datos del struct RegistroVital.
// =====================================================
bool GestorCSV::guardarHistorial(
    const std::string &rutaArchivo,
    const std::vector<RegistroVital> &historial,
    std::string &mensaje
)
{
    if (historial.empty())
    {
        mensaje = "No hay registros procesados para guardar.";
        return false;
    }

    std::filesystem::create_directories("data");

    std::ofstream archivo(rutaArchivo);

    if (!archivo.is_open())
    {
        mensaje = "No se pudo abrir el archivo para guardar.";
        return false;
    }

    archivo << "codigo,nombre,bpm,spo2,temperatura,estado,tendencia,fechaHora\n";

    for (const RegistroVital &registro : historial)
    {
        archivo << registro.codigoPaciente << ","
                << registro.nombrePaciente << ","
                << registro.bpm << ","
                << registro.spo2 << ","
                << registro.temperatura << ","
                << registro.estado << ","
                << registro.tendencia << ","
                << registro.fechaHora << "\n";
    }

    archivo.close();

    mensaje = "Historial guardado correctamente en: " + rutaArchivo;
    return true;
}

// =====================================================
// CARGAR HISTORIAL DESDE CSV
//
// TEMA APLICADO: Files
// Se usa ifstream para leer un archivo.
//
// TEMA APLICADO: Vectores
// Los datos leídos se cargan en un vector.
//
// TEMA APLICADO: Estructuras
// Cada línea se convierte en un RegistroVital.
// =====================================================
bool GestorCSV::cargarHistorial(
    const std::string &rutaArchivo,
    std::vector<RegistroVital> &historial,
    std::string &mensaje
)
{
    std::ifstream archivo(rutaArchivo);

    if (!archivo.is_open())
    {
        mensaje = "No se pudo abrir el archivo CSV. Primero guarda un historial.";
        return false;
    }

    historial.clear();

    std::string linea;
    bool primeraLinea = true;

    while (std::getline(archivo, linea))
    {
        if (primeraLinea)
        {
            primeraLinea = false;
            continue;
        }

        if (linea.empty())
        {
            continue;
        }

        std::vector<std::string> datos = dividirLinea(linea, ',');

        if (datos.size() < 8)
        {
            continue;
        }

        RegistroVital registro;
        registro.codigoPaciente = datos[0];
        registro.nombrePaciente = datos[1];
        registro.bpm = std::stoi(datos[2]);
        registro.spo2 = std::stod(datos[3]);
        registro.temperatura = std::stod(datos[4]);
        registro.estado = datos[5];
        registro.tendencia = datos[6];
        registro.fechaHora = datos[7];

        historial.push_back(registro);
    }

    archivo.close();

    mensaje = "Historial cargado correctamente desde: " + rutaArchivo;
    return true;
}