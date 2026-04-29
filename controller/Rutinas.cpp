// controller/Rutinas.cpp
#include "Rutinas.h"

void Rutinas::despachar(uint8_t classId, Driver* driver) {

    if (classId >= NUM_GESTOS) {
        Serial.print("[Rutinas] ID invalido: ");
        Serial.println(classId);
        return;
    }

    if (classId == _ultimaClase) {
        Serial.print("[Rutinas] Mismo gesto (");
        Serial.print(classId);
        Serial.println("), ignorado.");
        return;
    }

    if (classId == REPOSO) {
        _moverTodos(ANGULO_REPOSO, driver);
        _ultimaClase = REPOSO;
        Serial.println("[Rutinas] REPOSO — servos a 0°");
        return;
    }

    uint8_t esperado = (_ultimaClase == REPOSO) ? 1 : _ultimaClase + 1;

    if (classId != esperado) {
        Serial.print("[Rutinas] Secuencia rota. Esperado: ");
        Serial.print(esperado);
        Serial.print(" | Recibido: ");
        Serial.println(classId);
        Serial.println("[Rutinas] Volviendo a REPOSO");
        _moverTodos(ANGULO_REPOSO, driver);
        _ultimaClase = REPOSO;
        return;
    }

    _moverTodos(ANGULOS_GESTOS[classId], driver);
    _ultimaClase = classId;

    Serial.print("[Rutinas] Gesto ");
    Serial.print(classId);
    Serial.print(" OK — servos a ");
    Serial.print(ANGULOS_GESTOS[classId]);
    Serial.println("°");

    // ── Al llegar a 5 → buzzer + volver a REPOSO ─────────────────
    if (classId == GESTO_5) {
        _sonarBuzzer();
        _moverTodos(ANGULO_REPOSO, driver);
        _ultimaClase = REPOSO;
        Serial.println("[Rutinas] Secuencia completa — volviendo a REPOSO");
    }
}

void Rutinas::_sonarBuzzer() {
    pinMode(PIN_BUZZER, OUTPUT);
    // Tres pitidos cortos
    for (uint8_t i = 0; i < 3; i++) {
        tone(PIN_BUZZER, 1000);   // 1000 Hz
        delay(200);
        noTone(PIN_BUZZER);
        delay(100);
    }
}

void Rutinas::_moverTodos(uint8_t angulo, Driver* driver) {
    for (uint8_t i = 0; i < NUM_SERVOS; i++) {
        driver->moverServo(i, angulo);
    }
}