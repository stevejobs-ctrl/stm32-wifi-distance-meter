# STM32 Bare-Metal Wi-Fi Ultrasonic Range Meter

Firmware for the **STM32F103C8Tx (Blue Pill)** that measures real-time object distance with an **HC-SR04** sensor, updates an **SSD1306** OLED screen, and streams readings over local Wi-Fi via an **ESP-01** module.

---

## Live Prototype

<p align="center">
  <img src="IMG_20260808_092147.jpg" alt="STM32 Ultrasonic Wi-Fi Distance Meter Prototype" width="320">
</p>

*Live perfboard build showing the HC-SR04 sensor, SSD1306 OLED readout (`DISTANCE 17 CM / STATUS: OKAY`), ESP-01 Wi-Fi module, and synchronized TCP client telemetry (`[Server]: Dist: 17 cm`).*

---

## Layered Architecture

```text
+-------------------------------------------------------------------+

|                      1. APPLICATION LAYER                         |
|  [ Pulse Acquisition ]   [ Range & Status ]   [ UI & Telemetry ]  |
+------------+---------------------+--------------------+-----------+

             |                     |                    |
             v                     v                    v
+-------------------------------------------------------------------+

|                    2. BARE-METAL DRIVER LAYER                     |
|  [ HC-SR04 Driver ]      [ SSD1306 Driver ]   [ ESP-01 Parser ]   |
+------------+---------------------+--------------------+-----------+

             |                     |                    |
             v                     v                    v
+-------------------------------------------------------------------+

|                    3. MCU PERIPHERAL REGISTERS                    |
|  [ GPIO & Timer ]        [ I2C1 Interface ]   [ USART1 Serial ]   |
+------------+---------------------+--------------------+-----------+

             |                     |                    |
             v                     v                    v
+-------------------------------------------------------------------+

|                      4. EXTERNAL HARDWARE                         |
|  [ 5V Sensor + Divider ] [ 3.3V OLED Screen ] [ 3.3V Wi-Fi Chip ] |
+-------------------------------------------------------------------+
```

---

## Hardware Wiring

> **Level-Shifting Note:** The HC-SR04 `ECHO` pin outputs 5V TTL logic, so a 5kΩ + 10kΩ resistive voltage divider drops the signal to ≈ 3.3V before entering `PA0`.

* **Ultrasonic Sensor:** `TRIG` on `PB0` (push-pull output); `ECHO` on `PA0` (input via voltage divider).
* **OLED Display:** `SCL` on `PB6` (`I2C1_SCL`) and `SDA` on `PB7` (`I2C1_SDA`), both open-drain at 3.3V.
* **Wi-Fi Module:** MCU `PA9` (`USART1_TX`) to module `RX`; `PA10` (`USART1_RX`) to module `TX`.
* **Boot & Enable Lines:** Tie `CH_EN` and `RST` to 3.3V, and pull `GPIO0` and `GPIO2` up to 3.3V through 10kΩ resistors.

---

## Execution Flow

```text
      ( System Reset )
             |
             v
  [ Configure Clocks & GPIO ]
             |
             v
  [ Initialize Screen & Wi-Fi ]
             |
             +----------------------------+
             v                            |
  [ Send 10us Trigger Pulse ]             |

             |                            |
             v                            |
  [ Measure Echo Pulse Width ]            |

             |                            |
             v                            |
  [ Compute Distance & Status ]           |

             |                            |
             v                            |
  [ Update OLED Framebuffer ]             |

             |                            |
             v                            |
  [ Transmit Reading via UART ] ----------+
```
