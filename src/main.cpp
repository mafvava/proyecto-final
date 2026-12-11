#include <Arduino.h>
#include <math.h>

#include "ConfigHardware.h"

#include "Sensor.h"
#include "SensorMQ135.h"
#include "SensorDHT11.h"

#include "Actuador.h"
#include "Buzzer.h"
#include "LED.h"
#include "Ventilador.h"

#include "ComunicacionSerial.h"
#include "SistemaControl.h"

// ========================================================
// SENSORES MQ-135 y DHT11
// ========================================================

SensorMQ135 sensorGases(MQ135_PIN);
SensorDHT11 sensorClima(DHT_PIN);

// ========================================================
// ACTUADORES
// ========================================================

Buzzer buzzer(BUZZER_PIN);
LED ledVerde(LED_VERDE_PIN);
LED ledRojo(LED_ROJO_PIN);
Ventilador ventilador(FAN_PIN);

// ========================================================
// COMUNICACIÓN
// ========================================================

ComunicacionSerial comunicacion;
SistemaControl sistema(&buzzer, &ledVerde, &ledRojo, &ventilador,
                      UMBRAL_GASES_INICIAL, 60);

// ========================================================
// POLIMORFISMO
// ========================================================

Sensor* sensores[] = {
    &sensorGases,
    &sensorClima
};

Actuador* actuadores[] = {
    &buzzer,
    &ledVerde,
    &ledRojo,
    &ventilador
};

// ========================================================
// VARIABLES DEL SISTEMA
// ========================================================

unsigned long tiempoAnterior = 0;

// Variables filtradas y respaldadas para máxima precisión
float gasFiltrado = -1.0f;
float ultimaTempValida = 25.0f;
float ultimaHumValida = 50.0f;

// ========================================================
// INICIALIZACIÓN
// ========================================================

void iniciarSensores() {
    analogReadResolution(12); // Asegura resolución exacta de 0 a 4095
    for (Sensor* sensor : sensores) {
        sensor->iniciar();
    }
}

void iniciarActuadores() {
    for (Actuador* actuador : actuadores) {
        actuador->iniciar();
    }

    buzzer.apagar();
    ledVerde.encender();
    ledRojo.apagar();
    ventilador.apagar();
}

// ========================================================
// ACTUALIZACIÓN Y FILTRADO DE SENSORES
// ========================================================

void actualizarSensores() {
    for (Sensor* sensor : sensores) {
        sensor->actualizar();
    }

    // Filtro EMA (alpha = 0.25) para reducir ruido del ADC del ESP32 en MQ-135
    int lecturaCruda = constrain(sensorGases.getLectura(), 0, 4095);
    if (gasFiltrado < 0.0f) {
        gasFiltrado = (float)lecturaCruda;
    } else {
        gasFiltrado = (0.25f * lecturaCruda) + (0.75f * gasFiltrado);
    }

    // Protección contra lecturas NaN o fuera de rango del DHT11
    float t = sensorClima.getTemperatura();
    float h = sensorClima.getHumedad();

    if (!isnan(t) && t >= -40.0f && t <= 85.0f) {
        ultimaTempValida = t;
    }
    if (!isnan(h) && h >= 0.0f && h <= 100.0f) {
        ultimaHumValida = h;
    }
}

// ========================================================
// CONTROL MANUAL Y COMANDOS DE PYTHON
// ========================================================

void procesarComando(String comando) {
    comando.trim();

    if (comando == "MODE,AUTO") {
        sistema.establecerModoAutomatico(true);
        return;
    }

    if (comando == "MODE,MANUAL") {
        sistema.establecerModoAutomatico(false);
        return;
    }

    if (comando.startsWith("THRESHOLD,")) {
        int nuevoUmbral = comando.substring(10).toInt();
        if (nuevoUmbral > 0 && nuevoUmbral <= 4095) {
            sistema.establecerUmbral(nuevoUmbral);
        }
        return;
    }

    if (sistema.getModoAutomatico()) {
        return;
    }

    if (comando == "BUZZER,1") buzzer.encender();
    else if (comando == "BUZZER,0") buzzer.apagar();
    else if (comando == "FAN,1") ventilador.encender();
    else if (comando == "FAN,0") ventilador.apagar();
    else if (comando == "LED_GREEN,1") ledVerde.encender();
    else if (comando == "LED_GREEN,0") ledVerde.apagar();
    else if (comando == "LED_RED,1") ledRojo.encender();
    else if (comando == "LED_RED,0") ledRojo.apagar();
}

void recibirComandos() {
    String comando;
    if (comunicacion.recibirComando(comando)) {
        procesarComando(comando);
    }
}

// ========================================================
// ENVÍO DE MEDICIONES A PYTHON
// ========================================================

void enviarDatos() {
    comunicacion.enviarDatos(
        (int)roundf(gasFiltrado),
        ultimaTempValida,
        ultimaHumValida,
        sistema.getModoAutomatico(),
        sistema.getUmbral(),
        buzzer.getEstado(),
        ledVerde.getEstado(),
        ledRojo.getEstado(),
        ventilador.getEstado(),
        sistema.getEstado()
    );
}

// ========================================================
// SETUP Y LOOP
// ========================================================

void setup() {
    comunicacion.iniciar(VELOCIDAD_SERIAL);
    iniciarSensores();
    iniciarActuadores();
    tiempoAnterior = millis();
}

void loop() {
    recibirComandos();

    unsigned long tiempoActual = millis();

    if (tiempoActual - tiempoAnterior >= INTERVALO_LECTURA) {
        tiempoAnterior = tiempoActual;

        actualizarSensores();

        if (sistema.getModoAutomatico()) {
            sistema.actualizarAutomatico((int)roundf(gasFiltrado));
        } else {
            sistema.aplicarEstadoManual();
        }

        enviarDatos();
    }
}