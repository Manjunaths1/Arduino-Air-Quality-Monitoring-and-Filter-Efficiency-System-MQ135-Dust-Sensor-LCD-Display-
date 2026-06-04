#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// MQ135 Sensors
#define MQ_IN   A0
#define MQ_OUT  A1

// Dust Sensors
#define DUST_IN   A2
#define DUST_OUT  A3

// GP2Y LED Pins
#define LED_IN   2
#define LED_OUT  3

// RED ALERT LED
#define ALERT_LED 4

// L298N Motor Driver
#define IN1 8
#define IN2 9
#define IN3 10
#define IN4 11

//--------------------------------------------------
// Function to Read Dust Sensor
//--------------------------------------------------
float readDust(int ledPin, int analogPin) {

  digitalWrite(ledPin, LOW);
  delayMicroseconds(280);

  int value = analogRead(analogPin);

  delayMicroseconds(40);
  digitalWrite(ledPin, HIGH);

  delayMicroseconds(9680);

  float voltage = value * (5.0 / 1024.0);

  float dustDensity = (voltage - 0.1) * 1000;

  if (dustDensity < 0)
    dustDensity = 0;

  return dustDensity;
}

void setup() {

  lcd.init();
  lcd.backlight();

  pinMode(LED_IN, OUTPUT);
  pinMode(LED_OUT, OUTPUT);

  pinMode(ALERT_LED, OUTPUT);

  // Motor Driver Pins
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Fan 1 ON
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  // Fan 2 ON
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  Serial.begin(9600);
}

void loop() {

  // Read Gas Sensors
  int gasIn = analogRead(MQ_IN);
  int gasOut = analogRead(MQ_OUT);

  // Read Dust Sensors
  float dustIn = readDust(LED_IN, DUST_IN);
  float dustOut = readDust(LED_OUT, DUST_OUT);

  // Filter Efficiency
  float efficiency = 0;

  if (dustIn > 0) {
    efficiency = ((dustIn - dustOut) / dustIn) * 100.0;
  }

  //--------------------------------------------------
  // ALERT CONDITIONS
  //--------------------------------------------------

  // Adjust thresholds if needed
  if (gasIn > 200 || dustIn > 800) {
    digitalWrite(ALERT_LED, HIGH);
  }
  else {
    digitalWrite(ALERT_LED, LOW);
  }

  //--------------------------------------------------
  // 1st Slide
  //--------------------------------------------------
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("DUST IN:");
  lcd.print((int)dustIn);

  lcd.setCursor(0, 1);
  lcd.print("GAS IN:");
  lcd.print(gasIn);

  delay(3000);

  //--------------------------------------------------
  // 2nd Slide
  //--------------------------------------------------
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("DUST OUT:");
  lcd.print((int)dustOut);

  lcd.setCursor(0, 1);
  lcd.print("GAS OUT:");
  lcd.print(gasOut);

  delay(3000);

  //--------------------------------------------------
  // 3rd Slide
  //--------------------------------------------------
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("FILTER EFF:");

  lcd.setCursor(0, 1);
  lcd.print((int)efficiency);
  lcd.print("%");

  delay(3000);

  //--------------------------------------------------
  // Serial Monitor
  //--------------------------------------------------
  Serial.print("Dust In: ");
  Serial.print(dustIn);

  Serial.print(" Dust Out: ");
  Serial.print(dustOut);

  Serial.print(" Gas In: ");
  Serial.print(gasIn);

  Serial.print(" Gas Out: ");
  Serial.print(gasOut);

  Serial.print(" Efficiency: ");
  Serial.print(efficiency);

  Serial.println("%");
}