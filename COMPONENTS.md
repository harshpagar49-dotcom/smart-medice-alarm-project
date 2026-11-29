# Hardware Components
## Smart Medicine Alarm using ESP32

This list reflects the completed practical hardware: one ESP32 development board, one buzzer and two push buttons.

## 1. Hardware bill of materials

| Component | Quantity | Purpose / connection |
|---|---:|---|
| ESP32 development board | 1 | Main controller; runs reminder logic and Wi-Fi/NTP |
| Active buzzer or compatible driver | 1 | Audible alert; controlled from GPIO 25 |
| Push button – Snooze | 1 | GPIO 18 to GND; pauses an active alarm for 10 minutes |
| Push button – Stop | 1 | GPIO 19 to GND; stops alarm or cancels pending snooze |
| Jumper wires | As required | Component connections |
| USB cable and suitable USB power supply | 1 each | Powers and programs the ESP32 |

**Buzzer note:** Firmware output is intended for an active buzzer or suitable driver that activates on a HIGH control signal. Confirm the buzzer's voltage and current rating. If it draws more current than a GPIO can safely supply, use a transistor/driver stage and suitable supply.

## 2. Software requirements

- Arduino IDE.
- ESP32 board support package for Arduino.
- Built-in ESP32 Wi-Fi and time libraries: `WiFi.h` and `time.h`.

No external RTC, LCD or LED is used in this build.

## 3. Pin assignment

| ESP32 pin | Connected component | Firmware mode |
|---|---|---|
| GPIO 25 | Buzzer / driver control | OUTPUT |
| GPIO 18 | Snooze button to GND | INPUT_PULLUP |
| GPIO 19 | Stop button to GND | INPUT_PULLUP |
| GND | Other terminal of both buttons | Common ground |

## 4. Electrical precautions

1. ESP32 GPIO operates at 3.3 V and is not 5 V tolerant.
2. Do not connect a high-current buzzer directly to a GPIO. Use a suitable transistor or driver if required by its rating.
3. Check buzzer polarity and operating voltage before powering the circuit.
4. Connect each normally-open push button between its assigned GPIO and GND; the firmware enables the internal pull-up.
5. Disconnect power before changing wires.
6. Use a stable USB supply compatible with the ESP32 development board.

**Project hardware:** ESP32 + buzzer + two push buttons.
