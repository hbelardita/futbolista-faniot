# Robot Futbolista - Faniot ESP32 & L298N

Este proyecto contiene el firmware de control para un robot futbolista basado en la placa **Faniot (derivada de ESP32)**, un driver de motores **L298N** y dos motorreductores plásticos alimentados por celdas **18650**. 

El robot se controla de forma inalámbrica a través de una conexión Bluetooth clásico, procesando comandos de dirección y velocidad enviados desde un teléfono móvil (por ejemplo, con la aplicación *Bluetooth RC Controller*) o desde un terminal serial.

---

## 🏗️ Estructura del Código

*   `src/main.cpp`: Punto de entrada del firmware. Configura el Bluetooth Serial bajo el nombre `"FutbolRobot"` y parsea en tiempo real los caracteres recibidos.
*   `include/MotorController.h` / `src/MotorController.cpp`: Clase controladora que encapsula la lógica del puente H L298N. Implementa un escalado seguro de pines (primero configura dirección, luego velocidad por PWM) para evitar picos de corriente perjudiciales para el chip.
*   `test/test_main.cpp`: Pruebas unitarias nativas (corren en la PC host) para asegurar que el mapeo de pines, el control PWM y la secuencia de seguridad funcionen lógicamente sin necesidad de conectar la placa física.
*   `WIRING.md`: Guía detallada paso a paso del cableado de los componentes, la regla de masa común (GND) y la colocación del capacitor de filtrado electrolítico.

---

## ⚡ Entornos de Compilación (PlatformIO)

El archivo `platformio.ini` está estructurado con herencia de entornos para separar el firmware de desarrollo de la versión final de juego:

1.  **Entorno de Depuración (Debug)**:
    ```bash
    pio run -e esp32dev-debug -t upload
    ```
    Compila el código con el flag `-DDEBUG_MOTOR` activo. Imprime por la consola serie física (puerto USB a 115200 baudios) el estado de los pines y del driver para diagnosticar problemas en tiempo real:
    ```text
    [DEBUG] Speed set to: 80%
    [DEBUG] Motor action: F | PWM: 204 | Pins IN1-4: 1010
    ```

2.  **Entorno Final (Release)**:
    ```bash
    pio run -e esp32dev-release -t upload
    ```
    Compila el código desactivando los prints seriales de debug en tiempo de compilación. Esto remueve el código inútil del binario, reduciendo su peso y optimizando los ciclos del procesador ESP32 para el partido.

3.  **Entorno de Pruebas (Native)**:
    ```bash
    pio test -e native
    ```
    Ejecuta la suite de pruebas unitarias lógicas en tu PC sin necesidad de flashear la placa.

---

## 📱 Configuración del Control y Terminal Bluetooth

El decodificador del robot está diseñado para procesar caracteres individuales. Si utilizás una aplicación de terminal Bluetooth (como *Serial Bluetooth Terminal*) en tu celular para depurar o enviar comandos de forma manual:

1.  **Eco Local (Local Echo)**: Habilitá esta opción en la app móvil si querés visualizar en la pantalla del celular la letra que acabás de tipear.
2.  **Enviar al presionar Enter (Send on Enter)**: Habilitá esta opción en la terminal para que los caracteres se despachen inmediatamente al pulsar la tecla de envío o Enter en el teclado de tu móvil.
3.  **Filtro de Ruido**: No te preocupes por los retornos de carro (`\r`) o saltos de línea (`\n`) que envían los terminales automáticos al presionar Enter. El parser de la placa Faniot está programado para **ignorar cualquier carácter no mapeado**, por lo que los comandos de control (`F`, `B`, `L`, `R`, `S`, `0`-`9`, `q`) se procesarán de forma instantánea y limpia sin interferencias.
