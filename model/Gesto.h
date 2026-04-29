// model/Gesto.h
#pragma once
#include <Arduino.h>

enum Gesto {
    REPOSO  = 0,
    GESTO_1 = 1,
    GESTO_2 = 2,
    GESTO_3 = 3,
    GESTO_4 = 4,
    GESTO_5 = 5
};

static const uint8_t NUM_GESTOS = 6;
static const uint8_t NUM_SERVOS = 5;

static const uint8_t ANGULO_REPOSO = 0;

// Un ángulo distinto por gesto
static const uint8_t ANGULOS_GESTOS[NUM_GESTOS] = {
    0,    // REPOSO
    20,   // GESTO_1
    40,   // GESTO_2
    60,   // GESTO_3
    80,  // GESTO_4
    100   // GESTO_5
};