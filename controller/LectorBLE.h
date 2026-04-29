// controller/LectorBLE.h
#pragma once
#include <Arduino.h>
#include <SoftwareSerial.h>

class LectorBLE {
public:
    LectorBLE();
    void    iniciar();
    void    actualizar();
    bool    hayDatos();
    uint8_t leer();

private:
    static const uint8_t  PIN_RX   = 2;
    static const uint8_t  PIN_TX   = 3;
    static const uint32_t BAUDRATE = 9600;

    SoftwareSerial _bt;
    bool    _hayDato;
    uint8_t _dato;
};