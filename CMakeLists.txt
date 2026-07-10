cmake_minimum_required(VERSION 3.20)

project(SistemaMonitoreoVital LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(SistemaMonitoreoVital
    main.cpp
    MainWindow.h
    MainWindow.cpp

    models/Paciente.h
    models/RegistroVital.h
    models/Alerta.h

    services/SensorSimulado.h

    structures/PilaAlertas.h
    structures/PilaAlertas.cpp

    structures/ColaLecturas.h
    structures/ColaLecturas.cpp

    structures/ListaHistorial.h
    structures/ListaHistorial.cpp

    structures/ArbolPacientes.h
    structures/ArbolPacientes.cpp

    files/GestorCSV.h
files/GestorCSV.cpp
)

target_link_libraries(SistemaMonitoreoVital PRIVATE Qt6::Widgets)

target_include_directories(SistemaMonitoreoVital PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/models
    ${CMAKE_CURRENT_SOURCE_DIR}/services
    ${CMAKE_CURRENT_SOURCE_DIR}/structures
)