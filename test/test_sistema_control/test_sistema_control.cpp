#include <Arduino.h>
#include <unity.h>
#include "SistemaControl.h"
#include "Buzzer.h"
#include "LED.h"
#include "Ventilador.h"

void test_sistema_inicia_en_modo_automatico() {
    Buzzer buzzer(25);
    LED verde(26), rojo(27);
    Ventilador ventilador(18);
    SistemaControl sistema(&buzzer, &verde, &rojo, &ventilador, 1800, 60);

    TEST_ASSERT_TRUE(sistema.getModoAutomatico());
    TEST_ASSERT_EQUAL(1800, sistema.getUmbral());
    TEST_ASSERT_EQUAL_STRING("NORMAL", sistema.getEstado().c_str());
}

void test_sistema_cambia_a_modo_manual() {
    Buzzer buzzer(25);
    LED verde(26), rojo(27);
    Ventilador ventilador(18);
    SistemaControl sistema(&buzzer, &verde, &rojo, &ventilador, 1800, 60);

    sistema.establecerModoAutomatico(false);
    sistema.aplicarEstadoManual();

    TEST_ASSERT_FALSE(sistema.getModoAutomatico());
    TEST_ASSERT_EQUAL_STRING("MANUAL", sistema.getEstado().c_str());
}

void test_sistema_valida_umbral() {
    Buzzer buzzer(25);
    LED verde(26), rojo(27);
    Ventilador ventilador(18);
    SistemaControl sistema(&buzzer, &verde, &rojo, &ventilador, 1800, 60);

    sistema.establecerUmbral(2200);
    sistema.establecerUmbral(5000);

    TEST_ASSERT_EQUAL(2200, sistema.getUmbral());
}

void setup() {
    delay(1000);
    UNITY_BEGIN();
    RUN_TEST(test_sistema_inicia_en_modo_automatico);
    RUN_TEST(test_sistema_cambia_a_modo_manual);
    RUN_TEST(test_sistema_valida_umbral);
    UNITY_END();
}

void loop() {}
