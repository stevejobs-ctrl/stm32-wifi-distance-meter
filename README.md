# STM32 Bare-Metal Range Detector with Wi-Fi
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
%%{init: {'theme':'base', 'themeVariables': { 'primaryColor': '#FDFDFA', 'edgeLabelBackground':'#f4f4f4', 'tertiaryColor': '#fff'}}}%%
graph TD
    %% Define Node Styles (Professional, light-colored boxes)
    classDef initial fill:#E6F3FF,stroke:#005691,stroke-width:2px,rx:15,ry:15,color:#000;
    classDef process fill:#E6FFE6,stroke:#006B3C,stroke-width:1.5px,color:#000;
    classDef large_process fill:#FFFFE0,stroke:#FF8C00,stroke-width:1.5px,color:#000;
    classDef sub_details fill:#F8F8F8,stroke:#CCCCCC,stroke-dasharray: 5 5,color:#444;

    %% Define Flow and Content
    Start(Start)
    Start --> Init

    subgraph "Initialization Sequence"
        Init[Peripheral Initialization<br/><i>(GPIO, I2C, UART, TIMER, DMA)</i>]
        Init --> OLED_Init
        OLED_Init["OLED Initialization<br/>& Fixed Texts"]
        OLED_Init --> ESP_Init
        ESP_Init["ESP01 Initialization and Configuration<br/>ie: AT commands<br/>(Set SSID/Pass & Dual Mode)"]
    end

    ESP_Init --> Loop_Entry

    subgraph Loop ["Infinite Main Loop"]
        Loop_Entry[Trigger Pulse]
        Loop_Entry --> Read
        Read[Read distance]
        Read --> SendOLED
        SendOLED[Send to I2C [OLED]]
        SendOLED --> SendESP
        SendESP[UART [ESP]]
        SendESP -.-> Loop_Entry %% Feedback loop back to start of sequence
    end

    %% Apply Styles
    class Start initial;
    class Init,OLED_Init,ESP_Init,Loop_Entry,Read,SendOLED,SendESP process;
    class Loop large_process;
```
