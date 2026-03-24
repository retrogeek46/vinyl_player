# 🎸 Vinyl Player (RFID + ESP32-C3)

A smart vinyl player built around the **XIAO ESP32-C3** that combines physical interaction with digital music streaming. It uses an RFID reader to identify "records" (tags) and a Hall sensor on the tone arm to control playback.

## ✨ Features

- **Decoupled Playback Logic**:
  - Scanning an RFID tag "stages" the album/playlist in memory.
  - Putting the **Tone Arm DOWN** triggers the music server to play or resume.
  - Lifting the **Tone Arm UP** immediately pauses the music.
- **NDEF Tag Routing**: Support for native NDEF-encoded tags.
  - `playlist:NAME`
  - `album:NAME`
  - `artist:NAME`
  - `track:NAME`
- **Motorized Platter**: A stepper motor spins the platter when music is playing, with smooth acceleration and deceleration.
- **Web Dashboard**: Real-time status monitor and basic controls accessible via `http://[DEVICE_IP]`.
- **Dynamic Configuration**: WiFi and Server settings handled via a `.env` file for easy environment switching.

## 🛠️ Hardware Setup

- **Microcontroller**: XIAO ESP32-C3
- **RFID Reader**: MFRC522 (connected via SPI)
- **Motor**: Stepper Motor (driven by ULN2003 or equivalent)
- **Sensor**: Hall Effect Sensor (for tone arm position)
- **Display**: 128x64 OLED (I2C)

### 📌 Pin Mapping (XIAO ESP32-C3)
| Component | Pin | Function |
|-----------|-----|----------|
| **SPI SCK** | GPIO 8 | RFID Clock |
| **SPI MISO** | GPIO 9 | RFID Data Out |
| **SPI MOSI** | GPIO 10 | RFID Data In |
| **RFID SS** | GPIO 21 | RFID Chip Select |
| **Hall Sensor** | GPIO 20 | Tone Arm Detection |
| **Motor I1-I4**| GPIO 2, 3, 4, 5 | Stepper Control |
| **I2C SDA/SCL**| GPIO 6, 7 | Display / Expander |

## 🚀 Getting Started

1.  **Configure Environment**:
    - Rename/Edit the included `.env` file with your details:
      ```bash
      WIFI_SSID="Your_SSID"
      WIFI_PASSWORD="Your_Password"
      SERVER_URL="http://192.168.1.13:8080/"
      ```
2.  **Upload Code**:
    - Use PlatformIO to compile and upload:
      ```bash
      pio run -e xiao_esp32c3 -t upload
      ```
3.  **Encode Tags**:
    - Use a phone (like the "NFC Tools" app) to write **Text** records to your tags with prefixes like `playlist:Study`.

## 📜 API Interaction

The ESP32 communicates with a central music server using two primary endpoints:
- `POST /play`: Sends JSON payload `{"action": "param"}` (e.g., `{"playlist": "Chill"}`).
- `GET /status`: Retrieves current playback state to decide between `/play` or `/resume`.
- `POST /pause`: Remote pause command.

## ⚖️ License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
