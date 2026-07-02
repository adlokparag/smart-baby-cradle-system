#define BLYNK_TEMPLATE_ID "TMPL3q6QHXxTI"
#define BLYNK_TEMPLATE_NAME "tanishq vyas"
#define BLYNK_AUTH_TOKEN "3oKhFfUnUijGJLWDATSasDbv0ZQho0e4"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <Servo.h>

// WiFi
char ssid[] = "Ram";
char pass[] = "31415926";

// Pins
#define SOUND_SENSOR_PIN A0
#define SERVO_PIN 2   // D4

Servo myServo;

// Logic
bool swinging = false;
unsigned long swingStartTime = 0;
unsigned long lastTriggerTime = 0;

void setup() {
  Serial.begin(115200);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  myServo.attach(SERVO_PIN);
  myServo.write(90);

  Serial.println("System Ready");
}

void loop() {
  Blynk.run();

  int soundValue = analogRead(SOUND_SENSOR_PIN);

  Serial.print("Sound: ");
  Serial.println(soundValue);

if (soundValue > 60 && !swinging && (millis() - lastTriggerTime > 5000)) {
  Serial.println("Cry detected!");

  // 🔔 Send Notification
  Blynk.logEvent("baby_cry", "👶 Baby is crying!");
  Serial.println("📩 Notification sent on Blynk");

  swinging = true;
  swingStartTime = millis();
  lastTriggerTime = millis();
}

  // Swing for 20 sec
  if (swinging) {
    if (millis() - swingStartTime < 20000) {
      myServo.write(0);
      delay(400);
      myServo.write(180);
      delay(400);
    } else {
      swinging = false;
      myServo.write(90);
      Serial.println("Stopped");
    }
  }

  delay(100);
}