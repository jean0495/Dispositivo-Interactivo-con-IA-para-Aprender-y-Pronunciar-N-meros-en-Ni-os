// controller/Rutinas.h
#pragma once
#include <Arduino.h>
#include "Driver.h"
#include "Gesto.h"

class Rutinas {
public:
    void despachar(uint8_t classId, Driver* driver);

private:
    void    _moverTodos(uint8_t angulo, Driver* driver);
    void    _sonarBuzzer();
    uint8_t _ultimaClase = REPOSO;

    static const uint8_t PIN_BUZZER = 7;
};