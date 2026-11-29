#include <WiFi.h>
#include <time.h>

// Enter credentials locally before uploading.
// Keep real credentials out of this public repository.
const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// Hardware used in this prototype
const int BUZZER_PIN = 25;          // Active buzzer / suitable driver input
const int SNOOZE_BUTTON_PIN = 18;   // Button between GPIO 18 and GND
const int STOP_BUTTON_PIN = 19;    // Button between GPIO 19 and GND

// Daily reminder times in 24-hour format.
struct Reminder {
  int hour;
  int minute;
};

Reminder reminders[] = {
  {8, 0},   // 08:00
  {13, 0},  // 13:00
  {20, 0}   // 20:00
};
const int REMINDER_COUNT = sizeof(reminders) / sizeof(reminders[0]);

// India Standard Time (UTC+5:30; POSIX TZ sign is reversed).
const char* NTP_SERVER_1 = "pool.ntp.org";
const char* NTP_SERVER_2 = "time.google.com";
const char* TIME_ZONE = "IST-5:30";

const unsigned long SNOOZE_SECONDS = 10UL * 60UL;
const unsigned long BUTTON_DEBOUNCE_MS = 35;
const unsigned long WIFI_RETRY_MS = 10000;
const unsigned long NTP_RETRY_MS = 30000;

bool alarmActive = false;
bool snoozePending = false;
bool ntpConfigured = false;
time_t snoozeUntil = 0;
unsigned long lastWiFiAttempt = 0;
unsigned long lastNtpAttempt = 0;
unsigned long lastTimePrint = 0;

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
  const bool reading = digitalRead(button.pin);

  if (reading != button.lastReading) {
    button.lastReading = reading;
    button.changedAt = millis();
  }

  if (millis() - button.changedAt >= BUTTON_DEBOUNCE_MS &&
      reading != button.stableState) {
    button.stableState = reading;

    // INPUT_PULLUP means a pressed button reads LOW.
    return button.stableState == LOW;
  }

  return false;
}

void startTimeSync() {
  configTzTime(TIME_ZONE, NTP_SERVER_1, NTP_SERVER_2);
  ntpConfigured = true;
  lastNtpAttempt = millis();
  Serial.println("NTP synchronization requested.");
}

bool getValidLocalTime(struct tm &timeInfo) {
  return getLocalTime(&timeInfo, 20);
}

int dateKey(const struct tm &timeInfo) {
  return (timeInfo.tm_year + 1900) * 10000 +
         (timeInfo.tm_mon + 1) * 100 +
         timeInfo.tm_mday;
}

void startAlarm(int reminderNumber) {
  alarmActive = true;
  snoozePending = false;
  snoozeUntil = 0;
  Serial.printf("Medicine reminder %d is due.\n", reminderNumber);
}

void stopAlarm() {
  const bool wasActive = alarmActive;
  const bool wasSnoozed = snoozePending;

  alarmActive = false;
  snoozePending = false;
  snoozeUntil = 0;
  digitalWrite(BUZZER_PIN, LOW);

  if (wasActive || wasSnoozed) {
    Serial.println("Reminder acknowledged/stopped.");
  }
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
  Serial.println("Hardware: ESP32 + buzzer + snooze button + stop button");

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  lastWiFiAttempt = millis();

  Serial.print("Connecting to Wi-Fi");
  const unsigned long connectStarted = millis();
  while (WiFi.status() != WL_CONNECTED &&
         millis() - connectStarted < 15000) {
    delay(300);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWi-Fi connected.");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
    startTimeSync();
  } else {
    Serial.println("\nWi-Fi not connected. Reconnection will be attempted.");
  }
}

void loop() {
  // Maintain Wi-Fi connectivity without blocking reminder/button handling.
  if (WiFi.status() != WL_CONNECTED) {
    ntpConfigured = false;
    if (millis() - lastWiFiAttempt >= WIFI_RETRY_MS) {
      lastWiFiAttempt = millis();
      Serial.println("Retrying Wi-Fi connection...");
      WiFi.reconnect();
    }
  } else if (!ntpConfigured) {
    Serial.println("Wi-Fi connected.");
    startTimeSync();
  }

  struct tm currentTime;
  const bool timeValid = getValidLocalTime(currentTime);

  // Retry NTP setup if Wi-Fi is connected but the clock is still invalid.
  if (WiFi.status() == WL_CONNECTED && !timeValid && ntpConfigured &&
      millis() - lastNtpAttempt >= NTP_RETRY_MS) {
    Serial.println("Time is not synchronized yet; retrying NTP setup.");
    startTimeSync();
  }

  // Stop button also cancels a pending snooze.
  if (buttonPressed(stopButton)) {
    stopAlarm();
  }

  // Snooze only applies while the buzzer alarm is active.
  if (buttonPressed(snoozeButton) && alarmActive && timeValid) {
    snoozeUntil = time(nullptr) + SNOOZE_SECONDS;
    snoozePending = true;
    alarmActive = false;
    digitalWrite(BUZZER_PIN, LOW);
    Serial.println("Alarm snoozed for 10 minutes.");
  }

  if (!timeValid) {
    digitalWrite(BUZZER_PIN, LOW);
    delay(10);
    return;
  }

  const time_t now = time(nullptr);
  const int today = dateKey(currentTime);

  // Trigger each configured reminder at most once per calendar day.
  if (!alarmActive && !snoozePending) {
    for (int i = 0; i < REMINDER_COUNT; i++) {
      if (currentTime.tm_hour == reminders[i].hour &&
          currentTime.tm_min == reminders[i].minute &&
          lastTriggeredDate[i] != today) {
        lastTriggeredDate[i] = today;
        startAlarm(i + 1);
        break;
      }
    }
  }

  // Resume the same reminder after the 10-minute snooze interval.
  if (!alarmActive && snoozePending && now >= snoozeUntil) {
    alarmActive = true;
    snoozePending = false;
    snoozeUntil = 0;
    Serial.println("Snooze finished. Reminder is active again.");
  }

  // This output pattern is intended for an active buzzer or a driver
  // module that turns on when its control input is HIGH.
  if (alarmActive) {
    const bool buzzerOn = ((millis() / 500) % 2 == 0);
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
