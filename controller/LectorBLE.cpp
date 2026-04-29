// controller/LectorBLE.cpp
#include "LectorBLE.h"

LectorBLE::LectorBLE() : _bt(PIN_RX, PIN_TX), _hayDato(false), _dato(255) {}

void LectorBLE::iniciar() {
    _bt.begin(BAUDRATE);
}

void LectorBLE::actualizar() {
    _hayDato = false;

    if (_bt.available() > 0) {
        String linea = _bt.readStringUntil('\n');
        linea.trim();

        if (linea.length() == 0) return;

        bool soloDigitos = true;
        for (uint8_t i = 0; i < linea.length(); i++) {
            if (!isDigit(linea[i])) { soloDigitos = false; break; }
        }
        if (!soloDigitos) return;

        int valor = linea.toInt();
        if (valor < 0 || valor > 5) return;

        _dato    = (uint8_t)valor;
        _hayDato = true;
    }
}

bool LectorBLE::hayDatos() { return _hayDato; }

uint8_t LectorBLE::leer() {
    _hayDato = false;
    return _dato;
}