// code by Ruturaj 

#include <SoftwareSerial.h>

const String PHONE = "+917741071002";  // Replace xx with actual digits

// --- Pin Configuration ---
#define RX_PIN 2
#define TX_PIN 3
#define PIR_PIN 6
#define BUZZER_PIN 9
#define TRIG_PIN 7
#define ECHO_PIN 8

SoftwareSerial sim800(RX_PIN, TX_PIN);

void setup() {
  pinMode(PIR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  Serial.begin(115200);
  sim800.begin(9600);

  Serial.println("Initializing SIM800L...");
  delay(1000);
  sim800.println("AT");
  delay(1000);
  sim800.println("AT+CMGF=1");  // Set SMS to text mode
  delay(1000);
  Serial.println("Setup complete!");
}

// Function to measure distance
long getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH);
  long distance = duration * 0.034 / 2;  // Convert to cm
  return distance;
}

void loop() {
  int motionDetected = digitalRead(PIR_PIN);

  if (motionDetected == HIGH) {
    Serial.println("Motion detected!");
    long distance = getDistance();
    Serial.print("Object distance: ");
    Serial.print(distance);
    Serial.println(" cm");

    if (distance <= 30) {  // Trigger alert only if object is near
      // --- BUZZER ALERT ---
      digitalWrite(BUZZER_PIN, HIGH);
      Serial.println("Buzzer ON");
      delay(5000);
      digitalWrite(BUZZER_PIN, LOW);
      Serial.println("Buzzer OFF");

      // --- CALL ALERT ---
      Serial.println("Calling...");
      sim800.println("ATD" + PHONE + ";");
      delay(20000);  // Call duration
      sim800.println("ATH");  // Hang up
      Serial.println("Call ended.");

      // --- SMS ALERT ---
      Serial.println("Sending SMS...");
      sim800.println("AT+CMGS=\"" + PHONE + "\"");
      delay(1000);
      sim800.print("⚠️ Motion detected! Object is ");
      sim800.print(distance);
      sim800.println(" cm away from the sensor.");
      delay(500);
      sim800.write(26);  // Ctrl+Z to send SMS
      delay(5000);
      Serial.println("SMS sent!");
    } else {
      Serial.println("Motion detected but object is far, no alert triggered.");
    }

    delay(10000);  // Avoid multiple triggers in a short time
  }
}
