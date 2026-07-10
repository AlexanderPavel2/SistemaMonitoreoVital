#include "MainWindow.h"

// =====================================================
// INTERFAZ - MAINWINDOW
// Este archivo controla la ventana principal del sistema.
// Aquí se conectan botones, etiquetas, tabla e interacción
// con el usuario.
// =====================================================

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QHeaderView>
#include <QStringList>
#include <QInputDialog>
#include <QLineEdit>
#include <QDateTime>
#include <QTableWidgetItem>

#include <sstream>
#include <iomanip>

// =====================================================
// CONSTRUCTOR DE LA INTERFAZ
// =====================================================
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    configurarVentana();
    crearComponentes();
    crearLayout();
    conectarEventos();
}

// =====================================================
// INTERFAZ - CONFIGURACIÓN GENERAL DE LA VENTANA
// =====================================================
void MainWindow::configurarVentana()
{
    setWindowTitle("Sistema de Monitoreo de Signos Vitales");
    resize(1250, 650);
}

// =====================================================
// INTERFAZ - CREACIÓN DE COMPONENTES
//
// TEMA APLICADO: Matriz
// La tabla QTableWidget representa visualmente una matriz:
// filas = registros de mediciones
// columnas = datos del paciente y signos vitales.
// =====================================================
void MainWindow::crearComponentes()
{
    lblTitulo = new QLabel("MONITOREO DE SIGNOS VITALES - ADULTOS MAYORES");

    lblBPM = new QLabel("BPM: --");
    lblSpO2 = new QLabel("SpO2: -- %");
    lblTemperatura = new QLabel("Temperatura: -- °C");
    lblEstado = new QLabel("Estado: Sin lectura");

    btnRegistrarPaciente = new QPushButton("Registrar Paciente");
    btnBuscarPaciente = new QPushButton("Buscar Paciente");
    btnSimularLectura = new QPushButton("Simular Lectura");
    btnProcesarCola = new QPushButton("Procesar Cola");
    btnVerHistorial = new QPushButton("Ver Historial");
    btnVerAlertas = new QPushButton("Ver Alertas");
    btnGuardarCSV = new QPushButton("Guardar CSV");
    btnCargarCSV = new QPushButton("Cargar CSV");
    btnSalir = new QPushButton("Salir");

    tablaHistorial = new QTableWidget();
    tablaHistorial->setColumnCount(8);

    QStringList encabezados;
    encabezados << "Código"
                << "Nombre"
                << "BPM"
                << "SpO2"
                << "Temp."
                << "Estado"
                << "Tend."
                << "Fecha/Hora";

    tablaHistorial->setHorizontalHeaderLabels(encabezados);
    tablaHistorial->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

// =====================================================
// INTERFAZ - ORGANIZACIÓN VISUAL
//
// TEMA APLICADO: Punteros
// Qt usa punteros para crear objetos gráficos:
// QWidget*, QVBoxLayout*, QHBoxLayout*, QLabel*, QPushButton*
// =====================================================
void MainWindow::crearLayout()
{
    QWidget *contenedor = new QWidget(this);

    QVBoxLayout *layoutPrincipal = new QVBoxLayout();
    QHBoxLayout *layoutDatos = new QHBoxLayout();
    QHBoxLayout *layoutBotones = new QHBoxLayout();

    layoutPrincipal->addWidget(lblTitulo);

    layoutDatos->addWidget(lblBPM);
    layoutDatos->addWidget(lblSpO2);
    layoutDatos->addWidget(lblTemperatura);
    layoutDatos->addWidget(lblEstado);

    layoutBotones->addWidget(btnRegistrarPaciente);
    layoutBotones->addWidget(btnBuscarPaciente);
    layoutBotones->addWidget(btnSimularLectura);
    layoutBotones->addWidget(btnProcesarCola);
    layoutBotones->addWidget(btnVerHistorial);
    layoutBotones->addWidget(btnVerAlertas);
    layoutBotones->addWidget(btnGuardarCSV);
    layoutBotones->addWidget(btnCargarCSV);
    layoutBotones->addWidget(btnSalir);

    layoutPrincipal->addLayout(layoutDatos);
    layoutPrincipal->addLayout(layoutBotones);
    layoutPrincipal->addWidget(tablaHistorial);

    contenedor->setLayout(layoutPrincipal);
    setCentralWidget(contenedor);
}

// =====================================================
// INTERFAZ - EVENTOS DE BOTONES
// Aquí se conecta cada botón con su función.
// =====================================================
void MainWindow::conectarEventos()
{
    connect(btnRegistrarPaciente, &QPushButton::clicked, this, [this]() {
        registrarPaciente();
    });

    connect(btnBuscarPaciente, &QPushButton::clicked, this, [this]() {
        buscarPacienteEnArbol();
    });

    connect(btnSimularLectura, &QPushButton::clicked, this, [this]() {
        simularLectura();
    });

    connect(btnProcesarCola, &QPushButton::clicked, this, [this]() {
        procesarColaLecturas();
    });

    connect(btnVerHistorial, &QPushButton::clicked, this, [this]() {
        verHistorial();
    });

    connect(btnVerAlertas, &QPushButton::clicked, this, [this]() {
        verAlertas();
    });

    connect(btnGuardarCSV, &QPushButton::clicked, this, [this]() {
        guardarCSV();
    });

    connect(btnCargarCSV, &QPushButton::clicked, this, [this]() {
        cargarCSV();
    });

    connect(btnSalir, &QPushButton::clicked, this, [this]() {
        close();
    });
}

// =====================================================
// VALIDAR SI EXISTE PACIENTE
//
// TEMA APLICADO: Vectores
// Recorre el vector pacientes.
//
// TEMA APLICADO: Cadenas
// Compara el código usando std::string.
// =====================================================
bool MainWindow::existePaciente(const std::string &codigo)
{
    for (const Paciente &paciente : pacientes)
    {
        if (paciente.codigo == codigo)
        {
            return true;
        }
    }

    return false;
}

// =====================================================
// BÚSQUEDA CON ÁRBOL BINARIO
//
// TEMA APLICADO: Árboles
// Busca el paciente por código usando el árbol.
//
// TEMA APLICADO: Punteros
// Retorna Paciente* si lo encuentra.
// =====================================================
Paciente* MainWindow::buscarPacientePorCodigo(const std::string &codigo)
{
    return arbolPacientes.buscar(codigo);
}

// =====================================================
// CLASIFICAR SIGNOS VITALES
// =====================================================
std::string MainWindow::clasificarEstado(int bpm, double spo2, double temperatura)
{
    bool alerta = false;
    bool atencion = false;

    if (bpm > 120 || bpm < 50)
    {
        alerta = true;
    }
    else if (bpm >= 101 && bpm <= 120)
    {
        atencion = true;
    }

    if (spo2 < 90)
    {
        alerta = true;
    }
    else if (spo2 >= 90 && spo2 <= 93)
    {
        atencion = true;
    }

    if (temperatura > 38.0 || temperatura < 35.5)
    {
        alerta = true;
    }
    else if (temperatura >= 37.6 && temperatura <= 38.0)
    {
        atencion = true;
    }

    if (alerta)
    {
        return "Alerta";
    }

    if (atencion)
    {
        return "Atención";
    }

    return "Normal";
}

// =====================================================
// CALCULAR TENDENCIA
//
// TEMA APLICADO: Vectores
// Recorre el vector historial buscando la última lectura.
// =====================================================
std::string MainWindow::calcularTendencia(const std::string &codigoPaciente, int bpmActual)
{
    for (int i = static_cast<int>(historial.size()) - 1; i >= 0; i--)
    {
        if (historial[i].codigoPaciente == codigoPaciente)
        {
            int bpmAnterior = historial[i].bpm;

            if (bpmActual > bpmAnterior)
            {
                return "↑";
            }
            else if (bpmActual < bpmAnterior)
            {
                return "↓";
            }
            else
            {
                return "→";
            }
        }
    }

    return "→";
}

// =====================================================
// MOSTRAR REGISTRO EN TABLA
//
// TEMA APLICADO: Matriz
// Cada registro se inserta como fila en la tabla.
// =====================================================
void MainWindow::agregarRegistroATabla(const RegistroVital &registro)
{
    int fila = tablaHistorial->rowCount();
    tablaHistorial->insertRow(fila);

    tablaHistorial->setItem(fila, 0, new QTableWidgetItem(QString::fromStdString(registro.codigoPaciente)));
    tablaHistorial->setItem(fila, 1, new QTableWidgetItem(QString::fromStdString(registro.nombrePaciente)));
    tablaHistorial->setItem(fila, 2, new QTableWidgetItem(QString::number(registro.bpm)));
    tablaHistorial->setItem(fila, 3, new QTableWidgetItem(QString::number(registro.spo2, 'f', 1)));
    tablaHistorial->setItem(fila, 4, new QTableWidgetItem(QString::number(registro.temperatura, 'f', 1)));
    tablaHistorial->setItem(fila, 5, new QTableWidgetItem(QString::fromStdString(registro.estado)));
    tablaHistorial->setItem(fila, 6, new QTableWidgetItem(QString::fromStdString(registro.tendencia)));
    tablaHistorial->setItem(fila, 7, new QTableWidgetItem(QString::fromStdString(registro.fechaHora)));
}

// =====================================================
// REFRESCAR TABLA DESDE HISTORIAL
//
// TEMA APLICADO: Matriz
// Limpia y vuelve a llenar la tabla.
//
// TEMA APLICADO: Vectores
// Recorre el vector historial.
// =====================================================
void MainWindow::refrescarTablaDesdeHistorial()
{
    tablaHistorial->setRowCount(0);

    for (const RegistroVital &registro : historial)
    {
        agregarRegistroATabla(registro);
    }
}

// =====================================================
// GENERAR MENSAJE DE ALERTA
//
// TEMA APLICADO: Cadenas
// Construye un mensaje usando stringstream.
// =====================================================
std::string MainWindow::generarMensajeAlerta(const RegistroVital &registro)
{
    std::stringstream mensaje;

    mensaje << "Paciente " << registro.nombrePaciente
            << " (" << registro.codigoPaciente << ") "
            << "presenta estado " << registro.estado << ". ";

    mensaje << "BPM: " << registro.bpm
            << ", SpO2: " << std::fixed << std::setprecision(1) << registro.spo2
            << "%, Temp: " << std::fixed << std::setprecision(1) << registro.temperatura
            << " C.";

    return mensaje.str();
}

// =====================================================
// REGISTRAR ALERTA SI CORRESPONDE
//
// TEMA APLICADO: Estructuras
// Se crea un struct Alerta.
//
// TEMA APLICADO: Pilas
// La alerta se apila si el estado no es Normal.
// =====================================================
void MainWindow::registrarAlertaSiCorresponde(const RegistroVital &registro)
{
    if (registro.estado == "Normal")
    {
        return;
    }

    Alerta nuevaAlerta;
    nuevaAlerta.codigoPaciente = registro.codigoPaciente;
    nuevaAlerta.nivel = registro.estado;
    nuevaAlerta.mensaje = generarMensajeAlerta(registro);
    nuevaAlerta.fechaHora = registro.fechaHora;

    pilaAlertas.apilar(nuevaAlerta);
}

// =====================================================
// ENCOLAR LECTURA SIMULADA
//
// TEMA APLICADO: Colas
// La lectura generada se guarda primero en una cola.
// =====================================================
void MainWindow::encolarLectura(const RegistroVital &registro)
{
    colaLecturas.encolar(registro);

    QString mensaje = "Lectura agregada a la cola correctamente.\n\n";
    mensaje += "Paciente: " + QString::fromStdString(registro.nombrePaciente) + "\n";
    mensaje += "BPM: " + QString::number(registro.bpm) + "\n";
    mensaje += "SpO2: " + QString::number(registro.spo2, 'f', 1) + " %\n";
    mensaje += "Temperatura: " + QString::number(registro.temperatura, 'f', 1) + " °C\n";
    mensaje += "Estado: " + QString::fromStdString(registro.estado) + "\n\n";
    mensaje += "Lecturas pendientes en cola: " + QString::number(colaLecturas.obtenerCantidad());

    QMessageBox::information(this, "Cola de lecturas", mensaje);
}

// =====================================================
// PROCESAR COLA DE LECTURAS
//
// TEMA APLICADO: Colas
// Procesa la primera lectura que ingresó.
//
// TEMA APLICADO: Vectores
// Guarda el registro en vector.
//
// TEMA APLICADO: Listas
// Guarda el registro en lista enlazada.
//
// TEMA APLICADO: Pilas
// Si corresponde, genera alerta.
// =====================================================
void MainWindow::procesarColaLecturas()
{
    RegistroVital registro;

    if (!colaLecturas.desencolar(registro))
    {
        QMessageBox::warning(this, "Cola vacía", "No hay lecturas pendientes por procesar.");
        return;
    }

    historial.push_back(registro);
    listaHistorial.agregar(registro);
    registrarAlertaSiCorresponde(registro);

    lblBPM->setText("BPM: " + QString::number(registro.bpm));
    lblSpO2->setText("SpO2: " + QString::number(registro.spo2, 'f', 1) + " %");
    lblTemperatura->setText("Temperatura: " + QString::number(registro.temperatura, 'f', 1) + " °C");
    lblEstado->setText("Estado: " + QString::fromStdString(registro.estado));

    agregarRegistroATabla(registro);

    QString mensaje = "Lectura procesada correctamente.\n\n";
    mensaje += "Paciente: " + QString::fromStdString(registro.nombrePaciente) + "\n";
    mensaje += "BPM: " + QString::number(registro.bpm) + "\n";
    mensaje += "SpO2: " + QString::number(registro.spo2, 'f', 1) + " %\n";
    mensaje += "Temperatura: " + QString::number(registro.temperatura, 'f', 1) + " °C\n";
    mensaje += "Estado: " + QString::fromStdString(registro.estado) + "\n";
    mensaje += "Lecturas pendientes en cola: " + QString::number(colaLecturas.obtenerCantidad());

    QMessageBox::information(this, "Procesamiento de cola", mensaje);
}

// =====================================================
// REGISTRAR PACIENTE
//
// TEMA APLICADO: Estructuras
// Usa struct Paciente.
//
// TEMA APLICADO: Cadenas
// Maneja código, nombre y distrito.
//
// TEMA APLICADO: Vectores
// Guarda el paciente en vector.
//
// TEMA APLICADO: Árboles
// Guarda el paciente en árbol binario.
// =====================================================
void MainWindow::registrarPaciente()
{
    bool ok;

    QString codigo = QInputDialog::getText(
        this,
        "Registrar Paciente",
        "Ingrese código del paciente:",
        QLineEdit::Normal,
        "ACO-001",
        &ok
    );

    codigo = codigo.trimmed();

    if (!ok || codigo.isEmpty())
    {
        QMessageBox::warning(this, "Validación", "El código del paciente no puede estar vacío.");
        return;
    }

    if (existePaciente(codigo.toStdString()))
    {
        QMessageBox::warning(this, "Paciente existente", "Ya existe un paciente registrado con ese código.");
        return;
    }

    QString nombre = QInputDialog::getText(
        this,
        "Registrar Paciente",
        "Ingrese nombre del paciente:",
        QLineEdit::Normal,
        "",
        &ok
    );

    nombre = nombre.trimmed();

    if (!ok || nombre.isEmpty())
    {
        QMessageBox::warning(this, "Validación", "El nombre del paciente no puede estar vacío.");
        return;
    }

    int edad = QInputDialog::getInt(
        this,
        "Registrar Paciente",
        "Ingrese edad del paciente:",
        60,
        1,
        120,
        1,
        &ok
    );

    if (!ok)
    {
        return;
    }

    QString distrito = QInputDialog::getText(
        this,
        "Registrar Paciente",
        "Ingrese distrito:",
        QLineEdit::Normal,
        "Acolla",
        &ok
    );

    distrito = distrito.trimmed();

    if (!ok || distrito.isEmpty())
    {
        QMessageBox::warning(this, "Validación", "El distrito no puede estar vacío.");
        return;
    }

    Paciente nuevoPaciente;
    nuevoPaciente.codigo = codigo.toStdString();
    nuevoPaciente.nombre = nombre.toStdString();
    nuevoPaciente.edad = edad;
    nuevoPaciente.distrito = distrito.toStdString();

    pacientes.push_back(nuevoPaciente);

    arbolPacientes.insertar(nuevoPaciente);

    QMessageBox::information(this, "Registro exitoso", "Paciente registrado correctamente.");
}

// =====================================================
// SIMULAR LECTURA DE SIGNOS VITALES
//
// TEMA APLICADO: Árboles
// El paciente seleccionado se busca usando árbol binario.
//
// TEMA APLICADO: Colas
// La lectura se encola antes de ser procesada.
// =====================================================
void MainWindow::simularLectura()
{
    if (pacientes.empty())
    {
        QMessageBox::warning(this, "Sin pacientes", "Primero debe registrar al menos un paciente.");
        return;
    }

    QStringList listaPacientes;

    for (const Paciente &paciente : pacientes)
    {
        QString item = QString::fromStdString(paciente.codigo + " - " + paciente.nombre);
        listaPacientes << item;
    }

    bool ok;

    QString seleccion = QInputDialog::getItem(
        this,
        "Seleccionar Paciente",
        "Seleccione el paciente para simular lectura:",
        listaPacientes,
        0,
        false,
        &ok
    );

    if (!ok || seleccion.isEmpty())
    {
        return;
    }

    QString codigoSeleccionado = seleccion.split(" - ")[0];

    Paciente *paciente = buscarPacientePorCodigo(codigoSeleccionado.toStdString());

    if (paciente == nullptr)
    {
        QMessageBox::critical(this, "Error", "No se encontró el paciente seleccionado.");
        return;
    }

    int bpm = sensor.generarBPM();
    double spo2 = sensor.generarSpO2();
    double temperatura = sensor.generarTemperatura();

    std::string estado = clasificarEstado(bpm, spo2, temperatura);
    std::string tendencia = calcularTendencia(paciente->codigo, bpm);

    QString fechaHoraActual = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");

    RegistroVital registro;
    registro.codigoPaciente = paciente->codigo;
    registro.nombrePaciente = paciente->nombre;
    registro.bpm = bpm;
    registro.spo2 = spo2;
    registro.temperatura = temperatura;
    registro.estado = estado;
    registro.tendencia = tendencia;
    registro.fechaHora = fechaHoraActual.toStdString();

    encolarLectura(registro);

    lblBPM->setText("BPM: " + QString::number(bpm));
    lblSpO2->setText("SpO2: " + QString::number(spo2, 'f', 1) + " %");
    lblTemperatura->setText("Temperatura: " + QString::number(temperatura, 'f', 1) + " °C");
    lblEstado->setText("Estado: En cola - " + QString::fromStdString(estado));
}

// =====================================================
// BUSCAR PACIENTE EN ÁRBOL BINARIO
//
// TEMA APLICADO: Árboles
// Busca un paciente por código.
//
// TEMA APLICADO: Cadenas
// Usa el código como clave.
//
// TEMA APLICADO: Recursividad
// Internamente el árbol realiza búsqueda recursiva.
// =====================================================
void MainWindow::buscarPacienteEnArbol()
{
    if (arbolPacientes.estaVacio())
    {
        QMessageBox::warning(this, "Árbol vacío", "No hay pacientes registrados en el árbol.");
        return;
    }

    bool ok;

    QString codigo = QInputDialog::getText(
        this,
        "Buscar Paciente",
        "Ingrese código del paciente:",
        QLineEdit::Normal,
        "ACO-001",
        &ok
    );

    codigo = codigo.trimmed();

    if (!ok || codigo.isEmpty())
    {
        return;
    }

    Paciente *paciente = arbolPacientes.buscar(codigo.toStdString());

    if (paciente == nullptr)
    {
        QMessageBox::warning(this, "No encontrado", "No se encontró un paciente con ese código.");
        return;
    }

    QString mensaje;
    mensaje += "Paciente encontrado en el árbol binario:\n\n";
    mensaje += "Código: " + QString::fromStdString(paciente->codigo) + "\n";
    mensaje += "Nombre: " + QString::fromStdString(paciente->nombre) + "\n";
    mensaje += "Edad: " + QString::number(paciente->edad) + "\n";
    mensaje += "Distrito: " + QString::fromStdString(paciente->distrito) + "\n\n";
    mensaje += "Pacientes ordenados en árbol:\n\n";
    mensaje += QString::fromStdString(arbolPacientes.mostrarInOrden());

    QMessageBox::information(this, "Árbol Binario - Paciente", mensaje);
}

// =====================================================
// HISTORIAL
//
// TEMA APLICADO: Listas
// Muestra el historial desde la lista enlazada.
// =====================================================
void MainWindow::verHistorial()
{
    QString mensaje = QString::fromStdString(listaHistorial.obtenerResumen());

    QMessageBox::information(this, "Lista Enlazada - Historial", mensaje);
}

// =====================================================
// ALERTAS
//
// TEMA APLICADO: Pilas
// Muestra las últimas alertas registradas.
// =====================================================
void MainWindow::verAlertas()
{
    QString resumen = QString::fromStdString(pilaAlertas.obtenerResumen(10));

    QMessageBox::information(this, "Pila de Alertas", resumen);
}

// =====================================================
// GUARDAR CSV
//
// TEMA APLICADO: Files
// Guarda el vector historial en un archivo CSV.
//
// TEMA APLICADO: Vectores
// Recorre los registros procesados.
// =====================================================
void MainWindow::guardarCSV()
{
    std::string mensaje;

    bool guardado = gestorCSV.guardarHistorial(
        rutaHistorialCSV,
        historial,
        mensaje
    );

    if (guardado)
    {
        QMessageBox::information(this, "Guardar CSV", QString::fromStdString(mensaje));
    }
    else
    {
        QMessageBox::warning(this, "Guardar CSV", QString::fromStdString(mensaje));
    }
}

// =====================================================
// CARGAR CSV
//
// TEMA APLICADO: Files
// Lee registros desde el archivo CSV.
//
// TEMA APLICADO: Vectores
// Carga los registros en el vector historial.
//
// TEMA APLICADO: Listas
// Reconstruye la lista enlazada.
//
// TEMA APLICADO: Pilas
// Reconstruye la pila de alertas.
//
// TEMA APLICADO: Árboles
// Reconstruye pacientes en el árbol a partir del CSV.
// =====================================================
void MainWindow::cargarCSV()
{
    std::string mensaje;

    bool cargado = gestorCSV.cargarHistorial(
        rutaHistorialCSV,
        historial,
        mensaje
    );

    if (!cargado)
    {
        QMessageBox::warning(this, "Cargar CSV", QString::fromStdString(mensaje));
        return;
    }

    // Limpiar estructuras para reconstruirlas desde el archivo.
    pacientes.clear();
    listaHistorial.limpiar();
    pilaAlertas.limpiar();
    arbolPacientes.limpiar();

    for (const RegistroVital &registro : historial)
    {
        // Reconstruir lista enlazada del historial.
        listaHistorial.agregar(registro);

        // Reconstruir pila de alertas.
        registrarAlertaSiCorresponde(registro);

        // Reconstruir vector de pacientes y árbol binario.
        if (!existePaciente(registro.codigoPaciente))
        {
            Paciente paciente;
            paciente.codigo = registro.codigoPaciente;
            paciente.nombre = registro.nombrePaciente;
            paciente.edad = 0;
            paciente.distrito = "Cargado desde CSV";

            pacientes.push_back(paciente);
            arbolPacientes.insertar(paciente);
        }
    }

    refrescarTablaDesdeHistorial();

    QMessageBox::information(this, "Cargar CSV", QString::fromStdString(mensaje));
}