# Proyecto Integrador ESP32 — Monitor de Calidad del Aire

Sistema de instrumentación basado en ESP32 para supervisar variaciones en la calidad del aire mediante un sensor MQ-135 y un sensor DHT11, con señalización local y un Dashboard HMI desarrollado con Tkinter.

## Estructura del repositorio

```text
proyecto-integrador-esp32/
├── docs/                         # Reportes y documentación académica
│   ├── reporte_etapa2.pdf
│   └── reporte_final_existente.pdf
├── diagrams/                     # Diagramas definitivos del sistema
│   └── diagrama_arquitectura.png
├── include/
│   └── ConfigHardware.h          # Configuración global de pines y parámetros
├── lib/
│   ├── SistemaControl/src/        # Lógica central y control automático
│   ├── Actuadores/src/            # Buzzer, LEDs y ventilador
│   ├── Comunicacion/src/          # Comunicación serial
│   └── Sensores/src/              # Clases base y sensores
├── software/
│   ├── main.py                    # Dashboard HMI (POO/Tkinter)
│   ├── comunicacion.py            # Acceso serial
│   └── requirements.txt
├── src/
│   └── main.cpp                   # Firmware principal ESP32
├── test/
│   ├── test_actuadores/
│   └── test_sensores/
├── platformio.ini
└── README.md
```

## Hardware

- ESP32 DevKit V1
- Sensor MQ-135 (salida analógica)
- Sensor DHT11
- Buzzer activo
- LED verde y LED rojo
- Ventilador de 5 V con etapa de potencia adecuada

**Asignación de pines:** revisar `include/ConfigHardware.h` y confirmar físicamente cada conexión antes de energizar el prototipo. `FAN_PIN` está provisionalmente en GPIO 18; debe confirmarse con el cableado real antes de cargar el firmware.

## Firmware (PlatformIO)

1. Abrir la carpeta raíz del proyecto en VS Code con PlatformIO.
2. Conectar el ESP32.
3. Compilar con `PlatformIO: Build`.
4. Cargar con `PlatformIO: Upload`.
5. Abrir el monitor serial a 115200 baudios.

Dependencias de PlatformIO declaradas en `platformio.ini`:
- Adafruit DHT sensor library
- Adafruit Unified Sensor

## Dashboard HMI (Windows)

Desde la carpeta raíz:

```powershell
py -3 -m venv .venv
.\.venv\Scripts\Activate.ps1
python -m pip install -r software\requirements.txt
python software\main.py
```

Seleccionar el puerto COM del ESP32 y presionar **Conectar**. La comunicación utiliza 115200 baudios.

La lectura serial se ejecuta en un hilo secundario y los datos se transfieren al hilo de Tkinter mediante una cola. La sección **Datos** contiene el registro de mediciones y la bitácora de eventos.

## Protocolo serial

- ESP32 → PC: `DATA,gases,temperatura,humedad,modo,umbral,buzzer,led_verde,led_rojo,ventilador,estado`
- PC → ESP32: comandos terminados en salto de línea, por ejemplo `MODE,AUTO`, `MODE,MANUAL`, `THRESHOLD,n`, `FAN,1`.

## Pendientes antes de liberar la versión final

- Confirmar que GPIO 18 corresponde al cableado real del ventilador; cambiar `FAN_PIN` si no es así.
- Verificar el pinout completo del prototipo y probar los actuadores con su etapa de potencia.
- Compilar y cargar el firmware en el ESP32 físico.
- Ejecutar el Dashboard conectado al hardware y validar recepción, envío de comandos, bitácora y gráficas.
- Registrar consumo de RAM/Flash reportado por PlatformIO y documentar la verificación de memoria.
- Incorporar el reporte de etapa 1 y confirmar si `reporte_final_existente.pdf` corresponde al reporte técnico consolidado solicitado.
- Verificar los casos de prueba de `SistemaControl` en PlatformIO.
- Actualizar los diagramas y evidencias con la versión física final.

## Seguridad

No conectar el ventilador directamente a un GPIO. Utilizar un transistor/MOSFET o módulo controlador adecuado, alimentación compatible y tierra común. Confirmar las conexiones antes de encender el sistema.
