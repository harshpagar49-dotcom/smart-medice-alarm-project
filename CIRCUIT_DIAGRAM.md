# Circuit Connections
## Smart Medicine Alarm using ESP32

> **Important:** The pin assignments below are suggestions for a prototype, not a verified record of your actual wiring. Check the exact ESP32 board, modules and firmware before making connections.

## 1. Suggested GPIO assignments

| Component | Suggested ESP32 connection | Notes |
|---|---|---|
| LED | GPIO 2 through a 220–330 Ω series resistor | LED other terminal to GND; check board's onboard LED circuit |
| Push button 1 | GPIO 18 | Other button terminal to GND; configure as INPUT_PULLUP |
| Push button 2 | GPIO 19 | Other button terminal to GND; configure as INPUT_PULLUP |
| Buzzer control | GPIO 25 | Use a transistor/driver if required by buzzer current or voltage |
| RTC module | Select pins according to its interface | I2C modules commonly use SDA/SCL; confirm board pinout and module |
| I2C LCD | Same I2C bus if compatible | Confirm address, voltage and wiring; do not assume it is fitted |

## 2. Connection guidance

### LED
Connect the LED in series with a suitable current-limiting resistor between the GPIO output and GND (or use the opposite polarity arrangement supported by the circuit). Observe LED polarity.

### Push buttons
Connect one terminal of each button to its assigned GPIO and the other terminal to GND. Configure the input using the internal pull-up (INPUT_PULLUP) in firmware. With this arrangement, a pressed button normally reads LOW.

### Buzzer
Check whether the buzzer is active or passive and note its rated voltage/current. A GPIO pin should provide only a control signal. Use a suitable transistor or driver circuit and a separate compatible supply when the buzzer's requirements exceed safe GPIO limits. Connect grounds appropriately.

### RTC / LCD
Identify the exact module and interface before wiring. For I2C modules, confirm SDA/SCL pins for your ESP32 board and check that module pull-ups do not expose ESP32 pins to 5 V.

### Power
Use a stable USB supply suitable for the development board. Do not apply 5 V directly to ESP32 GPIO pins; ESP32 GPIO logic is 3.3 V and is not 5 V tolerant.

## 3. Pre-power checklist
- [ ] Confirm every component's operating voltage and current.
- [ ] Check polarity of LED, buzzer and power connections.
- [ ] Verify GPIO assignments against the firmware.
- [ ] Check for short circuits and loose jumper wires.
- [ ] Disconnect power before changing wiring.

## 4. Important note
This document describes a suggested prototype arrangement. Update the table and add a verified circuit schematic or photograph after checking the real hardware.

**Project:** Smart Medicine Alarm | **Controller:** ESP32
