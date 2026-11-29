# Working Principle
## Smart Medicine Alarm using ESP32

## 1. Introduction
The Smart Medicine Alarm is designed to provide an alert at a scheduled medicine time. The ESP32 acts as the controller and operates the connected alert devices according to the reminder logic programmed into it.

## 2. System operation

1. **Power on:** The ESP32 receives power from a suitable USB supply and starts the firmware.
2. **Time acquisition:** The firmware reads the current time from the configured source. If an RTC module is used, it must be connected and set correctly. A different time source requires its own setup.
3. **Reminder schedule:** The firmware stores or reads the reminder time(s). The way the user sets these times depends on the implemented interface.
4. **Time comparison:** The ESP32 compares the current time with the configured reminder schedule.
5. **Alert:** When a reminder is due, the ESP32 activates the buzzer and, if fitted, the LED.
6. **Display:** If an LCD is installed and supported by the firmware, it can show the current time or reminder message.
7. **Acknowledgement:** If a push button is installed and programmed, the user can acknowledge or silence the alert.
8. **Repeat / next reminder:** The firmware returns to monitoring the schedule and waits for the next reminder according to its programmed logic.

## 3. Main functional blocks
- ESP32: central control and decision-making.
- Time source: supplies current time (RTC or another configured method).
- Reminder logic: checks whether a scheduled reminder is due.
- Buzzer and LED: provide audio and visual alerts.
- Buttons and LCD: optional user-input and display interfaces.
- Wi-Fi: optional; requires network configuration and additional firmware for remote features.

## 4. Advantages
- Can help users remember scheduled medicine times.
- Provides an audible alert and can provide a visual alert.
- Uses commonly available embedded-system components.
- Can be extended with a display, multiple schedules or network features.

## 5. Limitations
- Reminder accuracy depends on a correctly configured and reliable time source.
- The system cannot confirm that a medicine was actually taken.
- Power failure, incorrect settings or hardware faults may prevent an alert.
- Mobile notifications and Wi-Fi features work only if separately implemented and tested.

## 6. Conclusion
The ESP32 checks a configured medicine schedule and activates the connected alert devices when a reminder is due. The exact behaviour depends on the final hardware and firmware.

**Project:** Smart Medicine Alarm | **Subject:** Makerspace | **Controller:** ESP32 (intended)
