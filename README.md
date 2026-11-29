# 💊 Smart Medicine Alarm
### A Smart Solution for Timely Medicine Reminders

**Makerspace | First-Year Mechanical Engineering | Samjivani University**

The Smart Medicine Alarm is an embedded-systems project intended to remind a user when it is time to take scheduled medicine. The proposed system uses an ESP32 controller and audio/visual alerts. The exact functions depend on the hardware assembled and the firmware uploaded to the prototype.

## Project objectives
- Provide reminders at scheduled medicine times.
- Use an audible alert and, where fitted, a visual indicator.
- Make the reminder process simple to understand and operate.
- Explore the use of microcontrollers and basic electronic components in a practical application.

## How it works
1. The ESP32 starts when power is supplied.
2. The system obtains the time from its configured time source (for example, an RTC module).
3. The controller checks the configured reminder schedule.
4. At a scheduled time, it activates the buzzer and/or LED.
5. The user acknowledges the alert if an acknowledgement button has been implemented in the hardware and code.

## Hardware and software
The intended platform is an **ESP32 development board**. Other components may include a buzzer, LED with resistor, push buttons, RTC module, LCD, jumper wires and a suitable power supply. See [COMPONENTS.md](COMPONENTS.md) and [CIRCUIT_DIAGRAM.md](CIRCUIT_DIAGRAM.md).

Software environment: Arduino IDE and the ESP32 board support package (if using the Arduino framework).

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

## Project details
- **Project:** Smart Medicine Alarm
- **Subject:** Makerspace
- **Controller platform:** ESP32 (intended)
- **Project type:** Hardware / Embedded Systems

## Future scope
- Multiple medicine schedules.
- LCD or other display for reminder details.
- Mobile notifications or remote monitoring.
- Missed-reminder logging.
- Battery backup and low-battery indication.

These are possible extensions, not claims that they are currently implemented.

## Safety and limitations
This project is a reminder aid only. It does not identify medicines, dispense doses, or provide medical advice. Users should follow the instructions of their healthcare professional and verify each dose independently. Do not connect components until their voltage/current requirements and the actual board pinout have been checked.

---

*Developed as a college Makerspace project.*
