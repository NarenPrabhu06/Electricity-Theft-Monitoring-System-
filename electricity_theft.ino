#include <LiquidCrystal.h>

LiquidCrystal lcd(12,11,5,4,3,2);

int sensorPin = A0;
int relayPin = 8;

float voltage;
float current;

void setup()
{
  Serial.begin(9600);
  lcd.begin(16,2);

  pinMode(relayPin, OUTPUT);
  digitalWrite(relayPin, HIGH);   // Bulb ON initially
}

void loop()
{
  int sensorValue = analogRead(sensorPin);

  voltage = sensorValue * (5.0 / 1023.0);
  current = (voltage - 2.5) / 0.185;

  if(current < 0)
    current = -current;

  lcd.clear();

  lcd.setCursor(0,0);
  lcd.print("Current:");
  lcd.print(current);

  if(current > 2.0)   // theft condition
  {
    lcd.setCursor(0,1);
    lcd.print("THEFT DETECTED");

    digitalWrite(relayPin, LOW);   // 🔴 Relay OFF → Bulb OFF

    Serial.print(current);
    Serial.println(",THEFT");
  }
  else
  {
    lcd.setCursor(0,1);
    lcd.print("NORMAL");

    digitalWrite(relayPin, HIGH);  // 🟢 Relay ON → Bulb ON

    Serial.print(current);
    Serial.println(",NORMAL");
  }

  delay(2000);
}
