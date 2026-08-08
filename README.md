# STM32 Bare-Metal Range Detector with Wi-Fi

This project features a bare-metal implementation tracking distances and piping data over local Wi-Fi nodes.

### Hardware Wiring Diagram

```mermaid
graph TD
    subgraph MCU ["STM32 Microcontroller"]
        PA0["PA0 (Echo Input)"]
        PB0["PB0 (Trig Output)"]
        PB6["PB6 (I2C1_SCL)"]
        PB7["PB7 (I2C1_SDA)"]
        PA9["PA9 (USART1_TX)"]
        PA10["PA10 (USART1_RX)"]
    end

    subgraph HCSR04 ["HC-SR04 Ultrasonic Sensor"]
        VCC_HC["VCC (5V)"]
        TRIG["TRIG"]
        ECHO["ECHO (5V Pulse)"]
        GND_HC["GND"]
    end

    subgraph OLED ["OLED Display (SSD1306)"]
        VCC_OLED["VCC (3.3V)"]
        SCL["SCL"]
        SDA["SDA"]
        GND_OLED["GND"]
    end

    subgraph ESP01 ["ESP-01 Module"]
        VCC_ESP["VCC (3.3V)"]
        CH_EN["CH_EN (3.3V)"]
        RST["RST (3.3V)"]
        TX_ESP["TX"]
        RX_ESP["RX"]
        GPIO0["GPIO0"]
        GPIO2["GPIO2"]
        GND_ESP["GND"]
    end

    %% Sensor Connections
    PB0 -->|Trigger Signal| TRIG
    ECHO -->|5kΩ Series| DIV_NODE(( ))
    DIV_NODE -->|10kΩ to GND| GND_HC
    DIV_NODE -->|3.3V Shifted Echo| PA0

    %% OLED Connections
    PB6 <--> SCL
    PB7 <--> SDA

    %% ESP-01 Connections
    PA9 -->|UART TX| RX_ESP
    TX_ESP -->|UART RX| PA10
    GPIO0 ---|10kΩ Pull-Up| VCC_3V3[(3.3V)]
    GPIO2 ---|10kΩ Pull-Up| VCC_3V3
    CH_EN --- VCC_3V3
    RST --- VCC_3V3
```

### Firmware Execution Flowchart

```mermaid
graph TD
    StartNode(Start) --> Init

    subgraph Initialization ["Initialization Sequence"]
        Init[Peripheral Initialization]
        Init --> OLED_Init["OLED Initialization"]
        OLED_Init --> ESP_Init["ESP01 AT Configuration"]
    end

    ESP_Init --> Loop_Entry

    subgraph Loop ["Main Program Loop"]
        Loop_Entry[Trigger Pulse]
        Loop_Entry --> ReadNode[Read Sensor Distance]
        ReadNode --> SendOLED[Update OLED Display]
        SendOLED --> SendESP[Transmit Data via ESP-01]
        SendESP -.-> Loop_Entry
    end
```
