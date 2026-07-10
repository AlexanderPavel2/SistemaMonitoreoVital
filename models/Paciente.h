#ifndef PACIENTE_H
#define PACIENTE_H

#include <string>

struct Paciente
{
    std::string codigo;
    std::string nombre;
    int edad;
    std::string distrito;
};

#endif