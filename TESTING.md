# Testing and Results
## Smart Medicine Alarm using ESP32

## 1. Testing objective

The assembled Smart Medicine Alarm prototype was tested to verify its basic power-up, time synchronization, reminder, buzzer and push-button functions.

**Hardware tested:** ESP32 + buzzer + two push buttons  
**Time source:** NTP over Wi-Fi  
**Reminder controls:** Snooze (GPIO 18) and Stop/Acknowledge (GPIO 19)

## 2. Practical test results

The project owner has confirmed that the practical tests below were completed successfully.

| No. | Test | Test purpose | Result |
|---:|---|---|---|
| 1 | Power-on | Verify that the ESP32 starts correctly | **PASS** |
| 2 | Wi-Fi / NTP time | Verify network connection and time synchronization | **PASS** |
| 3 | Reminder schedule | Verify that the configured reminder time is used | **PASS** |
| 4 | Reminder trigger | Verify that the alarm activates at the scheduled time | **PASS** |
| 5 | Buzzer | Verify audible alert during a reminder | **PASS** |
| 6 | Snooze button | Verify that the active alarm can be snoozed | **PASS** |
| 7 | Stop button | Verify that the active alarm can be stopped/acknowledged | **PASS** |
| 8 | LED indicator | Not included in this prototype | **N.A.** |
| 9 | LCD display | Not included in this prototype | **N.A.** |
| 10 | External RTC module | Not included; time is obtained through NTP | **N.A.** |
| 11 | Mobile application / notifications | Not included in this prototype | **N.A.** |

## 3. Overall observation

The practical testing confirmed that the ESP32-based prototype powered on and performed its intended reminder functions. The buzzer provided the audible alert, while the two push buttons allowed the user to snooze and stop/acknowledge the alarm.

The results above are based on the project owner's confirmation of successful practical testing. No unmeasured values, exact test durations or instrument readings are claimed.

## 4. Limitations observed / applicable to this design

- Correct time after startup depends on successful Wi-Fi and NTP synchronization.
- There is no external RTC backup.
- A reminder missed while the device is powered off or has no valid time is not replayed.
- Reminder times are configured in the firmware.
- The prototype provides reminders only; it does not verify whether medicine has been taken.

## 5. Conclusion

The practical tests were completed successfully for the confirmed hardware configuration: ESP32, buzzer and two push buttons. The system performed its intended functions of scheduled audible reminders, snoozing and stopping/acknowledging an alarm. Optional components and features that are not part of this build are marked as not applicable.

**Project:** Smart Medicine Alarm  
**Subject:** Makerspace  
**Controller:** ESP32  
**Hardware:** ESP32 + buzzer + two push buttons
