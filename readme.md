README.md - contenido listo para copiar
Copia desde la siguiente línea hasta el final y pégalo en tu archivo README.md. Está en formato Markdown.
------------------------------------------------------------------------------------------
# Sistema de Monitoreo de Signos Vitales

## 1. Descripción del proyecto

Este proyecto es una simulación en C++ con interfaz gráfica usando Qt Widgets.  
El sistema permite simular el monitoreo de signos vitales en adultos mayores, registrando datos como:

- Frecuencia cardíaca, BPM
- Saturación de oxígeno, SpO2
- Temperatura corporal
- Estado del paciente: Normal, Atención o Alerta
- Tendencia de la medición
- Historial de registros
- Alertas generadas
- Guardado y carga de historial en archivo CSV

El proyecto está orientado al curso de Estructura de Datos y aplica diferentes temas vistos en clase.

---

## 2. Temas de Estructura de Datos aplicados

| Tema | Aplicación en el proyecto |
|---|---|
| Vectores | Almacenar pacientes y registros procesados |
| Matriz | Tabla visual `QTableWidget` para mostrar el historial |
| Cadenas | Manejo de código, nombre, distrito, estado y fecha |
| Estructuras | Uso de `struct Paciente`, `RegistroVital` y `Alerta` |
| Files | Guardar y cargar historial en archivo CSV |
| Punteros | Uso de nodos dinámicos en pila, cola, lista y árbol |
| Pilas | Guardar últimas alertas generadas |
| Colas | Guardar lecturas pendientes antes de procesarlas |
| Listas | Guardar historial en lista enlazada |
| Árboles | Buscar pacientes por código usando árbol binario |

---

## 3. Tecnologías usadas

- C++
- Qt6 Widgets
- Visual Studio Code
- MSYS2 UCRT64
- G++
- GDB
- CMake
- Ninja

---

## 4. Instalación del entorno en Windows

### 4.1. Instalar Visual Studio Code

Descargar e instalar Visual Studio Code.

Luego instalar estas extensiones:

- C/C++
- CMake Tools

---

### 4.2. Instalar MSYS2

Instalar MSYS2 en la ruta recomendada:

```txt
C:\msys64
```

Después de instalar, abrir desde el menú inicio:

```txt
MSYS2 UCRT64
```

Importante: usar **MSYS2 UCRT64**, no MSYS2 MSYS.

---

### 4.3. Actualizar MSYS2

En la terminal de **MSYS2 UCRT64**, ejecutar:

```bash
pacman -Syu
```

Si pide cerrar la ventana, cerrar MSYS2, abrir nuevamente **MSYS2 UCRT64** y ejecutar otra vez:

```bash
pacman -Syu
```

---

### 4.4. Instalar compilador C++ y herramientas

En **MSYS2 UCRT64**, ejecutar:

```bash
pacman -S --needed base-devel mingw-w64-ucrt-x86_64-toolchain
```

Cuando pregunte qué paquetes instalar, presionar `Enter`.

---

### 4.5. Instalar GDB, CMake y Ninja

Ejecutar:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gdb mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja
```

---

### 4.6. Instalar Qt6

Ejecutar:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-qt6-base
```

Opcionalmente, instalar herramientas adicionales de Qt:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-qt6-tools
```

---

### 4.7. Agregar MSYS2 al PATH de Windows

Agregar esta ruta al PATH del sistema:

```txt
C:\msys64\ucrt64\bin
```

Pasos:

1. Presionar `Windows`
2. Buscar `variables de entorno`
3. Entrar a `Editar las variables de entorno del sistema`
4. Clic en `Variables de entorno`
5. Buscar `Path`
6. Clic en `Editar`
7. Clic en `Nuevo`
8. Agregar:

```txt
C:\msys64\ucrt64\bin
```

9. Aceptar todo
10. Cerrar y volver a abrir Visual Studio Code

---

## 5. Verificar instalación

Abrir PowerShell o la terminal de VS Code y ejecutar:

```powershell
g++ --version
```

Debe aparecer una versión de G++.

Ejecutar:

```powershell
gdb --version
```

Ejecutar:

```powershell
cmake --version
```

Ejecutar:

```powershell
ninja --version
```

Ejecutar:

```powershell
where.exe qmake6
```

Debe aparecer algo como:

```txt
C:\msys64\ucrt64\bin\qmake6.exe
```

---

## 6. Estructura del proyecto

La estructura recomendada del proyecto es:

```txt
SistemaMonitoreoVital/
│
├── CMakeLists.txt
├── main.cpp
├── MainWindow.h
├── MainWindow.cpp
│
├── models/
│   ├── Paciente.h
│   ├── RegistroVital.h
│   └── Alerta.h
│
├── services/
│   └── SensorSimulado.h
│
├── structures/
│   ├── PilaAlertas.h
│   ├── PilaAlertas.cpp
│   ├── ColaLecturas.h
│   ├── ColaLecturas.cpp
│   ├── ListaHistorial.h
│   ├── ListaHistorial.cpp
│   ├── ArbolPacientes.h
│   └── ArbolPacientes.cpp
│
├── files/
│   ├── GestorCSV.h
│   └── GestorCSV.cpp
│
├── data/
│   └── historial.csv
│
└── build/
```

---

## 7. Archivo CMakeLists.txt

El archivo `CMakeLists.txt` debe tener una estructura similar a esta:

```cmake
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
    ${CMAKE_CURRENT_SOURCE_DIR}/files
)
```

---

## 8. Compilar el proyecto

Desde la carpeta principal del proyecto, ejecutar:

```powershell
cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH=C:/msys64/ucrt64
```

Luego compilar:

```powershell
cmake --build build
```

---

## 9. Ejecutar el proyecto

Ejecutar:

```powershell
./build/SistemaMonitoreoVital.exe
```

Si estás usando PowerShell y no abre, también puedes probar:

```powershell
.\build\SistemaMonitoreoVital.exe
```

---

## 10. Flujo de uso del sistema

1. Ejecutar el programa.
2. Presionar `Registrar Paciente`.
3. Ingresar código, nombre, edad y distrito.
4. Presionar `Simular Lectura`.
5. Seleccionar el paciente.
6. La lectura generada entra a la cola.
7. Presionar `Procesar Cola`.
8. El registro pasa al historial.
9. Si el estado es `Atención` o `Alerta`, se guarda en la pila de alertas.
10. Presionar `Ver Historial` para ver la lista enlazada.
11. Presionar `Ver Alertas` para ver la pila de alertas.
12. Presionar `Buscar Paciente` para buscar usando árbol binario.
13. Presionar `Guardar CSV` para guardar el historial.
14. Presionar `Cargar CSV` para recuperar el historial guardado.

---

## 11. Archivo CSV generado

El historial se guarda en:

```txt
data/historial.csv
```

El archivo contiene columnas como:

```csv
codigo,nombre,bpm,spo2,temperatura,estado,tendencia,fechaHora
ACO-001,Juan Perez,78,96.5,36.7,Normal,→,2026-07-09 15:30:10
ACO-002,Maria Lopez,118,91.2,37.8,Atención,↑,2026-07-09 15:31:05
```

---

## 12. Problemas comunes

### Error: `g++ no se reconoce como comando`

Verificar que esta ruta esté en el PATH:

```txt
C:\msys64\ucrt64\bin
```

Cerrar y volver a abrir VS Code.

---

### Error: `cmake no se reconoce como comando`

Instalar CMake desde MSYS2 UCRT64:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-cmake
```

---

### Error: `ninja no se reconoce como comando`

Instalar Ninja desde MSYS2 UCRT64:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-ninja
```

---

### Error: Qt6 no encontrado

Compilar usando:

```powershell
cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH=C:/msys64/ucrt64
```

---

### Error al ejecutar por cambios nuevos

Cuando se agregan archivos nuevos `.cpp` o `.h`, volver a configurar:

```powershell
cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH=C:/msys64/ucrt64
```

Luego compilar:

```powershell
cmake --build build
```

---

## 13. Recomendación de limpieza

Para limpiar la compilación, eliminar la carpeta `build` y volver a compilar:

```powershell
Remove-Item -Recurse -Force build
cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH=C:/msys64/ucrt64
cmake --build build
```

---

## 14. Archivos que no deberían subirse al repositorio

Se recomienda crear un archivo `.gitignore` con:

```gitignore
build/
*.exe
*.o
*.obj
*.user
.vscode/
```

El archivo `data/historial.csv` puede subirse si se desea mostrar datos de prueba.  
Si no se quiere subir datos generados, agregar:

```gitignore
data/historial.csv
```

---

## 15. Estado actual del proyecto

Actualmente el sistema implementa:

- Registro de pacientes
- Simulación de lecturas
- Cola de lecturas pendientes
- Procesamiento de cola
- Historial en vector
- Historial en lista enlazada
- Pila de alertas
- Búsqueda con árbol binario
- Guardado en CSV
- Carga desde CSV
- Interfaz gráfica con Qt Widgets

---

## 16. Autor

Proyecto desarrollado para el curso de Estructura de Datos.

Integrantes:

- [Nombre del integrante 1]
- [Nombre del integrante 2]
- [Nombre del integrante 3]
- [Nombre del integrante 4]
