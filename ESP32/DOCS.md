# ESP32-DevKitC V4 Documentation

## Overview
ESP32-DevKitC V4 is a small-sized ESP32-based development board produced by Espressif. It breaks out most I/O pins to pin headers on both sides for easy interfacing.

## Hardware Specifications
### Modules
The board can come with various ESP32 modules:
- **ESP32-WROOM-32E** (Recommended)
- ESP32-WROOM-32UE
- ESP32-WROVER-E / IE
- ESP32-WROOM-32D / U
- ESP32-SOLO-1

### Key Components
1.  **ESP32-WROOM-32E**: The core module.
2.  **EN Button**: Reset button.
3.  **Boot Button**: Download button. Holding **Boot** and then pressing **EN** initiates Firmware Download mode.
4.  **USB-to-UART Bridge**: Single chip (up to 3 Mbps).
5.  **Micro USB Port**: Power supply and communication.
6.  **5V Power On LED**: Turns on when connected to power.
7.  **I/O Connector**: Breakout headers.

## Pin Layout
![ESP32 DevKitC V4 Pinout](general_esp32_diagram.png)

### J2 Header (Left Side)
| No. | Name | Type | Function |
| :--- | :--- | :--- | :--- |
| 1 | 3V3 | P | 3.3V Power Supply |
| 2 | EN | I | CHIP_PU, Reset |
| 3 | VP | I | GPIO36, ADC1_CH0, S_VP |
| 4 | VN | I | GPIO39, ADC1_CH3, S_VN |
| 5 | IO34 | I | GPIO34, ADC1_CH6, VDET_1 |
| 6 | IO35 | I | GPIO35, ADC1_CH7, VDET_2 |
| 7 | IO32 | I/O | GPIO32, ADC1_CH4, TOUCH_CH9 |
| 8 | IO33 | I/O | GPIO33, ADC1_CH5, TOUCH_CH8 |
| 9 | IO25 | I/O | GPIO25, ADC2_CH8, DAC_1 |
| 10 | IO26 | I/O | GPIO26, ADC2_CH9, DAC_2 |
| 11 | IO27 | I/O | GPIO27, ADC2_CH7, TOUCH_CH7 |
| 12 | IO14 | I/O | GPIO14, ADC2_CH6, TOUCH_CH6 |
| 13 | IO12 | I/O | GPIO12, ADC2_CH5, TOUCH_CH5 |
| 14 | GND | G | Ground |
| 15 | IO13 | I/O | GPIO13, ADC2_CH4, TOUCH_CH4 |
| 16 | D2 | I/O | GPIO9, D2 (SPI Flash - Avoid using) |
| 17 | D3 | I/O | GPIO10, D3 (SPI Flash - Avoid using) |
| 18 | CMD | I/O | GPIO11, CMD (SPI Flash - Avoid using) |
| 19 | 5V | P | 5V Power Supply |

### J3 Header (Right Side)
| No. | Name | Type | Function |
| :--- | :--- | :--- | :--- |
| 1 | GND | G | Ground |
| 2 | IO23 | I/O | GPIO23 |
| 3 | IO22 | I/O | GPIO22 |
| 4 | TX | I/O | GPIO1, U0TXD (Serial TX) |
| 5 | RX | I/O | GPIO3, U0RXD (Serial RX) |
| 6 | IO21 | I/O | GPIO21 |
| 7 | GND | G | Ground |
| 8 | IO19 | I/O | GPIO19 |
| 9 | IO18 | I/O | GPIO18 |
| 10 | IO5 | I/O | GPIO5 |
| 11 | IO17 | I/O | GPIO17 (Reserved on WROVER) |
| 12 | IO16 | I/O | GPIO16 (Reserved on WROVER) |
| 13 | IO4 | I/O | GPIO4, ADC2_CH0, TOUCH_CH0 |
| 14 | IO0 | I/O | GPIO0, Boot Button |
| 15 | IO2 | I/O | GPIO2, ADC2_CH2, TOUCH_CH2 |
| 16 | IO15 | I/O | GPIO15, ADC2_CH3, TOUCH_CH3 |
| 17 | D1 | I/O | GPIO8, D1 (SPI Flash - Avoid using) |
| 18 | D0 | I/O | GPIO7, D0 (SPI Flash - Avoid using) |
| 19 | CLK | I/O | GPIO6, CLK (SPI Flash - Avoid using) |

> [!WARNING]
> Pins D0, D1, D2, D3, CMD, and CLK are used internally for SPI flash memory. Avoid using them.

## Power Supply Options
There are three mutually exclusive ways to provide power:
1.  **Micro USB Port**: Default power supply.
2.  **5V and GND header pins**
3.  **3V3 and GND header pins**

> [!ISMPORTANT]
> Power supply must be provided using **one and only one** of the options above, otherwise the board and/or the power supply source can be damaged.

## Note on C15
On earlier boards, component C15 might cause boot issues or impact GPIO0 clock signals. If these issues occur, C15 can be removed.

## Essential Links
- **User Guide**: [ESP32-DevKitC V4 User Guide](https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32/esp32-devkitc/user_guide.html)
- **Schematics**: [ESP32-DevKitC V4 Schematics](https://dl.espressif.com/dl/schematics/esp32_devkitc_v4_sch.pdf)
- **PCB Layout**: [PCB Layout PDF](https://dl.espressif.com/dl/schematics/esp32_devkitc_v4_pcb_layout.pdf)
- **Datasheet**: [ESP32-WROOM-32E Datasheet](https://www.espressif.com/sites/default/files/documentation/esp32-wroom-32e_esp32-wroom-32ue_datasheet_en.pdf)
- **ESP-IDF Getting Started**: [ESP-IDF Programming Guide](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/get-started/index.html)
