#include <WiFi.h>
#include <WebServer.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

/* ---------------- PIN DEFINITIONS ---------------- */
#define VOLT_PIN 34
#define CURRENT_PIN 35
#define RELAY1 14
#define RELAY2 12
#define DHTPIN 4
#define DHTTYPE DHT11

/* ---------------- GLOBAL OBJECTS ---------------- */
LiquidCrystal_I2C lcd(0x27, 16, 2);
WebServer server(80);
DHT dht(DHTPIN, DHTTYPE);

/* ---------------- WIFI DETAILS ---------------- */
/* Replace these placeholders locally. Do NOT commit real credentials. */
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

/* ---------------- CALIBRATION VALUES ---------------- */
float R1 = 30000.0;
float R2 = 7500.0;
float acsOffset = 0;
float tempLimit = 30.0;

/* ---------------- VARIABLES ---------------- */
float voltage = 0, current = 0, temp = 0;
float prevVolt = 0, prevCurr = 0;
unsigned long lastUpdate = 0;
bool tempHigh = false;

/* ---------------- READ VOLTAGE ---------------- */
float readVoltage() {
  int adcValue = analogRead(VOLT_PIN);
  float adcVolt = (adcValue / 4095.0) * 3.3;
  float actual = adcVolt * ((R1 + R2) / R2);

  actual = (actual * 0.7) + (prevVolt * 0.3);
  prevVolt = actual;

  return actual;
}

/* ---------------- READ CURRENT ---------------- */
float readCurrent() {
  float sensor = analogRead(CURRENT_PIN);
  float v = (sensor / 4095.0) * 3.3;

  float amps = (v - 2.5) / 0.185;
  amps -= acsOffset;

  if (abs(amps) < 0.05) amps = 0;

  amps = (amps * 0.7) + (prevCurr * 0.3);
  prevCurr = amps;

  return amps;
}

/* ---------------- LCD UPDATE ---------------- */
void updateLCD() {
  lcd.clear();

  if (tempHigh) {
    lcd.setCursor(0, 0);
    lcd.print("TEMP HIGH >30!");
    lcd.setCursor(0, 1);
    lcd.print("Relays OFF");
    return;
  }

  lcd.setCursor(0, 0);
  lcd.print("V:");
  lcd.print(voltage, 1);
  lcd.print(" I:");
  lcd.print(current, 2);

  lcd.setCursor(0, 1);
  lcd.print("T:");
  lcd.print(temp);
  lcd.print("C");
}

/* ---------------- TEMP CONTROL ---------------- */
void checkTemp() {
  if (temp > tempLimit) {
    tempHigh = true;
    digitalWrite(RELAY1, LOW);
    digitalWrite(RELAY2, LOW);
  } else {
    tempHigh = false;
  }
}

/* ---------------- WEB PAGE ---------------- */
String webpage() {
  String msg = tempHigh ? "TEMP HIGH - RELAYS OFF" : "Normal";

  String html = R"=====(
  <html>
  <body style='background:#222;color:white;font-family:Arial;text-align:center;'>
    <h2 style='color:#00eaff;'>Transformer Health Monitoring</h2>

    <div style='padding:15px;background:#333;border-radius:10px;width:300px;margin:auto;'>
      <h3>Voltage: <span style='color:#00ff7f;'>)=====" + String(voltage, 1) + R"=====( V</span></h3>
      <h3>Current: <span style='color:#ffdd00;'>)=====" + String(current, 2) + R"=====( A</span></h3>
      <h3>Temp: <span style='color:#ff4444;'>)=====" + String(temp) + R"=====( C</span></h3>

      <p style='color:#ff3333;font-weight:bold;'>)=====" + msg + R"=====(</p>

      <br>
      <a href='/r1on'><button style='padding:10px;width:120px;background:green;color:white;border:none;border-radius:8px;'>Relay 1 ON</button></a>
      <a href='/r1off'><button style='padding:10px;width:120px;background:red;color:white;border:none;border-radius:8px;'>Relay 1 OFF</button></a>
      <br><br>
      <a href='/r2on'><button style='padding:10px;width:120px;background:green;color:white;border:none;border-radius:8px;'>Relay 2 ON</button></a>
      <a href='/r2off'><button style='padding:10px;width:120px;background:red;color:white;border:none;border-radius:8px;'>Relay 2 OFF</button></a>
    </div>
  </body>
  </html>
  )=====";

  return html;
}

/* ---------------- RELAY HANDLERS ---------------- */
void r1on() { if (!tempHigh) digitalWrite(RELAY1, HIGH); server.send(200, "text/html", webpage()); }
void r1off() { digitalWrite(RELAY1, LOW); server.send(200, "text/html", webpage()); }
void r2on() { if (!tempHigh) digitalWrite(RELAY2, HIGH); server.send(200, "text/html", webpage()); }
void r2off() { digitalWrite(RELAY2, LOW); server.send(200, "text/html", webpage()); }

/* ---------------- SETUP ---------------- */
void setup() {
  Serial.begin(115200);

  pinMode(RELAY1, OUTPUT);
  pinMode(RELAY2, OUTPUT);
  digitalWrite(RELAY1, LOW);
  digitalWrite(RELAY2, LOW);

  lcd.begin();
  lcd.backlight();

  dht.begin();

  /* ----------- AUTO CALIBRATE ACS712 ZERO OFFSET ---------- */
  float zero = 0;
  for (int i = 0; i < 100; i++) {
    zero += analogRead(CURRENT_PIN);
    delay(5);
  }
  zero = zero / 100.0;
  float zeroVolt = (zero / 4095.0) * 3.3;
  acsOffset = (zeroVolt - 2.5) / 0.185;

  WiFi.begin(ssid, password);
  lcd.setCursor(0,0);
  lcd.print("Connecting WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
  }

  lcd.clear();
  lcd.print("IP:");
  lcd.setCursor(0,1);
  lcd.print(WiFi.localIP().toString());

  server.on("/", []() { server.send(200, "text/html", webpage()); });
  server.on("/r1on", r1on);
  server.on("/r1off", r1off);
  server.on("/r2on", r2on);
  server.on("/r2off", r2off);

  server.begin();
}

/* ---------------- LOOP ---------------- */
void loop() {
  server.handleClient();

  if (millis() - lastUpdate >= 2000) {
    lastUpdate = millis();

    voltage = readVoltage();
    current = -(readCurrent());
    temp = dht.readTemperature();

    checkTemp();
    updateLCD();
  }
}
