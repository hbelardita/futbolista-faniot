# Guía de Conexiones - Robot Futbolista Faniot ESP32

Esta guía detalla el cableado eléctrico y la interconexión de señales entre la placa Faniot (ESP32), el controlador de motores L298N, los motores de corriente continua (motorreductores) y la fuente de alimentación (portapilas 18650).

---

## 1. Regla Crítica: Masa Común (GND)

Para que las señales lógicas de la placa Faniot puedan controlar correctamente el driver de motores L298N, **todas las referencias de tierra (GND) deben estar unidas**.
* El cable de tierra del portapilas, el GND del L298N y el GND de la Faniot deben conectarse al mismo punto eléctrico. Sin esta conexión, los motores no responderán o girarán sin control.

---

## 2. Diagrama de Conexiones

### 2.1. Alimentación y Energía

Se asume el uso de un portapilas para dos baterías 18650 en serie (voltaje nominal de ~7.4V - 8.4V).

| Origen (Componente) | Destino (Componente / Pin) | Función |
| :--- | :--- | :--- |
| Portapilas **(+) Rojo** | L298N **Bornera 12V** (VCC) | Alimentación del puente H y motores |
| Portapilas **(-) Negro** | L298N **Bornera GND** | Referencia de masa principal |
| L298N **Bornera GND** | Faniot **Pin GND** | Masa común de control |
| L298N **Bornera 5V** | Faniot **Pin 5V** | Alimentación de la placa (ver nota abajo) |

> [!IMPORTANT]
> **Nota de Alimentación por USB**: Si la placa Faniot está conectada a la PC mediante cable USB (para programación o monitoreo serial), **no conecte** la bornera 5V del L298N al pin 5V de la Faniot. Mantenga únicamente la conexión de GND.

---

### 2.2. Señales de Control (Faniot ESP32 ──> L298N)

*Nota: Retire los jumpers físicos de plástico colocados en los pines ENA y ENB del módulo L298N para poder controlar la velocidad mediante modulación por ancho de pulsos (PWM).*

| Pin Faniot (ESP32) | Pin L298N | Descripción / Función |
| :--- | :--- | :--- |
| **GPIO 32** | **ENA** | Señal PWM - Velocidad Motor Izquierdo |
| **GPIO 33** | **IN1** | Dirección A - Motor Izquierdo |
| **GPIO 25** | **IN2** | Dirección B - Motor Izquierdo |
| **GPIO 23** | **ENB** | Señal PWM - Velocidad Motor Derecho |
| **GPIO 19** | **IN3** | Dirección A - Motor Derecho |
| **GPIO 18** | **IN4** | Dirección B - Motor Derecho |

---

### 2.3. Salida a Motores (L298N ──> Motorreductores)

| Salida L298N | Destino (Motor / Conexión) |
| :--- | :--- |
| **OUT1** | Terminal 1 - Motor Izquierdo |
| **OUT2** | Terminal 2 - Motor Izquierdo |
| **OUT3** | Terminal 1 - Motor Derecho |
| **OUT4** | Terminal 2 - Motor Derecho |

---

## 3. Guía de Diagnóstico Rápido

1. **El robot gira en sentido opuesto**: Si al enviar el comando de avance (`F`) uno de los motores gira hacia atrás, invierta la posición de los dos cables de ese motor en la bornera `OUT` correspondiente del L298N.
2. **Reinicio de la placa (Brownout)**: Si al acelerar al máximo el robot se reinicia o pierde la conexión Bluetooth, es probable que los motores estén demandando más corriente de la que las baterías pueden suministrar instantáneamente.
   * **Solución (Capacitor de Filtrado)**: Conecte un capacitor electrolítico de 470 µF o 1000 µF (especificado para 16V o 25V) directamente en las borneras del L298N para absorber picos de corriente:
     * **Pata positiva (+)** (pata más larga, sin banda en el cuerpo) ──> Bornera **12V** (junto al positivo del portapilas).
     * **Pata negativa (-)** (pata más corta, marcada con una banda gris o blanca con el signo `-`) ──> Bornera **GND** (junto al negativo del portapilas y el GND de la Faniot).

