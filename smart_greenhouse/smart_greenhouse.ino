
#include <LiquidCrystal.h>
#include <Servo.h>

// ================= LCD =================
LiquidCrystal lcd(7, 6, 5, 4, 3, 2);

// ================= SERVO =================
Servo irrigationServo;
const int servoPin = 12;

const int valveOpen = 90;
const int valveClosed = 0;

// ================= SENSORS =================
const int temperaturePin = A0;
const int moisturePin = A1;

// ================= OUTPUTS =================
const int buzzerPin = 8;
const int greenLED = 9;
const int yellowLED = 10;
const int redLED = 11;

// ================= VARIABLES =================
int temperatureReading;
int moistureReading;

float voltage;
float temperatureC;

int moisturePercentage;

bool irrigationOn = false;
bool highTemperatureAlert = false;

// ================= BUZZER =================
int alarmFrequency = 0;

// ================= SETUP =================
void setup() {

  pinMode(buzzerPin, OUTPUT);

  pinMode(greenLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  lcd.begin(16, 2);

  irrigationServo.attach(servoPin);
  irrigationServo.write(valveClosed);

  Serial.begin(9600);

  lcd.setCursor(0, 0);
  lcd.print("GREENHOUSE");
  lcd.setCursor(0, 1);
  lcd.print("SYSTEM STARTING");

  delay(2000);
  lcd.clear();
}

// ================= MAIN LOOP =================
void loop() {

  // 1. TEMPERATURE SENSOR

  temperatureReading = analogRead(temperaturePin);

  voltage = temperatureReading * (5.0 / 1023.0);

  temperatureC = (voltage - 0.5) * 100.0;


  // 2. SOIL MOISTURE SENSOR

  moistureReading = analogRead(moisturePin);

  moisturePercentage = map(
    moistureReading, 1023, 0, 0, 100
  );

  moisturePercentage = constrain(
    moisturePercentage, 0, 100
  );


  // 3. AUTOMATIC IRRIGATION

  if (moisturePercentage < 30) {

    irrigationOn = true;

  }

  else if (moisturePercentage > 50) {

    irrigationOn = false;

  }

  if (irrigationOn) {

    irrigationServo.write(valveOpen);

  }

  else {

    irrigationServo.write(valveClosed);

  }


  // 4. TEMPERATURE CONTROL

  if (temperatureC > 35) {

    highTemperatureAlert = true;

  }

  else if (temperatureC < 32) {

    highTemperatureAlert = false;

  }


  // 5. LED INDICATORS

  if (highTemperatureAlert) {

    digitalWrite(redLED, HIGH);
    digitalWrite(yellowLED, LOW);
    digitalWrite(greenLED, LOW);

  }

  else if (irrigationOn ||
           moisturePercentage <= 50 ||
           temperatureC >= 32) {

    digitalWrite(redLED, LOW);
    digitalWrite(yellowLED, HIGH);
    digitalWrite(greenLED, LOW);

  }

  else {

    digitalWrite(redLED, LOW);
    digitalWrite(yellowLED, LOW);
    digitalWrite(greenLED, HIGH);

  }


  // 6. INDEPENDENT BUZZER CONTROL

  alarmFrequency = 0;

  // LOW MOISTURE: 1000 Hz
  // Works independently of temperature

  if (moisturePercentage < 30) {

    alarmFrequency = 1000;

  }

  // HIGH TEMPERATURE: 1500 Hz

  if (highTemperatureAlert) {

    if (alarmFrequency == 0) {

      alarmFrequency = 1500;

    }

    else {

      alarmFrequency = 2000;

    }

  }

  // Activate buzzer

  if (alarmFrequency > 0) {

    tone(buzzerPin, alarmFrequency);

  }

  else {

    noTone(buzzerPin);

  }


  // 7. LCD DISPLAY

  lcd.setCursor(0, 0);

  lcd.print("T:");
  lcd.print(temperatureC, 1);
  lcd.print("C S:");
  lcd.print(moisturePercentage);
  lcd.print("%   ");

  lcd.setCursor(0, 1);

  if (moisturePercentage < 30 &&
      highTemperatureAlert) {

    lcd.print("HOT & DRY!      ");

  }

  else if (moisturePercentage < 30) {

    lcd.print("SOIL TOO DRY!   ");

  }

  else if (highTemperatureAlert) {

    lcd.print("TEMP TOO HIGH!  ");

  }

  else if (irrigationOn) {

    lcd.print("IRRIGATION: ON  ");

  }

  else {

    lcd.print("IRRIGATION: OFF ");

  }


  // 8. SERIAL MONITOR

  Serial.print("Temperature: ");
  Serial.print(temperatureC);
  Serial.print(" C | Moisture: ");
  Serial.print(moisturePercentage);
  Serial.print("% | Irrigation: ");
  Serial.print(irrigationOn ? "ON" : "OFF");

  Serial.print(" | Buzzer: ");

  if (alarmFrequency == 0) {

    Serial.println("OFF");

  }

  else {

    Serial.print(alarmFrequency);
    Serial.println(" Hz");

  }

  delay(200);

}
