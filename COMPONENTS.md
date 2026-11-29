# Hardware Components
## Smart Medicine Alarm using ESP32

This document lists the components intended for the project. Confirm the final list against the parts actually used in your prototype. Items marked **optional** are only needed if that feature is included.

## 1. Main controller

| Component | Purpose | Status |
|---|---|---|
| ESP32 development board | Reads inputs, checks reminder logic and controls outputs | Main controller |

## 2. Electronic components

| Component | Purpose | Status / notes |
|---|---|---|
| Active or passive buzzer | Audible reminder | Required for sound alert |
| LED | Visual reminder indicator | Optional; use a current-limiting resistor |
| 220–330 Ω resistor | Limits LED current | Use with a standard indicator LED; verify circuit |
| Push buttons | User input, such as alarm acknowledgement | Optional; depends on firmware |
| RTC module (for example, DS3231) | Keeps time when configured with the controller | Optional; confirm exact module |
| LCD (for example, I2C 16×2) | Displays time or reminder text | Optional; confirm interface and voltage |
| Jumper wires / breadboard | Prototype connections | As required |
| USB power supply / cable | Powers the ESP32 prototype | Must meet board requirements |
| Transistor and suitable resistors | Drives a buzzer that exceeds GPIO drive capability | As required by buzzer specifications |

## 3. Software requirements
- Arduino IDE (if using Arduino framework).
- ESP32 board support package.
- Libraries required by the selected RTC or display module, if used.

## 4. Feature-to-component relationship
- **Reminder control:** ESP32 and the configured time source.
- **Audio alert:** buzzer and suitable driver circuit, if required.
- **Visual alert:** LED and series resistor.
- **User acknowledgement:** push button(s) and matching firmware.
- **Display:** LCD and its interface wiring, if fitted.
- **Wi-Fi:** built-in ESP32 capability; network and app features require additional firmware and setup.

## 5. Important checks
1. Identify the exact ESP32 board and component models before wiring.
2. ESP32 GPIO pins use 3.3 V logic and are not 5 V tolerant.
3. Do not power a high-current buzzer directly from a GPIO pin; use a suitable transistor/driver when required.
4. Check the RTC/LCD module supply voltage and logic-level compatibility.
5. The final bill of materials should list only parts actually used in the submitted prototype.

**Project:** Smart Medicine Alarm  
**Subject:** Makerspace  
**Controller platform:** ESP32
