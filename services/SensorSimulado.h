#ifndef SENSORSIMULADO_H
#define SENSORSIMULADO_H

#include <random>

class SensorSimulado
{
private:
    std::random_device rd;
    std::mt19937 generador;

public:
    SensorSimulado() : generador(rd()) {}

    int generarBPM()
    {
        std::uniform_int_distribution<int> distribucion(55, 130);
        return distribucion(generador);
    }

    double generarSpO2()
    {
        std::uniform_real_distribution<double> distribucion(86.0, 99.0);
        return distribucion(generador);
    }

    double generarTemperatura()
    {
        std::uniform_real_distribution<double> distribucion(35.0, 39.0);
        return distribucion(generador);
    }
};

#endif