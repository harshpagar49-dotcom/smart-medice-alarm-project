# System Block Diagram
## Smart Medicine Alarm using ESP32

## 1. System architecture

The ESP32 is the central controller. It receives current time from an NTP server through Wi-Fi, reads the two push buttons and controls the buzzer.

## 2. Block diagram

```mermaid
flowchart TD
    P[USB Power Supply] --> MCU[ESP32 Controller]
    WIFI[Wi-Fi Network] <--> MCU
    NTP[NTP Time Server] --> WIFI
    BTN1[Snooze Button - GPIO 18] --> MCU
    BTN2[Stop Button - GPIO 19] --> MCU
    MCU --> BUZ[Buzzer / Driver - GPIO 25]
```

## 3. Block descriptions

| Block | Function |
|---|---|
| USB power supply | Supplies power to the ESP32 development board |
| ESP32 | Runs schedule, button and buzzer-control logic |
| Wi-Fi network | Provides network connectivity for time synchronization |
| NTP server | Supplies network time |
| Snooze button | Requests a 10-minute pause of the active alarm |
| Stop button | Acknowledges the active alarm or cancels a pending snooze |
| Buzzer / driver | Produces the audible reminder |

## 4. Sequence of operation

1. Power is supplied to the ESP32.
2. The ESP32 connects to Wi-Fi and requests NTP time.
3. The controller checks the configured reminder schedule.
4. When a reminder is due, the buzzer is activated.
5. The user presses Snooze to pause for ten minutes or Stop to acknowledge the reminder.
6. The ESP32 continues monitoring for the next scheduled reminder.

**Hardware scope:** ESP32 + buzzer + two push buttons. No RTC, LCD or LED is included in this prototype.
