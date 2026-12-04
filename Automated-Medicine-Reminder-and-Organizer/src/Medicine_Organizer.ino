#include <Wire.h>
#include <RTClib.h>

RTC_DS3231 rtc;

const int buzzerPin = A0;

struct Compartment {
  int ledPin;
  int reedPin;
  int alarmHour;
  int alarmMinute;
  bool enabled;          
};


Compartment compartments[6] = {
  {13, 7, 13, 21, true},   // Compartment 1
  {12, 6, 13, 22, true},   // Compartment 2
  {11, 5, 13, 23, true},   // Compartment 3
  {10, 4, 13, 24, true},   // Compartment 4    
  {9,  3, 13, 25, true},   // Compartment 5
  {8,  2, 13, 26, true}    // Compartment 6
};

bool reminderActive = false;
bool wrongActive = false;
int activeCompartment = -1;

bool reedState[6]; 

int lastTriggeredHour = -1;
int lastTriggeredMinute = -1;

unsigned long alarmStartTime = 0; 
const unsigned long ALARM_TIMEOUT = 60000;

void setup() {
  Serial.begin(9600);

  for (int i = 0; i < 6; i++) {
    pinMode(compartments[i].ledPin, OUTPUT);
    digitalWrite(compartments[i].ledPin, LOW);

  
    pinMode(compartments[i].reedPin, INPUT_PULLUP); 
    reedState[i] = HIGH; 
  }

  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW);

  // Initialize RTC
  if (!rtc.begin()) {
    Serial.println("RTC NOT FOUND");
    while (1);
  }

  if (rtc.lostPower()) {
    Serial.println("RTC lost power! Resetting time base...");
    // Update this to your current time if the RTC battery dies
    rtc.adjust(DateTime(2026, 5, 25, 20, 13, 0));
  }
}

// =====================================================
// MAIN LOOP
// =====================================================
void loop() {
  DateTime now = rtc.now();

  // Diagnostic Clock Print (Outputs every 2 seconds)
  static unsigned long lastPrintTime = 0;
  if (millis() - lastPrintTime >= 2000) {
    lastPrintTime = millis();
    
    Serial.print("RTC Internal Time: ");
    if(now.hour() < 10) Serial.print('0');
    Serial.print(now.hour());
    Serial.print(":");
    if(now.minute() < 10) Serial.print('0');
    Serial.print(now.minute());
    
    Serial.print(" | Alarm Active: ");
    Serial.print(reminderActive ? "YES" : "NO");
    
    if (reminderActive) {
      Serial.print(" | Target Compartment: ");
      Serial.print(activeCompartment + 1);
    }
    Serial.println();
  }

  // Check Schedule
  if (!reminderActive) {
    // Prevent re-triggering multiple times in the same exact minute
    if (!(now.hour() == lastTriggeredHour && now.minute() == lastTriggeredMinute)) {

      for (int i = 0; i < 6; i++) {
        if (!compartments[i].enabled) continue;

        if (now.hour() == compartments[i].alarmHour &&
            now.minute() == compartments[i].alarmMinute) {

          activateReminder(i);

          lastTriggeredHour = now.hour();
          lastTriggeredMinute = now.minute();
          break;
        }
      }
    }
  }

  // Reed Switch & Timeout Handling
  if (reminderActive) {

    // 60-Second Auto Safety Timeout
    if (millis() - alarmStartTime >= ALARM_TIMEOUT) {
      Serial.println("-> [TIMEOUT] Maximum alarm time reached. Automatically shutting down.");
      stopReminder();
    } 
    else {
      for (int i = 0; i < 6; i++) {
        if (!compartments[i].enabled) continue;

        int currentState = digitalRead(compartments[i].reedPin);

        // Action: Detect Compartment OPEN event
        // If it was HIGH (Closed) and transitions to LOW (Opened)
        if (reedState[i] == HIGH && currentState == LOW) {
          reedState[i] = LOW;

          // Opened the right compartment
          if (i == activeCompartment) {
            Serial.print("SUCCESS: Correct compartment opened: ");
            Serial.println(i + 1);
            stopReminder();
          }
          // Opened the wrong compartment
          else {
            Serial.print("WARNING: Wrong compartment opened: ");
            Serial.println(i + 1);
            wrongActive = true;
          }
        }

        // Reset tracking state when compartment is physically closed again (returns to HIGH)
        if (currentState == HIGH) {
          reedState[i] = HIGH;
        }
      }
    }
  }

  // Buzzer Audio Control
  if (wrongActive && reminderActive) {
    tone(buzzerPin, 2500); // Continuous harsh tone for wrong box
  }
  else {
    noTone(buzzerPin);
  }

  delay(50); // Small delay to stabilize readings and prevent bouncing
}

// =====================================================
// ACTIVATE REMINDER
// =====================================================
void activateReminder(int compartmentIndex) {
  reminderActive = true;
  wrongActive = false;
  activeCompartment = compartmentIndex;
  alarmStartTime = millis(); 

  digitalWrite(compartments[compartmentIndex].ledPin, HIGH); // Turn target LED ON

  Serial.print("\n*** Medicine Reminder: Compartment ");
  Serial.print(compartmentIndex + 1);
  Serial.println(" ***");

  // 2 quick alert notification beeps on startup
  for (int i = 0; i < 2; i++) {
    tone(buzzerPin, 2000);
    delay(200);
    noTone(buzzerPin);
    delay(200);
  }
}

// =====================================================
// STOP REMINDER
// =====================================================
void stopReminder() {
  if (activeCompartment != -1) {
    digitalWrite(compartments[activeCompartment].ledPin, LOW); // Turn target LED OFF
  }

  reminderActive = false;
  wrongActive = false;
  activeCompartment = -1;

  noTone(buzzerPin);
  Serial.println("System cleared and returned to standby.\n");
}
