#ifndef SISTEMA_CONTROL_H
#define SISTEMA_CONTROL_H

#include <Arduino.h>
#include "Actuador.h"

class SistemaControl {
private:
    Actuador* buzzer;
    Actuador* ledVerde;
    Actuador* ledRojo;
    Actuador* ventilador;
    int umbral;
    int histeresis;
    bool modoAutomatico;
    bool enAlerta;
    String estado;

public:
    SistemaControl(Actuador* buzzer, Actuador* ledVerde,
                   Actuador* ledRojo, Actuador* ventilador,
                   int umbralInicial, int histeresis);

    void establecerModoAutomatico(bool activar);
    void establecerUmbral(int nuevoUmbral);
    void actualizarAutomatico(int lecturaGases);
    void aplicarEstadoManual();

    bool getModoAutomatico() const;
    int getUmbral() const;
    bool getEnAlerta() const;
    const String& getEstado() const;
};

#endif
