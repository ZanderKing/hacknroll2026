#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClient.h>
#include <ArduinoJson.h>
#include <SoftwareSerial.h>

// --- Wi-Fi Settings ---
// Set these to your network before flashing.
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// --- Website API Endpoint ---
// Replace with your own server URL or IP address.
const char* serverUrl = "http://192.168.1.100:3000/api/receive";

// --- SoftwareSerial Setup ---
// RX on D7 (GPIO 13), TX on D6 (GPIO 12)
SoftwareSerial nanoSerial(13, 12); 

void setup() {
  Serial.begin(115200);
  nanoSerial.begin(9600);

  // Connect to Wi-Fi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected!");
}

void loop() {
  if (nanoSerial.available() > 0) {
    char receivedKey = nanoSerial.read();
    Serial.print("Data from Nano: ");
    Serial.println(receivedKey);

    // Send JSON to website
    sendJsonToServer(receivedKey);
  }
}

void sendJsonToServer(char key) {
  if (WiFi.status() == WL_CONNECTED) {
    WiFiClient client;
    HTTPClient http;

    // Initialize the request
    http.begin(client, serverUrl);
    http.addHeader("Content-Type", "application/json");

    // Create JSON document
    StaticJsonDocument<200> doc;
    doc["number_sent"] = String(key);
    
    // Convert JSON to string
    String jsonOutput;
    serializeJson(doc, jsonOutput);

    // Send the POST request
    int httpResponseCode = http.POST(jsonOutput);

    if (httpResponseCode > 0) {
      Serial.print("HTTP Response code: ");
      Serial.println(httpResponseCode);
    } else {
      Serial.print("Error code: ");
      Serial.println(httpResponseCode);
    }

    http.end();
  } else {
    Serial.println("WiFi Disconnected");
  }
}