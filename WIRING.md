# Guía de Conexiones - Robot Futbolista Arduino Nano

Esta guía detalla el cableado eléctrico y la interconexión de señales entre la placa Arduino Nano, el controlador de motores L298N, los motores de corriente continua (motorreductores), el módulo Bluetooth HC-05/06 y la fuente de alimentación (portapilas 18650).

---

## 1. Regla Crítica: Masa Común (GND)

Para que las señales lógicas de la placa Arduino Nano puedan controlar correctamente el driver de motores L298N y el módulo Bluetooth, **todas las referencias de tierra (GND) deben estar unidas**.
* El cable de tierra del portapilas, el GND del L298N, el GND del módulo Bluetooth y el GND de Arduino Nano deben conectarse al mismo punto eléctrico. Sin esta conexión común, las señales de control no funcionarán.

---

## 2. Diagrama de Conexiones

### 2.1. Alimentación y Energía

Se asume el uso de un portapilas para dos baterías 18650 en serie (voltaje nominal de ~7.4V - 8.4V).

| Origen (Componente) | Destino (Componente / Pin) | Función |
| :--- | :--- | :--- |
| Portapilas **(+) Rojo** | L298N **Bornera 12V** (VCC) | Alimentación del puente H y motores |
| Portapilas **(-) Negro** | L298N **Bornera GND** | Referencia de masa principal |
| L298N **Bornera GND** | Arduino Nano **Pin GND** | Masa común de control |
| L298N **Bornera 5V** | Arduino Nano **Pin 5V** | Alimentación de la placa (ver nota abajo) |

> [!IMPORTANT]
> **Nota de Alimentación por USB**: Si el Arduino Nano está conectado a la PC mediante cable USB (para programación o monitoreo serial), **no conecte** la bornera 5V del L298N al pin 5V del Arduino Nano. Mantenga únicamente la conexión de GND.

---

### 2.2. Señales de Control de Motores (Arduino Nano ──> L298N)

*Nota: Retire los jumpers físicos de plástico colocados en los pines ENA y ENB del módulo L298N para poder controlar la velocidad mediante modulación por ancho de pulsos (PWM).*

| Pin Arduino Nano | Pin L298N | Descripción / Función |
| :--- | :--- | :--- |
| **D9 (PWM)** | **ENA** | Señal PWM - Velocidad Motor Izquierdo |
| **D2** | **IN1** | Dirección A - Motor Izquierdo |
| **D4** | **IN2** | Dirección B - Motor Izquierdo |
| **D10 (PWM)** | **ENB** | Señal PWM - Velocidad Motor Derecho |
| **D7** | **IN3** | Dirección A - Motor Derecho |
| **D8** | **IN4** | Dirección B - Motor Derecho |

---

### 2.3. Módulo Bluetooth HC-05/06 (Arduino Nano ──> Bluetooth)

El módulo Bluetooth se comunica mediante puerto Serie por hardware utilizando los pines RX/TX del Arduino Nano.

| Pin Arduino Nano | Pin HC-05/06 | Descripción / Función |
| :--- | :--- | :--- |
| **5V** | **VCC** | Alimentación del módulo |
| **GND** | **GND** | Referencia de masa común |
| **RX (D0)** | **TXD** | Recepción de datos del Arduino (Transmisión del BT) |
| **TX (D1)** | **RXD** | Transmisión de datos del Arduino (Recepción del BT) * |

> [!WARNING]
> **Desconexión durante la carga de código**: Al programar o subir código al Arduino Nano a través del cable USB, **debe desconectar físicamente** los pines RX/TX del módulo Bluetooth. Dado que el programador USB de la placa comparte este canal serie por hardware, la interferencia del módulo Bluetooth impedirá la carga correcta del firmware.

> [!TIP]
> ** Nota de nivel de voltaje**: El pin RXD del HC-05/06 funciona idealmente con lógica de 3.3V. Dado que los pines del Arduino Nano operan a 5V, se recomienda colocar un divisor de tensión simple (por ejemplo, una resistencia de 1kΩ y otra de 2kΩ) entre el pin TX (D1) del Arduino y el pin RXD del módulo Bluetooth para protegerlo contra sobretensiones.

---

### 2.4. Salida a Motores (L298N ──> Motorreductores)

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
     * **Pata negativa (-)** (pata más corta, marcada con una banda gris o blanca con el signo `-`) ──> Bornera **GND** (junto al negativo del portapilas y el GND de la placa).

