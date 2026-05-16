#include <LiquidCrystal.h>

// Pins: RS(23), E(19), D4(18), D5(5), D6(17), D7(16)
LiquidCrystal lcd(23, 19, 18, 5, 17, 16);

#define MQ7_PIN 34    
#define MQ135_PIN 32  
#define PMS_RX 21     
#define BUZZER_PIN 2

void setup() {
  Serial2.begin(9600, SERIAL_8N1, PMS_RX, 22);
  pinMode(BUZZER_PIN, OUTPUT);
  
  // Startup Test: Buzzer will beep for 500ms to prove it works
  digitalWrite(BUZZER_PIN, HIGH);
  delay(500);
  digitalWrite(BUZZER_PIN, LOW);

  lcd.begin(16, 2);
  lcd.clear();
  lcd.print("VAYUVU READY");
  delay(1500);
}

void loop() {
  // 1. PMS7003 Logic
  int pm25 = 0;
  if (Serial2.available() >= 32) {
    if (Serial2.read() == 0x42 && Serial2.read() == 0x4D) {
      uint8_t buffer[30];
      Serial2.readBytes(buffer, 30);
      pm25 = (buffer[10] << 8) | buffer[11];
    }
  }

  // 2. MQ-7 (CO) Logic - Start mapping at 140
  int coRaw = analogRead(MQ7_PIN); 
  int coPer = map(coRaw, 140, 3000, 0, 100);
  coPer = constrain(coPer, 0, 100);

  // 3. MQ-135 (AQI) Logic
  int aqRaw = analogRead(MQ135_PIN);
  int aqPer = map(aqRaw, 140, 3000, 0, 100);
  aqPer = constrain(aqPer, 0, 100);

  // 4. LCD Display Update
  lcd.setCursor(0, 0);
  lcd.print("PM:"); lcd.print(pm25);
  lcd.print(" CO:"); lcd.print(coPer);
  lcd.print("%   ");

  lcd.setCursor(0, 1);
  lcd.print("AQI:"); lcd.print(aqPer);
  lcd.print("% R:"); lcd.print(coRaw);
  lcd.print("    ");

  // 5. THE SENSITIVE ALARM LOGIC
  // Buzzer ON if PM > 40 OR CO > 5%
  if (pm25 > 40 || coPer > 5) {
    digitalWrite(BUZZER_PIN, HIGH);
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }

  delay(700); // Faster refresh for better buzzer response
}