# Circuit Connections
## Smart Medicine Alarm using ESP32

This connection guide reflects the confirmed practical hardware: ESP32 development board, one buzzer and two push buttons.

## 1. Pin connection table

| Component | ESP32 connection | Firmware configuration |
|---|---|---|
| Buzzer / driver control input | GPIO 25 | OUTPUT |
| Snooze push button | One terminal to GPIO 18; other terminal to GND | INPUT_PULLUP |
| Stop push button | One terminal to GPIO 19; other terminal to GND | INPUT_PULLUP |
| Common ground | ESP32 GND | GND reference |

## 2. Simple wiring diagram

```text
                 ESP32
            +----------------+
            |                |
 GPIO 25 ---+----> BUZZER    |
            |                |
 GPIO 18 ---+----[ BUTTON ]--+---- GND
            |   SNOOZE       |
 GPIO 19 ---+----[ BUTTON ]--+---- GND
            |   STOP         |
 GND -------+----------------+
            +----------------+
```

The buzzer's power and ground wiring depends on its exact voltage and current rating. GPIO 25 should be treated as a control signal, not as a general-purpose power supply for a high-current buzzer.

## 3. Button operation

The firmware configures GPIO 18 and GPIO 19 with `INPUT_PULLUP`. Connect one terminal of each normally-open push button to its GPIO and the other terminal to GND.

- Button released: input reads HIGH.
- Button pressed: input reads LOW.
- GPIO 18: snoozes the active alarm for 10 minutes.
- GPIO 19: stops the active alarm or cancels a pending snooze.

## 4. Buzzer safety

1. Confirm whether the buzzer is active or passive and check its rated voltage/current.
2. The firmware expects an active buzzer or driver input that activates on HIGH.
3. If buzzer current exceeds the safe GPIO output capability, use a suitable transistor/driver stage and compatible power supply.
4. Connect the driver and ESP32 grounds as required by the driver circuit.
5. Do not connect a 5 V signal to an ESP32 GPIO. ESP32 GPIO logic is 3.3 V and is not 5 V tolerant.

## 5. Before powering the circuit

- [ ] Check GPIO 25, GPIO 18 and GPIO 19 against the firmware.
- [ ] Confirm both buttons connect to GND, not to 5 V.
- [ ] Verify buzzer polarity, voltage and current.
- [ ] Inspect for short circuits and loose jumper wires.
- [ ] Disconnect power before changing connections.

**Note:** This is a connection guide based on the firmware pin assignments, not a verified electrical schematic. Confirm the exact buzzer model and driver arrangement before applying power.

**Completed practical hardware:** ESP32 + buzzer + two push buttons.
