🔌 CIRCUIT DIAGRAM

Smart Medicine Alarm Using ESP32

1. Components

- ESP32 Development Board
- Buzzer
- LED
- Push Buttons
- Resistor
- Connecting Wires
- Medicine Box

2. Suggested GPIO Connections

Component| ESP32 Pin
LED| GPIO 2
Push Button 1| GPIO 18
Push Button 2| GPIO 19
Buzzer| GPIO 25

3. Connection Details

LED: Connect the LED through a 220–330 ohm resistor to GPIO 2. Connect its other terminal to GND.

Push Buttons: Connect one terminal of each button to its assigned GPIO pin and the other terminal to GND. Configure the pins using INPUT_PULLUP.

Buzzer: Connect the buzzer using a suitable driver circuit. Check its voltage and current requirements before connecting it.

ESP32: Power the board using a suitable USB power supply.

4. Working

1. ESP32 starts when power is supplied.
2. The programmed reminder system checks the scheduled reminder.
3. The buzzer produces an audio alert.
4. The LED provides a visual alert.
5. Push buttons allow user interaction according to the program.

5. Important Note

These are suggested GPIO connections. Confirm them against the actual hardware and program before wiring.

6. Conclusion

The ESP32 controls the buzzer, LED and push buttons to provide a simple medicine reminder system.

Project: Smart Medicine Alarm
Subject: Makerspace
Controller: ESP32
