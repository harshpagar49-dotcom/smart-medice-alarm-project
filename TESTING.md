# Testing and Results
## Smart Medicine Alarm using ESP32

## 1. Testing objective
Testing is intended to check that the assembled prototype, its connections and its firmware behave as expected. Record results only after carrying out each test on the actual hardware.

## 2. Test cases

| No. | Test | Procedure | Expected result | Actual result |
|---:|---|---|---|---|
| 1 | Power-on | Connect the approved power supply | ESP32 starts without overheating or unexpected resets | To be recorded |
| 2 | Time source | Check the configured time source (RTC, if fitted) | Displayed/read time is correct | To be recorded |
| 3 | Reminder schedule | Configure a test reminder time | Firmware stores or uses the intended time | To be recorded |
| 4 | Reminder trigger | Set a test reminder shortly ahead and wait | Alert activates at the configured time | To be recorded |
| 5 | Buzzer | Trigger the reminder | Buzzer sounds as intended | To be recorded |
| 6 | LED | Trigger the reminder | LED illuminates, if fitted | To be recorded |
| 7 | Button | Press the acknowledgement button during an alert | Firmware responds as programmed, if fitted | To be recorded |
| 8 | LCD | Check the display, if fitted | Correct time/message is shown | To be recorded |
| 9 | Wi-Fi / app | Test only if this feature has been implemented | Connection or message works as designed | To be recorded / N.A. |

## 3. Results recording
Replace **To be recorded** with the observed result (for example, Pass, Fail or a short observation) after performing each test. Mark optional features as **N.A.** if they are not part of the prototype. If a test fails, note the cause and corrective action.

| Test date | Hardware / firmware version | Tested by | Overall observations |
|---|---|---|---|
| To be filled | To be filled | To be filled | To be filled |

## 4. Troubleshooting checklist
- Check USB supply, cable and board power indicator if the ESP32 does not start.
- Recheck GPIO assignments and GND connections if an output does not respond.
- Verify the time source and reminder settings if the alert triggers at the wrong time.
- Check buzzer polarity, driver circuit and rated supply if there is no sound.
- Check button wiring and INPUT_PULLUP logic if acknowledgement does not work.

## 5. Conclusion
Complete this section after testing. State which functions passed, which failed, and any limitations observed. Do not report unperformed tests as successful.

**Project:** Smart Medicine Alarm | **Subject:** Makerspace | **Controller:** ESP32
