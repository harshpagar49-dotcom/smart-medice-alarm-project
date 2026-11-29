# System Block Diagram
## Smart Medicine Alarm using ESP32

## 1. System architecture
The ESP32 is the central controller. It receives time information and (if provided) user inputs, checks the reminder schedule, and controls the alert outputs.

## 2. Block diagram

```mermaid
flowchart TD
    P[Power Supply] --> MCU[ESP32 Controller]
    RTC[RTC / Configured Time Source] --> MCU
    BTN[Push Buttons - optional] --> MCU
    MCU --> BUZ[Buzzer]
    MCU --> LED[LED Indicator - optional]
    MCU --> LCD[LCD Display - optional]
    MCU -. Optional network feature .-> WIFI[Wi-Fi / Mobile Service]
```

## 3. Block descriptions

| Block | Function |
|---|---|
| Power supply | Provides suitable power to the ESP32 and compatible modules |
| ESP32 | Processes the schedule and controls the connected components |
| RTC / time source | Provides the current time when configured |
| Push buttons | Optional user inputs, such as acknowledgement |
| Buzzer | Produces an audible reminder |
| LED | Optional visual alert |
| LCD | Optional display for time or reminder text |
| Wi-Fi | Optional connectivity; requires additional firmware and setup |

## 4. Sequence of operation
1. Power is supplied and the ESP32 starts.
2. The controller reads the configured time source.
3. The ESP32 checks the reminder schedule.
4. When a reminder is due, the alert output(s) are activated.
5. The user may acknowledge the alert if the button feature is implemented.
6. The system continues monitoring for the next scheduled reminder.

**Note:** Optional blocks should be removed from the final diagram if those components or features are not present in the actual prototype.
