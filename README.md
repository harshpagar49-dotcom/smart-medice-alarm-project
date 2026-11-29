# 💊 Smart Medicine Alarm
### A Smart Solution for Timely Medicine Reminders

**Makerspace | First-Year Mechanical Engineering | Samjivani University**

The Smart Medicine Alarm is an ESP32-based embedded-systems project intended to remind a user when it is time to take scheduled medicine. This prototype uses internet time (NTP), a buzzer and two push buttons.

## Project objectives
- Provide reminders at scheduled medicine times.
- Use an audible alert.
- Allow the user to snooze or acknowledge an active reminder.
- Explore microcontrollers, Wi-Fi and basic electronic components.

## Prototype hardware
| Component | Connection / purpose |
|---|---|
| ESP32 development board | Main controller |
| Active buzzer (or suitable driver circuit) | GPIO 25 – audible alert |
| Snooze push button | GPIO 18 to GND |
| Stop/acknowledge push button | GPIO 19 to GND |
| Wi-Fi connection | NTP internet time synchronization |

The two buttons use the ESP32 internal pull-up configuration. This prototype does not use an RTC module, LCD or LED.

## Firmware
[**Smart_Medicine_Alarm.ino**](Smart_Medicine_Alarm.ino) – Arduino firmware for ESP32.

The firmware:
1. Connects to Wi-Fi.
2. Synchronizes the clock using NTP and Indian Standard Time (IST, UTC+5:30).
3. Checks three daily reminder times configured in the source code.
4. Activates the buzzer when a reminder is due.
5. Uses GPIO 18 to snooze for 10 minutes and GPIO 19 to acknowledge and stop the active alarm.

### Configure before uploading
- Open `Smart_Medicine_Alarm.ino` in Arduino IDE.
- Replace `YOUR_WIFI_NAME` and `YOUR_WIFI_PASSWORD` with your network credentials **locally**.
- Edit the `reminders[]` array to set your required times (24-hour format).
- Select your ESP32 board and port, then compile and upload.

**Security:** Never commit your real Wi-Fi password to a public GitHub repository. Keep the placeholder values in the public source file.

## How it works
1. The ESP32 starts and attempts to connect to Wi-Fi.
2. It obtains the current time from an NTP server.
3. The controller compares the current time with the configured daily schedule.
4. At a scheduled time, the buzzer sounds.
5. The snooze button delays the active alarm for ten minutes; the stop button acknowledges and silences it.

## Documentation
| File | Description |
|---|---|
| [COMPONENTS.md](COMPONENTS.md) | Hardware components and software requirements |
| [WORKING.md](WORKING.md) | System working principle |
| [BLOCK_DIAGRAM.md](BLOCK_DIAGRAM.md) | System architecture and block diagram |
| [CIRCUIT_DIAGRAM.md](CIRCUIT_DIAGRAM.md) | Suggested connections and wiring precautions |
| [TESTING.md](TESTING.md) | Test cases and result recording |

## Project report
[Smart Medicine Alarm – Project Report (PDF)](Smart_Medicine_Alarm_Project_Report_Harsh_Shanul_Pagar.pdf)

## Limitations and safety
- Correct clock time requires Wi-Fi and successful NTP synchronization after startup.
- If the device is offline at a scheduled reminder time, this version does not replay that missed reminder.
- Reminder times are configured in the source code; there is no display or on-device time-setting interface.
- The buzzer code assumes an active buzzer or compatible driver controlled by a HIGH signal. Check the buzzer's voltage and current ratings. Use a transistor driver if required; do not overload an ESP32 GPIO.
- This is a reminder aid only. It does not identify, dispense or verify medicine doses. Users must independently confirm their medicines and follow professional medical instructions.

## Future scope
- RTC backup for operation without Wi-Fi.
- LCD or other display.
- Multiple configurable schedules and missed-reminder logging.
- Mobile notifications and remote monitoring.

*Developed as a college Makerspace project.*
