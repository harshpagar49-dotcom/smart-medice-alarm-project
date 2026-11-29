#include <WiFi.h>
#include <time.h>

// Enter your Wi-Fi details here.
// Do not upload real passwords to a public GitHub repository.
const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// ESP32 connections
const int BUZZER_PIN = 25;
const int SNOOZE_BUTTON_PIN = 18;
const int STOP_BUTTON_PIN = 19;

// Reminder times use 24-hour format: {hour, minute}
struct Reminder {
  int hour;
  int minute;
};

Reminder reminders[] = {
  {8, 0},   // 08:00 AM
  {13, 0},  // 01:00 PM
  {20, 0}   // 08:00 PM
};

const int REMINDER_COUNT = sizeof(reminders) / sizeof(reminders[0]);

// India Standard Time (UTC+5:30)
const char* NTP_SERVER = "pool.ntp.org";
const char* TIME_ZONE = "IST-5:30";

const unsigned long SNOOZE_SECONDS = 10UL * 60UL;
const unsigned long DEBOUNCE_MS = 35;

bool alarmActive = false;
bool snoozePending = false;
bool timeConfigured = false;
time_t snoozeUntil = 0;

int lastTriggeredDate[REMINDER_COUNT];

struct Button {
  int pin;
  bool stableState;
  bool lastReading;
  unsigned long changedAt;
};

Button snoozeButton = {SNOOZE_BUTTON_PIN, HIGH, HIGH, 0};
Button stopButton = {STOP_BUTTON_PIN, HIGH, HIGH, 0};

bool buttonPressed(Button &button) {
  bool reading = digitalRead(button.pin);

  if (reading != button.lastReading) {
    button.lastReading = reading;
    button.changedAt = millis();
  }

  if (millis() - button.changedAt >= DEBOUNCE_MS) {
    if (reading != button.stableState) {
      button.stableState = reading;

      // INPUT_PULLUP: a pressed button reads LOW.
      if (button.stableState == LOW) {
        return true;
      }
    }
  }

  return false;
}

void configureInternetTime() {
  configTzTime(TIME_ZONE, NTP_SERVER);
  timeConfigured = true;
  Serial.println("NTP time synchronization requested.");
}

void setup() {
  Serial.begin(115200);

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  pinMode(SNOOZE_BUTTON_PIN, INPUT_PULLUP);
  pinMode(STOP_BUTTON_PIN, INPUT_PULLUP);

  for (int i = 0; i < REMINDER_COUNT; i++) {
    lastTriggeredDate[i] = -1;
  }

  Serial.println();
  Serial.println("SMART MEDICINE ALARM");
  Serial.println("--------------------");

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("Connecting to Wi-Fi...");
  unsigned long startTime = millis();

  while (WiFi.status() != WL_CONNECTED &&
         millis() - startTime < 20000) {
    delay(500);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWi-Fi connected.");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
    configureInternetTime();
  } else {
    Serial.println("\nWi-Fi not connected yet. Retrying in background.");
  }
}

void loop() {
  static unsigned long lastWiFiAttempt = 0;
  static unsigned long lastTimePrint = 0;

  // Reconnect and configure NTP if Wi-Fi becomes available later.
  if (WiFi.status() != WL_CONNECTED) {
    timeConfigured = false;

    if (millis() - lastWiFiAttempt >= 10000) {
      lastWiFiAttempt = millis();
      WiFi.reconnect();
    }
  } else if (!timeConfigured) {
    Serial.println("Wi-Fi connected.");
    configureInternetTime();
  }

  // Snooze: silence the current alarm for ten minutes.
  if (buttonPressed(snoozeButton) && alarmActive) {
    snoozeUntil = time(nullptr) + SNOOZE_SECONDS;
    snoozePending = true;
    alarmActive = false;
    Serial.println("Alarm snoozed for 10 minutes.");
  }

  // Stop: acknowledge and silence the current alarm.
  if (buttonPressed(stopButton) && alarmActive) {
    alarmActive = false;
    snoozePending = false;
    snoozeUntil = 0;
    Serial.println("Alarm acknowledged and stopped.");
  }

  time_t now = time(nullptr);

  // Do not run scheduled reminders until valid internet time is available.
  if (now < 1700000000) {
    digitalWrite(BUZZER_PIN, LOW);
    delay(10);
    return;
  }

  struct tm currentTime;
  localtime_r(&now, &currentTime);

  int today = (currentTime.tm_year + 1900) * 10000 +
              (currentTime.tm_mon + 1) * 100 +
              currentTime.tm_mday;

  // Check the daily reminder schedule.
  if (!alarmActive && !snoozePending) {
    for (int i = 0; i < REMINDER_COUNT; i++) {
      if (currentTime.tm_hour == reminders[i].hour &&
          currentTime.tm_min == reminders[i].minute &&
          lastTriggeredDate[i] != today) {
        alarmActive = true;
        lastTriggeredDate[i] = today;
        Serial.printf("Medicine reminder %d is due.\n", i + 1);
        break;
      }
    }
  }

  // Reactivate the alarm when the snooze period ends.
  if (!alarmActive && snoozePending && now >= snoozeUntil) {
    alarmActive = true;
    snoozePending = false;
    Serial.println("Snooze finished. Reminder is active again.");
  }

  // Repeating audible alert. This assumes an active buzzer/driver
  // that is activated by a HIGH control signal.
  if (alarmActive) {
    bool buzzerOn = ((millis() / 500) % 2 == 0);
    digitalWrite(BUZZER_PIN, buzzerOn ? HIGH : LOW);
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }

  if (millis() - lastTimePrint >= 5000) {
    lastTimePrint = millis();
    Serial.printf("IST time: %02d:%02d:%02d\n",
                  currentTime.tm_hour,
                  currentTime.tm_min,
                  currentTime.tm_sec);
  }

  delay(10);
}
