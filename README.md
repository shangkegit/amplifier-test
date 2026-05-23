# MAX98357 Amplifier Test

ESP32-S3 I2S output test for MAX98357 amplifier module.

## Wiring

| MAX98357 Pin | ESP32-S3 GPIO |
|-------------|---------------|
| DIN | GPIO 7 |
| BCLK | GPIO 15 |
| LRC | GPIO 16 |
| GAIN | GND (9dB) |
| SD | 3.3V (enabled) |
| VIN | 3.3V |
| GND | GND |

## Usage

1. Open `amplifier_test.ino` in Arduino IDE
2. Select board: **ESP32S3 Dev Module**
3. Flash and open Serial Monitor (115200 baud)
4. You should hear a 440Hz beep pattern: beep-beep-beep...

## Expected Result

- If you hear beeps: hardware is fine, issue is in xiaozhi-esp32 software
- If no sound: check wiring, try a different MAX98357 module, or check speaker
