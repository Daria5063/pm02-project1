#include <NewPing.h>
#include <LedControl.h>


NewPing sonar[3] = {
  NewPing(2, 3, 30),
  NewPing(4, 5, 30),
  NewPing(6, 7, 30)
};


LedControl lc = LedControl(11, 13, 10, 1);


const int BUZZER_PIN = 8;
const int VIBRO_PIN  = 9;


const int THRESHOLD   = 15;
const int DEBOUNCE_MS = 200;
const int VIBRO_TIME  = 80;
const int BUZZ_TIME   = 40;


unsigned long lastHit[3] = {0, 0, 0};


void setup() {
  Serial.begin(9600);
  lc.shutdown(0, false);
  lc.setIntensity(0, 8);
  lc.clearDisplay(0);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(VIBRO_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(VIBRO_PIN, LOW);
}


void loop() {
  for (int i = 0; i < 3; i++) {
    int dist = sonar[i].ping_cm();
    if (dist > 0 && dist < THRESHOLD && millis() - lastHit[i] > DEBOUNCE_MS) {
      lastHit[i] = millis();


      lc.setDigit(0, 0, i + 1, false);


      digitalWrite(VIBRO_PIN, HIGH);
      digitalWrite(BUZZER_PIN, HIGH);
      delay(VIBRO_TIME);
      digitalWrite(VIBRO_PIN, LOW);
      digitalWrite(BUZZER_PIN, LOW);


      Serial.print("HIT,");
      Serial.print(i + 1);
      Serial.print(",");
      Serial.println(dist);
    }
  }
  delay(10);
}
