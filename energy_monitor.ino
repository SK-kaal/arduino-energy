#include <SPI.h>
#include <WiFiNINA.h>
#include <ArduinoHttpClient.h>

char ssid[] = "BT-25F6FS";
char pass[] = "3RNcaNXGnAh7ef";

const char serverAddress[] = "192.168.1.83";
const int port = 5000;

const int sensorPin = A2;
const float mainsVoltage = 230.0;
const float tariffPerKWh = 0.245;   // adjust if needed

WiFiClient wifi;
HttpClient client = HttpClient(wifi, serverAddress, port);

void connectToWiFi() {
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    WiFi.begin(ssid, pass);
    delay(3000);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("Connected to WiFi");
  Serial.print("Arduino IP: ");
  Serial.println(WiFi.localIP());
}

// Simple sensor reading method for prototype/demo
float readCurrent() {
  int rawMax = 0;
  int rawMin = 1023;

  // Sample for a short period
  unsigned long startTime = millis();
  while (millis() - startTime < 1000) {
    int raw = analogRead(sensorPin);

    if (raw > rawMax) rawMax = raw;
    if (raw < rawMin) rawMin = raw;
  }

  int peakToPeak = rawMax - rawMin;

  // Convert ADC range to voltage
  float voltage = (peakToPeak * 3.3) / 1023.0;

  // Approximate current scaling
  // This factor may need slight adjustment based on your circuit
  float current = voltage * 10.0;

  // Small noise filter
  if (current < 0.15) {
    current = 0.0;
  }

  return current;
}

float calculatePower(float current) {
  return current * mainsVoltage;
}

float calculateCost(float powerWatts) {
  float kWhEquivalent = powerWatts / 1000.0;
  return kWhEquivalent * tariffPerKWh;
}

void sendReading(float current, float powerWatts, float estimatedCost) {
  String jsonData = "{";
  jsonData += "\"deviceId\":\"mkr1010_01\",";
  jsonData += "\"current\":" + String(current, 2) + ",";
  jsonData += "\"powerWatts\":" + String(powerWatts, 2) + ",";
  jsonData += "\"estimatedCost\":" + String(estimatedCost, 4);
  jsonData += "}";

  Serial.println("Sending JSON:");
  Serial.println(jsonData);

  client.beginRequest();
  client.post("/api/readings");
  client.sendHeader("Content-Type", "application/json");
  client.sendHeader("Content-Length", jsonData.length());
  client.beginBody();
  client.print(jsonData);
  client.endRequest();

  int statusCode = client.responseStatusCode();
  String response = client.responseBody();

  Serial.print("Status code: ");
  Serial.println(statusCode);
  Serial.print("Response: ");
  Serial.println(response);
  Serial.println("------------------------");
}

void setup() {
  Serial.begin(115200);
  while (!Serial) {}

  connectToWiFi();
}

void loop() {
  float current = readCurrent();
  float powerWatts = calculatePower(current);
  float estimatedCost = calculateCost(powerWatts);

  Serial.print("Current: ");
  Serial.print(current);
  Serial.println(" A");

  Serial.print("Power: ");
  Serial.print(powerWatts);
  Serial.println(" W");

  Serial.print("Estimated Cost: ");
  Serial.println(estimatedCost);

  sendReading(current, powerWatts, estimatedCost);

  delay(5000);
}
