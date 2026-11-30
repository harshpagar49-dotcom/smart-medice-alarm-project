# Working Principle
## Smart Medicine Alarm using ESP32

## 1. Introduction

The Smart Medicine Alarm is an ESP32-based reminder prototype. It checks medicine reminder times configured in the firmware and activates a buzzer when a reminder becomes due. Two push buttons allow the user to snooze or stop the alert.

## 2. Hardware and connections

- ESP32: central controller.
- Active buzzer or suitable driver: GPIO 25.
- Snooze push button: GPIO 18 to GND.
- Stop/acknowledge push button: GPIO 19 to GND.
- Wi-Fi: provides internet connectivity for NTP time synchronization.

The buttons use the ESP32 internal pull-up resistors. A pressed button is read as LOW.

## 3. Step-by-step operation

1. **Power on:** The ESP32 starts and configures the buzzer and button pins.
2. **Wi-Fi connection:** The controller attempts to connect to the configured wireless network. If the connection is unavailable, it retries periodically.
3. **Time synchronization:** When connected, the ESP32 requests current time from NTP servers and applies Indian Standard Time (UTC+5:30).
4. **Schedule checking:** The firmware compares the local hour and minute with entries in the `reminders[]` array.
5. **Alarm activation:** When a reminder time is reached, the buzzer output pulses on and off. Each schedule entry is triggered at most once per calendar day.
6. **Snooze:** Pressing GPIO 18 silences the active buzzer for 10 minutes. At the end of this interval, the reminder becomes active again.
7. **Stop / acknowledge:** Pressing GPIO 19 stops an active alarm. It also cancels a pending snooze.
8. **Next reminder:** The ESP32 continues checking the schedule for the next configured reminder.

## 4. Alarm states

| State | Buzzer | Snooze button | Stop button |
|---|---|---|---|
| Waiting | OFF | No action | No action |
| Alarm active | Pulsing | Starts 10-minute snooze | Stops alarm |
| Snoozed | OFF | No action | Cancels snooze |
| Snooze finished | Pulsing again | Starts another snooze | Stops alarm |

## 5. Advantages

- Provides scheduled audible reminders.
- Snooze and stop controls are simple physical buttons.
- Uses an ESP32 with built-in Wi-Fi.
- Reminder times can be changed in firmware.

## 6. Limitations

- NTP synchronization requires Wi-Fi and internet access after power-up.
- There is no RTC backup, so correct time is not guaranteed after a power failure until NTP synchronizes again.
- A reminder missed while the device is off or without valid time is not replayed.
- Schedules are edited in source code; there is no LCD or on-device setting interface.
- The system cannot confirm whether medicine was actually taken.

## 7. Conclusion

The ESP32 obtains time through NTP, checks the configured daily schedule and activates the buzzer when a reminder is due. The snooze button pauses the alert for ten minutes, while the stop button acknowledges the alarm or cancels a pending snooze.

**Completed practical hardware:** ESP32, buzzer and two push buttons.
