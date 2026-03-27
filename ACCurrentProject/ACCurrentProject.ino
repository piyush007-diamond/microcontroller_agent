/*
 * AC Current Measurement with WiFi (ACS712 + ESP32)
 * 
 * Hardware:
 * - ACS712 ELC-05B (5A)
 * - ESP32 (3.3V ADC)
 * - Voltage Divider: 1k / 1k on GPIO 34
 */

#include "ACS712.h"
#include <WiFi.h>

// WiFi Credentials
const char* ssid = "Redmi Note 13 5G";
const char* password = "password";


WiFiServer server(80);

// Sensor Settings
const int SENSOR_PIN = 34;
const int SENSITIVITY = 185; // mV/A
ACS712 sensor(SENSOR_PIN, 6.6, 4096, SENSITIVITY);

float lastAmps = 0.0;
unsigned long lastMeasureTime = 0;

void setup() {
  Serial.begin(115200);
  
  // WiFi Setup
  Serial.println("\nConnecting to WiFi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected.");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
  
  server.begin();

  // Sensor Calibration
  // Reverting to default midpoint since we will handle the 0.680A offset in software.
  Serial.println("Calibrating sensor...");
  sensor.setMidPoint(2048); 
  Serial.println("ACS712 WiFi Server Initialized.");
}

void loop() {
  // Update measurement every 500ms
  if (millis() - lastMeasureTime > 500) {
    float mA = sensor.mA_AC(50, 10);
    float rawAmps = mA / 1000.0;
    
    // Custom Offset Logic requested by USER
    float zeroOffset = 0.680;
    if (rawAmps <= zeroOffset) {
      lastAmps = 0.0;
    } else {
      lastAmps = rawAmps - zeroOffset;
    }
    
    lastMeasureTime = millis();
    
    Serial.print("Current: ");
    Serial.print(lastAmps, 3);
    Serial.println(" A");
  }

  WiFiClient client = server.available();
  if (client) {
    String header = "";
    while (client.connected()) {
      if (client.available()) {
        char c = client.read();
        header += c;
        if (c == '\n') {
          if (header.indexOf("GET /json") >= 0) {
            client.println("HTTP/1.1 200 OK");
            client.println("Content-type:application/json");
            client.println("Connection: close");
            client.println();
            client.print("{\"current_amps\":");
            client.print(lastAmps, 3);
            client.println("}");
            break;
          } else if (header.indexOf("GET / ") >= 0 || header.indexOf("GET /index") >= 0) {
            // Simple Status Page
            client.println("HTTP/1.1 200 OK");
            client.println("Content-type:text/html");
            client.println("Connection: close");
            client.println();
            client.println("<!DOCTYPE html><html><head><meta http-equiv='refresh' content='1'>");
            client.println("<style>body{font-family:sans-serif;background:#0f172a;color:#fff;text-align:center;padding:50px;}");
            client.println(".val{font-size:4em;color:#38bdf8;font-weight:bold;}</style></head><body>");
            client.println("<h1>AC Current Monitor</h1>");
            client.print("<div class='val'>");
            client.print(lastAmps, 3);
            client.println(" A</div>");
            client.println("</body></html>");
            break;
          }
        }
      }
    }
    delay(1);
    client.stop();
  }
}
