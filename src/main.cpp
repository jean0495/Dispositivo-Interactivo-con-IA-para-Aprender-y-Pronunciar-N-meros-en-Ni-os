// src/main.cpp
#include "LectorBLE.h"
#include "Rutinas.h"
#include "Driver.h"

Driver    driver;
Rutinas   rutinas;
LectorBLE lectorBLE;

void setup() {
    Serial.begin(9600);
    lectorBLE.iniciar();
    driver.iniciar();
    Serial.println("[Sistema listo. Escribe 0-5 para ejecutar un gesto]");
}

void loop() {
    driver.actualizar();       // detiene continuos cuando vence su tiempo

    lectorBLE.actualizar();
    if (lectorBLE.hayDatos()) {
        uint8_t id = lectorBLE.leer();
        rutinas.despachar(id, &driver);
    }
}