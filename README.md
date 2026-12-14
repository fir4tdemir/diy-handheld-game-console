# DIY Arduino Handheld Game Console
<img width="720" height="1280" alt="DIY Handheld Game Console" src="https://github.com/user-attachments/assets/7efcdadb-2cd5-4361-8881-42ec9f753831" />


Arduino Nano ve 1.28 inç yuvarlak TFT LCD ekran (GC9A01) kullanılarak geliştirilmiş taşınabilir el oyun konsolu projesi.

## Özellikler
- **Ekran:** 240x240 piksel yuvarlak TFT LCD (Software SPI tabanlı titreşimsiz çizim)
- **Kontroller:** Çift eksenli analog joystick (basmalı butonlu) + 4 adet aksiyon butonu
- **Ses:** Buzzer ile oyun içi ses efektleri
- **Oyunlar:** Orb Jumper ve 2D Starfighter

## Malzeme Listesi (BOM)
- 1x Arduino Nano (ATmega328P)
- 1x 1.28" Yuvarlak TFT LCD Ekran Modülü (GC9A01)
- 1x Çift Eksenli Analog Joystick Modülü (KY-023)
- 4x Push Buton (Tactile Switch)
- 1x Buzzer
- 1x Açma/Kapama Anahtarı (SPST)
- 1x 9V Pil ve Pil Klipsi
- Delikli Pertinaks ve Bağlantı Kabloları

## Pin Bağlantıları

| Bileşen | Bileşen Pini | Arduino Nano Pini |
| :--- | :--- | :--- |
| **GC9A01 Ekran** | VCC / BLK | 3V3 |
| **GC9A01 Ekran** | GND | GND |
| **GC9A01 Ekran** | SCL (SCK) | D13 |
| **GC9A01 Ekran** | SDA (MOSI) | D11 |
| **GC9A01 Ekran** | RES (RST) | D8 |
| **GC9A01 Ekran** | DC | D9 |
| **GC9A01 Ekran** | CS | D10 |
| **Analog Joystick** | VCC / GND | 5V / GND |
| **Analog Joystick** | VRx / VRy / SW | A0 / A1 / D2 |
| **Buton 1–4** | Sinyal Uçları | D3, D4, D5, D6 |
| **Buzzer** | + / - | D7 / GND |
| **9V Pil** | + (Anahtarlı) / - | VIN / GND |

[DIY Handheld Game Console.pdf](https://github.com/user-attachments/files/36345249/DIY.Handheld.Game.Console.pdf)

## Şema ve Dokümantasyon
Devrenin KiCad tasarım dosyalarına ve şema çizimine [`code/`](code/starfighter_2d/) klasöründen ulaşabilirsiniz.
