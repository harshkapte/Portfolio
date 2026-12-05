# Eye-Blink Tap Code Communicator

An ESP32-based wearable assistive communication prototype that converts eye-blink sequences into text using a 5 × 5 tap-code matrix. An infrared sensor is mounted on eyeglasses, with decoded characters displayed on a local 16 × 2 LCD and transmitted to another device over Wi-Fi.

## Architecture

```mermaid
flowchart TD
    A[Eye blinks] --> B[Glasses-mounted IR sensor]
    B --> C[ESP32: edge detection and timing]
    C --> D[Row and column decoding]
    D --> E[16 x 2 I2C LCD]
    D --> F[Wi-Fi remote display]
```

## Tap code

| Row / Column | 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|---|
| 1 | A | B | C/K | D | E |
| 2 | F | G | H | I | J |
| 3 | L | M | N | O | P |
| 4 | Q | R | S | T | U |
| 5 | V | W | X | Y | Z |

Blink the row number, pause, then blink the column number. For example, H is 2 blinks, a pause, then 3 blinks. C and K share a coordinate; the reference firmware outputs C.

## Hardware

- ESP32 development board
- Digital-output IR sensor mounted on glasses
- 16 × 2 LCD with I2C backpack
- Wi-Fi-capable receiving device

Reference wiring for a classic ESP32 Dev Module (verify against the actual prototype):

| Connection | ESP32 pin |
|---|---|
| IR digital output | GPIO 18 |
| LCD SDA | GPIO 21 |
| LCD SCL | GPIO 22 |
| Ground | Common GND |

Use an IR module output compatible with 3.3 V logic. Verify the LCD backpack supply and I2C pull-up voltages; use a bidirectional level shifter if the backpack pulls SDA/SCL to 5 V. Do not connect 5 V signals directly to ESP32 GPIO.

## Reference firmware

The included [Arduino sketch](firmware/EyeBlinkTapCode/EyeBlinkTapCode.ino) is a reconstructed demonstration based on the described prototype, **not the original validated firmware**. It uses an ESP32-hosted Wi-Fi access point and browser-based receiver as an example transport; the original project's Wi-Fi protocol has not been confirmed.

1. Install Arduino IDE, Espressif's ESP32 board package, and a compatible LiquidCrystal_I2C library.
2. Open the sketch and select the appropriate ESP32 board and serial port.
3. Verify sensor polarity, GPIO, LCD address (default 0x27) and timing constants.
4. Change the example access-point password before use.
5. Upload the sketch, then test with a simulated sensor input on the bench.
6. Join the access point from a receiving device and open the IP shown on the serial monitor (typically 192.168.4.1).

The reference code groups falling or rising edges according to configured sensor polarity, rejects brief changes with a debounce interval, decodes each valid coordinate pair, and serves the bounded text buffer through a local HTTP endpoint. The LCD shows the last 32 characters. The browser periodically polls for text; no internet connection is required.

## Limitations and future work

- Natural blinks may be mistaken for intentional input. A deliberate activation gesture, calibration and blink-duration classification would improve usability.
- Timing and sensor alignment must be calibrated for the individual user.
- Spaces, deletion and explicit message controls are not implemented in this example.
- Accuracy, latency, eye safety and usability have not been independently validated. This is an educational prototype, not a medical device or emergency communication system.
- Before any eye-facing test, verify optical exposure against applicable safety limits and use a suitable evaluated sensor. Do not assume a generic IR module is safe for prolonged near-eye use.
- The example HTTP service is local and unencrypted; use non-sensitive test messages only.

## Technologies

ESP32 · Embedded C++ · IR sensing · I2C · Wi-Fi · Tap-code decoding · Human–machine interfaces
