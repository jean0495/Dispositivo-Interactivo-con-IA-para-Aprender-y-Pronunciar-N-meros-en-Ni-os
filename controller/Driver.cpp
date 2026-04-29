// controller/Driver.cpp
#include "Driver.h"

Driver::Driver(uint8_t direccion) : _pca(direccion) {}

void Driver::iniciar() {
    Wire.begin();
    _pca.begin();
    _pca.setOscillatorFrequency(27000000);
    _pca.setPWMFreq(FRECUENCIA);
    delay(500);

    // Todos los servos arrancan al centro
    for (uint8_t ch = 0; ch < NUM_SERVOS; ch++) {
        _pca.setPWM(ch, 0, _anguloAPulso(90));
        delay(50);
    }

    Serial.println("[Driver] PCA9685 iniciado OK");
}

void Driver::actualizar() {
    // Sin lógica no-bloqueante — todos son graduales
}

void Driver::moverServo(uint8_t canal, uint8_t angulo) {
    if (canal >= NUM_SERVOS) {
        Serial.print("[Driver] Canal invalido: ");
        Serial.println(canal);
        return;
    }

    uint16_t pulso = _anguloAPulso(angulo);
    _pca.setPWM(canal, 0, pulso);

    Serial.print("[Driver] Canal ");
    Serial.print(canal);
    Serial.print(" -> ");
    Serial.print(angulo);
    Serial.println("°");
}

uint16_t Driver::_anguloAPulso(uint8_t angulo) {
    return map(angulo, 0, 180, PULSO_MIN, PULSO_MAX);
}