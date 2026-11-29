📊 SYSTEM BLOCK DIAGRAM

Smart Medicine Alarm Using ESP32

1. System Architecture

The ESP32 acts as the central controller of the Smart Medicine Alarm system. It receives time information and user inputs, processes the reminder schedule, and controls the alert and display components.

2. Block Diagram

flowchart TD
    A[Power Supply] --> B[ESP32 Controller]
    C[RTC Module] --> B
    D[Push Buttons] --> B
    B --> E[LCD Display]
    B --> F[Buzzer]
    B --> G[LED Indicator]
    B -.-> H[Wi-Fi / Mobile App]

3. Description of Blocks

Block| Function
Power Supply| Provides power to the system
ESP32| Main processing and control unit
RTC Module| Provides current time
Push Buttons| User input
LCD Display| Displays reminder information
Buzzer| Produces audio alerts
LED| Provides visual alerts
Wi-Fi| Supports optional mobile connectivity

4. System Operation

1. The power supply turns on the system.
2. The RTC provides time information.
3. The ESP32 checks the medicine reminder schedule.
4. The LCD displays relevant information.
5. The buzzer and LED activate at the scheduled reminder time.
6. Push buttons allow user interaction.
7. Wi-Fi can support mobile connectivity when configured.

5. Conclusion

The block diagram represents the main functional units of the ESP32-based Smart Medicine Alarm.

Project: Smart Medicine Alarm
Subject: Makerspace
Controller: ESP32
