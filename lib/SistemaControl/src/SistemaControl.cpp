#include "SistemaControl.h"

SistemaControl::SistemaControl(Actuador* buzzerRef, Actuador* ledVerdeRef,
                               Actuador* ledRojoRef, Actuador* ventiladorRef,
                               int umbralInicial, int histeresisValor)
    : buzzer(buzzerRef), ledVerde(ledVerdeRef), ledRojo(ledRojoRef),
      ventilador(ventiladorRef), umbral(umbralInicial),
      histeresis(histeresisValor), modoAutomatico(true),
      enAlerta(false), estado("NORMAL") {}

void SistemaControl::establecerModoAutomatico(bool activar) {
    modoAutomatico = activar;
    if (!activar) {
        enAlerta = false;
        estado = "MANUAL";
    }
}

void SistemaControl::establecerUmbral(int nuevoUmbral) {
    if (nuevoUmbral > 0 && nuevoUmbral <= 4095) umbral = nuevoUmbral;
}

void SistemaControl::actualizarAutomatico(int lecturaGases) {
    if (!modoAutomatico) return;

    const int limiteDesactivacion = min(4095, umbral + histeresis);
    if (!enAlerta && lecturaGases <= umbral) enAlerta = true;
    else if (enAlerta && lecturaGases > limiteDesactivacion) enAlerta = false;

    if (enAlerta) {
        estado = "ALERTA";
        buzzer->encender();
        ledVerde->apagar();
        ledRojo->encender();
        ventilador->encender();
    } else {
        estado = "NORMAL";
        buzzer->apagar();
        ledVerde->encender();
        ledRojo->apagar();
        ventilador->apagar();
    }
}

void SistemaControl::aplicarEstadoManual() {
    if (!modoAutomatico) estado = "MANUAL";
}

bool SistemaControl::getModoAutomatico() const { return modoAutomatico; }
int SistemaControl::getUmbral() const { return umbral; }
bool SistemaControl::getEnAlerta() const { return enAlerta; }
const String& SistemaControl::getEstado() const { return estado; }
