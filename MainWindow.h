#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>

#include <vector>
#include <string>

#include "models/Paciente.h"
#include "models/RegistroVital.h"
#include "models/Alerta.h"

#include "services/SensorSimulado.h"

#include "structures/PilaAlertas.h"
#include "structures/ColaLecturas.h"
#include "structures/ListaHistorial.h"
#include "structures/ArbolPacientes.h"

#include "files/GestorCSV.h"

class MainWindow : public QMainWindow
{
private:
    // =====================================================
    // INTERFAZ - MAINWINDOW
    // Componentes visuales principales de la ventana.
    // =====================================================
    QLabel *lblTitulo;
    QLabel *lblBPM;
    QLabel *lblSpO2;
    QLabel *lblTemperatura;
    QLabel *lblEstado;

    QPushButton *btnRegistrarPaciente;
    QPushButton *btnBuscarPaciente;
    QPushButton *btnSimularLectura;
    QPushButton *btnProcesarCola;
    QPushButton *btnVerHistorial;
    QPushButton *btnVerAlertas;
    QPushButton *btnGuardarCSV;
    QPushButton *btnCargarCSV;
    QPushButton *btnSalir;

    QTableWidget *tablaHistorial;

    // =====================================================
    // TEMA APLICADO: Vectores
    // Vector para almacenar pacientes registrados.
    // =====================================================
    std::vector<Paciente> pacientes;

    // =====================================================
    // TEMA APLICADO: Vectores
    // Vector para almacenar registros procesados.
    // Este vector se guarda y carga desde CSV.
    // =====================================================
    std::vector<RegistroVital> historial;

    // =====================================================
    // SERVICIO - SENSOR SIMULADO
    // Genera datos simulados de BPM, SpO2 y temperatura.
    // =====================================================
    SensorSimulado sensor;

    // =====================================================
    // TEMA APLICADO: Pilas + Punteros
    // Pila para guardar alertas generadas.
    // =====================================================
    PilaAlertas pilaAlertas;

    // =====================================================
    // TEMA APLICADO: Colas + Punteros
    // Cola para almacenar lecturas pendientes antes de procesarlas.
    // =====================================================
    ColaLecturas colaLecturas;

    // =====================================================
    // TEMA APLICADO: Listas + Punteros
    // Lista enlazada para almacenar el historial procesado.
    // =====================================================
    ListaHistorial listaHistorial;

    // =====================================================
    // TEMA APLICADO: Árboles + Punteros + Recursividad
    // Árbol binario para buscar pacientes por código.
    // =====================================================
    ArbolPacientes arbolPacientes;

    // =====================================================
    // TEMA APLICADO: Files
    // Gestor encargado de guardar y leer archivos CSV.
    // =====================================================
    GestorCSV gestorCSV;

    // =====================================================
    // TEMA APLICADO: Cadenas
    // Ruta donde se guardará el historial.
    // =====================================================
    std::string rutaHistorialCSV = "data/historial.csv";

    // =====================================================
    // MÉTODOS DE INTERFAZ
    // =====================================================
    void configurarVentana();
    void crearComponentes();
    void crearLayout();
    void conectarEventos();

    // =====================================================
    // MÉTODOS DE BÚSQUEDA Y VALIDACIÓN
    // =====================================================
    bool existePaciente(const std::string &codigo);
    Paciente* buscarPacientePorCodigo(const std::string &codigo);

    // =====================================================
    // MÉTODOS DE PROCESAMIENTO DE SIGNOS VITALES
    // =====================================================
    std::string clasificarEstado(int bpm, double spo2, double temperatura);
    std::string calcularTendencia(const std::string &codigoPaciente, int bpmActual);

    // =====================================================
    // MÉTODOS PARA TABLA E HISTORIAL
    // =====================================================
    void agregarRegistroATabla(const RegistroVital &registro);
    void refrescarTablaDesdeHistorial();

    // =====================================================
    // MÉTODOS PARA ALERTAS
    // =====================================================
    std::string generarMensajeAlerta(const RegistroVital &registro);
    void registrarAlertaSiCorresponde(const RegistroVital &registro);

    // =====================================================
    // MÉTODOS PARA COLA DE LECTURAS
    // =====================================================
    void encolarLectura(const RegistroVital &registro);
    void procesarColaLecturas();

    // =====================================================
    // MÉTODOS PARA ÁRBOL BINARIO
    // =====================================================
    void buscarPacienteEnArbol();

    // =====================================================
    // MÉTODOS PARA FILES
    // =====================================================
    void guardarCSV();
    void cargarCSV();

    // =====================================================
    // EVENTOS DE BOTONES
    // =====================================================
    void registrarPaciente();
    void simularLectura();
    void verHistorial();
    void verAlertas();

public:
    MainWindow(QWidget *parent = nullptr);
};

#endif