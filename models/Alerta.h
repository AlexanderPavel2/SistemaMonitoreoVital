#ifndef ALERTA_H
#define ALERTA_H

#include <string>

struct Alerta
{
    std::string codigoPaciente;
    std::string mensaje;
    std::string nivel;
    std::string fechaHora;
};

#endif