# 💊 Smart Medicine Alarm
### An ESP32-Based Medicine Reminder Prototype

**Makerspace | Samjivani University**

The Smart Medicine Alarm is an embedded-systems prototype that gives an audible reminder at configured medicine times. The completed practical hardware consists of an ESP32 development board, one buzzer and two push buttons.

## 1. Hardware used

| Component | ESP32 connection | Function |
|---|---|---|
| ESP32 development board | Main controller | Runs reminder logic |
| Active buzzer or compatible driver | GPIO 25 | Audible reminder |
| Snooze push button | GPIO 18 to GND | Pauses an active alarm for 10 minutes |
| Stop/acknowledge push button | GPIO 19 to GND | Stops an active alarm or cancels a pending snooze |
| Wi-Fi network | Built-in ESP32 Wi-Fi | Provides internet time through NTP |

Both buttons use `INPUT_PULLUP`; a pressed button reads LOW. This build does not include an LCD, LED or external RTC module.

## 2. Firmware

Open [Smart_Medicine_Alarm.ino](Smart_Medicine_Alarm.ino) in Arduino IDE with ESP32 board support installed.

### Configure before uploading
1. Replace `YOUR_WIFI_NAME` and `YOUR_WIFI_PASSWORD` with your Wi-Fi credentials on your local copy.
2. Edit the `reminders[]` array to set the required times in 24-hour format.
3. Select the correct ESP32 board and port.
4. Compile and upload the sketch.
5. Open Serial Monitor at **115200 baud** to view connection, time and reminder messages.

**Security:** Never commit real Wi-Fi credentials to this public repository. Keep the placeholders in the GitHub copy.

## 3. Reminder behaviour

- The ESP32 connects to Wi-Fi and requests time from NTP servers.
- The clock uses Indian Standard Time (IST, UTC+5:30).
- Three example reminders are configured in the source: 08:00, 13:00 and 20:00.
- At a scheduled time, the buzzer pulses on and off.
- Press GPIO 18 to silence the alarm for 10 minutes.
- Press GPIO 19 to stop the active alarm or cancel a pending snooze.
- Each configured reminder triggers at most once per calendar day.

## 4. Documentation

- [COMPONENTS.md](COMPONENTS.md) – hardware and software requirements
- [WORKING.md](WORKING.md) – working principle and alarm states
- [BLOCK_DIAGRAM.md](BLOCK_DIAGRAM.md) – system architecture
- [CIRCUIT_DIAGRAM.md](CIRCUIT_DIAGRAM.md) – wiring and precautions
- [TESTING.md](TESTING.md) – practical test cases and results

## 5. Practical testing

The project owner has confirmed successful practical testing of power-on, Wi-Fi/NTP time synchronization, reminder activation, buzzer operation, snooze and stop controls. See [TESTING.md](TESTING.md) for the recorded results.

## 6. Limitations and safety

- Correct time after startup depends on successful Wi-Fi and NTP synchronization. There is no RTC backup.
- A reminder missed while the device is off or has no valid time is not replayed later.
- Reminder times are edited in firmware; there is no screen or on-device schedule editor.
- The firmware expects an active buzzer or a driver module that activates on a HIGH signal. A passive buzzer may require tone/PWM firmware.
- Check the buzzer's rated voltage and current. Use a suitable driver if required; do not overload an ESP32 GPIO.
- ESP32 GPIO uses 3.3 V logic and is not 5 V tolerant.
- This is a reminder aid. It does not identify, dispense or verify doses. Follow medicine instructions from a qualified healthcare professional.

## Project report

[Smart Medicine Alarm – Project Report (PDF)](Smart_Medicine_Alarm_Project_Report_Harsh_Shanul_Pagar.pdf)

**Project hardware:** ESP32 + buzzer + two push buttons.
