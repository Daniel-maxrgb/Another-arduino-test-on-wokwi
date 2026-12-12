#include <OneWire.h>
#include <DallasTemperature.h>
#include <LiquidCrystal.h>

const int ONE_WIRE_BUS = 8;
const unsigned long READ_INTERVAL = 1000;   // read every 1 second

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);      // RS, E, D4, D5, D6, D7

unsigned long lastRead = 0;
int deviceCount = 0;

void setup() {
  Serial.begin(9600);
  lcd.begin(16, 2);
  sensors.begin();

  lcd.print("Thermometer ON");
  delay(1000);
  lcd.clear();

  // Diagnostic: how many DS18B20 sensors can we see?
  deviceCount = sensors.getDeviceCount();
  Serial.print("Sensors found: ");
  Serial.println(deviceCount);

  lcd.print("Sensors found: ");
  lcd.print(deviceCount);
  delay(1500);
  lcd.clear();

  if (deviceCount == 0) {
    lcd.print("No sensor found");
    lcd.setCursor(0, 1);
    lcd.print("Check wiring");
    Serial.println("No sensor found. Check DQ->pin 8, VCC->5V, GND, 4.7k pull-up.");
  }
}

void loop() {
  // Non-blocking timing with millis()
  unsigned long now = millis();
  if (now - lastRead < READ_INTERVAL) {
    return;
  }
  lastRead = now;

  // Try to detect the sensor again in case it was connected late
  if (deviceCount == 0) {
    sensors.begin();
    deviceCount = sensors.getDeviceCount();
    if (deviceCount == 0) {
      return;                               // still nothing, keep the message
    }
    lcd.clear();
  }

  sensors.requestTemperatures();
  float temperature = sensors.getTempCByIndex(0);

  lcd.setCursor(0, 0);
  lcd.print("Temperature:    ");
  lcd.setCursor(0, 1);

  if (temperature == DEVICE_DISCONNECTED_C) {
    lcd.print("Sensor Error    ");
    Serial.println("Sensor Error (-127)");
  } else {
    lcd.print(temperature, 1);              // one decimal place
    lcd.print((char)223);                   // degree symbol on the LCD
    lcd.print("C        ");
    Serial.print("Temperature: ");
    Serial.print(temperature, 1);
    Serial.println(" C");
  }
}