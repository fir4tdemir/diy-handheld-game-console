# DIY Arduino Handheld Game Console
<img width="720" height="1280" alt="DIY Handheld Game Console" src="https://github.com/user-attachments/assets/7efcdadb-2cd5-4361-8881-42ec9f753831" />


# DIY Arduino Handheld Game Console

A portable handheld gaming console built using an Arduino Nano and a 1.28-inch round TFT LCD display (GC9A01).

## Features
- **Display:** 240x240 pixel round TFT LCD (flicker-free rendering using Software SPI)
- **Controls:** Dual-axis analog joystick (with integrated push-button) + 4 tactile action buttons
- **Audio:** Piezo buzzer for in-game sound effects
- **Games:** Orb Jumper and 2D Starfighter

## Bill of Materials (BOM)
- 1x Arduino Nano (ATmega328P)
- 1x 1.28" Round TFT LCD Display Module (GC9A01)
- 1x Dual-Axis Analog Joystick Module (KY-023)
- 4x Tactile Push Buttons
- 1x Buzzer
- 1x Power Toggle Switch (SPST)
- 1x 9V Battery and Battery Clip
- Perfboard and Jumper Wires

## Pinout & Wiring

| Component | Component Pin | Arduino Nano Pin |
| :--- | :--- | :--- |
| **GC9A01 Display** | VCC / BLK | 3V3 |
| **GC9A01 Display** | GND | GND |
| **GC9A01 Display** | SCL (SCK) | D13 |
| **GC9A01 Display** | SDA (MOSI) | D11 |
| **GC9A01 Display** | RES (RST) | D8 |
| **GC9A01 Display** | DC | D9 |
| **GC9A01 Display** | CS | D10 |
| **Analog Joystick** | VCC / GND | 5V / GND |
| **Analog Joystick** | VRx / VRy / SW | A0 / A1 / D2 |
| **Buttons 1–4** | Signal Pins | D3, D4, D5, D6 |
| **Buzzer** | + / - | D7 / GND |
| **9V Battery** | + (Switched) / - | VIN / GND |

[DIY Handheld Game Console.pdf](https://github.com/user-attachments/files/36345249/DIY.Handheld.Game.Console.pdf)

## Şema ve Dokümantasyon
Devrenin KiCad tasarım dosyalarına ve şema çizimine [`code/`](code/starfighter_2d/) klasöründen ulaşabilirsiniz.
