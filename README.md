# STM32 Bare-Metal Wi-Fi Ultrasonic Range Meter

A zero-HAL, register-level embedded C firmware implementation for the **STM32F103C8Tx (Blue Pill)**. It measures real-time object distances using an **HC-SR04** ultrasonic sensor, renders live telemetry on an **SSD1306** I2C OLED display, and streams data over local Wi-Fi via an **ESP-01** transceiver.

---

## Hardware Prototype & Live Demo

![STM32 Ultrasonic Wi-Fi Distance Meter Prototype](IMG_20260808_092147.jpg)

*Live perfboard build showing the HC-SR04 sensor, SSD1306 OLED readout (`DISTANCE 17 CM / STATUS: OKAY`), ESP-01 Wi-Fi module, and synchronized TCP client telemetry (`[Server]: Dist: 17 cm`).*

---

## System Architecture

The firmware follows a strict layered architecture, decoupling high-level measurement logic from direct Cortex-M3 peripheral register manipulation.

```mermaid
flowchart TD
    subgraph APP ["1. Application Layer"]
        A1["Trigger & Echo Acquisition"]
        A2["Distance Calc & Safety Check"]
        A3["Telemetry Dispatch & UI Sync"]
    end

    subgraph DRV ["2. Bare-Metal Driver Layer"]
        D1["HC-SR04 Driver (Pulse Timing)"]
        D2["SSD1306 Driver (Framebuffer)"]
        D3["ESP-01 Driver (AT Parser)"]
    end

    subgraph MCU ["3. STM32F103 Peripheral Layer"]
        M1["GPIO & Timer (PB0 / PA0)"]
        M2["I2C1 Bus (PB6 / PB7)"]
        M3["USART1 Serial (PA9 / PA10)"]
    end

    subgraph EXT ["4. External Hardware Layer"]
        E1["HC-SR04 Sensor (5V + Divider)"]
        E2["0.96 in OLED Display (3.3V)"]
        E3["ESP-01 Wi-Fi Module (3.3V)"]
    end

    A1 --> D1
    A2 --> D1
    A3 --> D2
    A3 --> D3

    D1 --> M1
    D2 --> M2
    D3 --> M3

    M1 <--> E1
    M2 --> E2
    M3 <--> E3
```

---

## Hardware Pinout & Level Shifting

> **Voltage Warning:** The HC-SR04 `ECHO` pin outputs a **5V** TTL pulse. A resistive voltage divider (5kΩ series + 10kΩ to ground) steps this down to ≈ 3.3V before reaching `PA0` to protect the MCU.

| Subsystem | Component Pin | STM32F103 Pin | Peripheral / Mode | Notes |
| :--- | :--- | :--- | :--- | :--- |
| **HC-SR04** | `TRIG` | `PB0` | GPIO Output (Push-Pull) | 10μs trigger pulse |
| **HC-SR04** | `ECHO` | `PA0` | Timer Input / GPIO In | Via 5kΩ / 10kΩ voltage divider |
| **SSD1306** | `SCL` | `PB6` | `I2C1_SCL` (AF Open-Drain) | Display clock line |
| **SSD1306** | `SDA` | `PB7` | `I2C1_SDA` (AF Open-Drain) | Display data line |
| **ESP-01** | `RX` | `PA9` | `USART1_TX` (AF Push-Pull) | AT commands & payload out |
| **ESP-01** | `TX` | `PA10` | `USART1_RX` (Floating/Pull-Up) | AT responses & status in |
| **ESP-01** | `CH_EN`, `RST` | — | Tied to `3.3V` | Enables chip operation |
| **ESP-01** | `GPIO0`, `GPIO2` | — | `3.3V` via 10kΩ pull-ups | Ensures normal flash boot mode |

---

## Execution Pipeline

```mermaid
flowchart TD
    BOOT([System Reset]) --> SYS["Clock Tree & Register Init"]
    SYS --> OLED_INIT["SSD1306 OLED Display Init"]
    OLED_INIT --> WIFI_INIT["ESP-01 AT Reset & Wi-Fi Join"]

    subgraph LOOP ["Deterministic Main Loop"]
        direction TB
        TRIG["Assert PB0 High (10µs)"] --> WAIT_ECHO["Measure PA0 High Pulse Width"]
        WAIT_ECHO --> CALC["Compute Distance & Safety Status"]
        CALC --> DRAW["Write Framebuffer via I2C1"]
        DRAW --> SEND["Send TCP Payload via USART1"]
    end

    WIFI_INIT --> TRIG
    SEND --> TRIG
```
