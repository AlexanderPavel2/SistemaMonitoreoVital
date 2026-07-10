#ifndef REGISTROVITAL_H
#define REGISTROVITAL_H

#include <string>

struct RegistroVital
{
    std::string codigoPaciente;
    std::string nombrePaciente;
    int bpm;
    double spo2;
    double temperatura;
    std::string estado;
    std::string tendencia;
    std::string fechaHora;
};

#endif