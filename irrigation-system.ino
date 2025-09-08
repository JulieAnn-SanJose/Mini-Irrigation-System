#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

#define SOIL_MOISTURE_PIN A1 // setup capacitive soil moisture sensor
const int soilLow = 820;
const int soilHigh = 460;
#define ULTRASONIC_TRIGGER_PIN 9
#define ULTRASONIC_ECHO_PIN 10
#define DHT_PIN 2
#define Valve 6  // Valve to stop water supply connected to container (BLUE LED)
#define MOTOR_PIN 5 // Motor pump pin (RED LED)
#define Sprinkler 7 // Sprinkler pin (GREEN LED)
#define yButton 4 // yellow button
#define rButton 3 // red button
#define ldResistor A6 //LDR for light detection
#define speaker 11 //buzzer speaker pin

#define THRESHOLD_MOISTURE 100  // Adjust the moisture threshold as needed
#define MIN_WATER_LEVEL 10      // Minimum water level in cm before triggering an alert

//speaker notes
#define C 262
#define D 294
#define E 330
#define F 349
#define G 392
#define A 440
#define B 494
#define C2 523

DHT dht(DHT_PIN, DHT11);
LiquidCrystal_I2C lcd(0x27, 16, 2);

unsigned long humidityStartTime = 0;  // Variable to store the start time of humidity at 100
unsigned long durationThreshold = 1000;  // 1 second threshold



void setup() {
  Serial.begin(9600);
  Wire.begin();
  pinMode(SOIL_MOISTURE_PIN, INPUT);
  pinMode(ULTRASONIC_TRIGGER_PIN, OUTPUT);
  pinMode(ULTRASONIC_ECHO_PIN, INPUT);
  pinMode(Valve, OUTPUT);
  pinMode(MOTOR_PIN, OUTPUT);
  pinMode(Sprinkler, OUTPUT);

  pinMode(yButton, INPUT_PULLUP);
  pinMode(rButton, INPUT_PULLUP);

  pinMode(speaker, OUTPUT);
  
  dht.begin();
  lcd.init();
  lcd.backlight();

  lcd.print("IrrigationSystem");
  tone(speaker, C, 500);
  delay(250);
  tone(speaker, D, 500);
  delay(250);
  tone(speaker, E, 500);
  delay(250);
  noTone(speaker);
  delay(2000);
  lcd.clear();
  lcd.print("By Pro-crammers");
  delay(2000);
  tone(speaker, E, 500);
  delay(250);
  tone(speaker, D, 500);
  delay(250);
  tone(speaker, C, 500);
  delay(250);
  noTone(speaker);
  lcd.clear();
}

int lcdCase = 0;

void loop() {
  //read sunlight
  int ldrValue = analogRead(ldResistor);

  // Read soil moisture level
  int sensorVal = analogRead(SOIL_MOISTURE_PIN);
  int moistVal = constrain(sensorVal, soilHigh, soilLow);
  int moisture_percentage = map(moistVal, soilLow, soilHigh, 0, 100);

  Serial.print("Soil Moisture: ");
  Serial.print(moisture_percentage);
  Serial.println("%\n");

  // Read temperature and humidity
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.print("C | Humidity: ");
  Serial.print(humidity);
  Serial.println("%\n");

  // Read ultrasonic sensor for water level
  float waterLevel = getWaterLevel();
  Serial.print("Water Level: ");
  Serial.print(waterLevel);
  Serial.println(" cm\n");

  // Control the motor based on soil moisture and water level readings (RED LED)
  if (moisture_percentage < 20) {
    digitalWrite(MOTOR_PIN, HIGH);  // Set motor pin HIGH when less than 20% moist
  } else if (moisture_percentage > 60) {
    digitalWrite(MOTOR_PIN, LOW); // Set motor pin LOW when greater than 60% moist
  }

  // Check humidity level and start the timer (sprinkler GREEN LED)
  if (humidity >= 70) {
    if (humidityStartTime == 0) {
      humidityStartTime = millis();  // Record the start time
    } else {
      // Check if the duration exceeds the threshold
      if (millis() - humidityStartTime >= durationThreshold) {
        // Trigger the motor pump
        digitalWrite(Sprinkler, HIGH);
        delay(100);
        digitalWrite(Sprinkler, LOW);
        delay(100);
        digitalWrite(Sprinkler, HIGH);
        delay(100);
        digitalWrite(Sprinkler, LOW);
        delay(100);
        digitalWrite(Sprinkler, HIGH);
        delay(100);
        digitalWrite(Sprinkler, LOW);
        delay(100);
        digitalWrite(Sprinkler, HIGH);
        delay(100);
        digitalWrite(Sprinkler, LOW);
      
      }
    }
  } else {
    // Reset the timer if humidity is not 100
    humidityStartTime = 0;
  }

  //detect water level then turn valve on (BLUE LED)
  if (waterLevel > 30) {
    digitalWrite(Valve, LOW);  // Set relay valve COM and NO (ON) when waterlevel far from sensor(BLUE LED)
  } else if (waterLevel < 10) {
    digitalWrite(Valve, HIGH); // Set relay valve COM and NC (OFF) when water level close to sensor(BLUE LED)
  }

  // Display sensor readings on LCD
  if(digitalRead(yButton) == LOW){
    lcd.clear();
    lcdCase++;
    tone(speaker, A, 500);
    Serial.println("Button is pressed!\n");
    Serial.println(lcdCase);
    Serial.println();
    delay(100);

  } else if(digitalRead(rButton) == LOW){
    lcdCase = 0;
    restartBuzz();
    Serial.println("Back to start");
    delay(100);
  }

  // detect ldr
  if(ldrValue < 40){
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("NOT ENOUGH LIGHT");
    delay(500);
    noSunBuzz();
  } else{

      switch (lcdCase){
      case 0:
        //display start
        lcd.setCursor(0, 0);
        lcd.print("Press the button");
        lcd.setCursor(0,1);
        lcd.print("to next sensor");
        noTone(speaker);
        break;

      case 1:
        //display soil moisture
        noTone(speaker);
        lcd.setCursor(0, 0);
        lcd.print("Soil Moisture: ");
        lcd.setCursor(0, 1);
        lcd.print(moisture_percentage);
        lcd.print("%");
        delay(50);
        break;

      case 2:
        //display water level 
        noTone(speaker);
        lcd.setCursor(0, 0);
        lcd.print("Water Level cm: ");
        lcd.setCursor(0, 1);
        lcd.print(waterLevel);
        delay(50);
        break;

      case 3:
        //display temperature
        noTone(speaker);
        lcd.setCursor(0, 0);
        lcd.print("Temperature: ");
        lcd.setCursor(0, 1);
        lcd.print(temperature);
        lcd.print("C");
        delay(50);
        break;

      case 4:
        // display humidity
        noTone(speaker);
        lcd.setCursor(0, 0);
        lcd.print("Humidity: ");
        lcd.setCursor(0, 1);
        lcd.print(humidity);
        lcd.print("%");
        delay(50);
        break;

      case 5:
        lcdCase = 1;
        noTone(speaker);
        delay(100);
        break;
    }
  }
}

void noSunBuzz(){
  tone(speaker, F, 500);
  delay(100);
  tone(speaker, G, 500);
  delay(100);
  noTone(speaker);
  delay(100);
}

void restartBuzz(){
  tone(speaker, A, 500);
  delay(100);
  tone(speaker, B, 500);
  delay(100);
  tone(speaker, C2, 500);
  delay(100);
  noTone(speaker);
  delay(100);

}

//function for ultrasonic
float getWaterLevel() {
  digitalWrite(ULTRASONIC_TRIGGER_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(ULTRASONIC_TRIGGER_PIN, LOW);

  float duration = pulseIn(ULTRASONIC_ECHO_PIN, HIGH);
  float distance = duration * 0.034 / 2;
  return distance;
}