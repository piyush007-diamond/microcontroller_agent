#include <WiFi.h>

const char* ssid = "Redmi Note 13 5G";
const char* password = "password";

WiFiServer server(80);

const int sensorPin = 35;

// ADC constants
const float ADC_SCALE = 3.3 / 4095.0; // Convert 12-bit ADC to volts
const int NUM_SAMPLES = 1000;          // Fixed sample count for stable RMS

// Transformer gain factor (NO voltage divider)
// With divider: gain = 2196. Without divider: signal is 2x, so gain = 1098
float sensitivity = 1098.0;
float currentRMS = 0;

// Noise floor: below this ADC voltage, output 0V (suppresses idle noise)
const float NOISE_FLOOR = 0.02; // 20mV

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);

  Serial.println("\n--- Robust AC Monitor Initializing ---");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected.");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
  server.begin();
}

float calculateRMS() {
  double sumSquare = 0;
  double sumRaw = 0;
  
  // Fixed 1000 samples for stable measurement
  for (int i = 0; i < NUM_SAMPLES; i++) {
    int raw = analogRead(sensorPin);
    sumSquare += (double)raw * raw;
    sumRaw += raw;
  }
  
  double meanRaw = sumRaw / NUM_SAMPLES;
  double meanSquare = (sumSquare / NUM_SAMPLES) - (meanRaw * meanRaw);
  if (meanSquare < 0) meanSquare = 0;
  
  float rmsRawUnits = sqrt(meanSquare);
  
  // Debug output
  Serial.print("Raw RMS(ADC): ");
  Serial.print(rmsRawUnits);
  Serial.print(" | ");
  
  return rmsRawUnits;
}

void loop() {
  float rawRMS = calculateRMS();

  // Step 1: Convert ADC RMS to actual voltage
  float adcVoltage = rawRMS * ADC_SCALE;
  
  // Step 2: Noise floor - suppress idle/floating noise
  if (adcVoltage < NOISE_FLOOR) {
    currentRMS = 0.0;
  } else {
    // Step 3: Apply transformer gain to get mains voltage
    currentRMS = adcVoltage * sensitivity;
  }

  Serial.print("ADC_V: ");
  Serial.print(adcVoltage, 4);
  Serial.print(" | V_est: ");
  Serial.println(currentRMS);

  WiFiClient client = server.available();
  if (client) {
    Serial.println("New Client.");
    String currentLine = "";
    String request = "";
    boolean requestLineFound = false;

    while (client.connected()) {
      if (client.available()) {
        char c = client.read();
        if (c == '\n') {
          if (currentLine.length() == 0) {
            if (request.indexOf("GET /voltage") >= 0) {
              client.println("HTTP/1.1 200 OK");
              client.println("Content-type:application/json");
              client.println("Cache-Control: no-cache");
              client.println("Connection: close");
              client.println();
              client.print("{\"voltage\":");
              client.print(currentRMS);
              client.print(",\"raw\":");
              client.print(rawRMS);
              client.println("}");
            } else {
              client.println("HTTP/1.1 200 OK");
              client.println("Content-type:text/html");
              client.println("Connection: close");
              client.println();
              client.println("<!DOCTYPE html><html><head><title>AC Monitor</title>");
              client.println("<style>body{font-family:sans-serif; background:#020617; color:white; text-align:center; padding-top:10vh;}");
              client.println(".card{background:#1e293b; border-radius:20px; padding:40px; display:inline-block; border:1px solid #334155;}");
              client.println(".val{font-size:5rem; color:#facc15; font-weight:bold;}</style>");
              client.println("<script>function update(){fetch('/voltage').then(r=>r.json()).then(d=>{");
              client.println("document.getElementById('v').innerText=d.voltage.toFixed(1)+'V';");
              client.println("document.getElementById('r').innerText='Raw: '+d.raw.toFixed(1);");
              client.println("document.getElementById('c').innerText=new Date().toLocaleTimeString();");
              client.println("});} setInterval(update,1000);</script></head><body>");
              client.println("<div class='card'><h1>AC Voltage</h1><div class='val' id='v'>--V</div>");
              client.println("<div id='c' style='color:#facc15'>--:--:--</div>");
              client.println("<div id='r' style='color:#64748b; font-size:0.8rem; margin-top:10px;'>Raw: --</div></div>");
              client.println("</body></html>");
            }
            break; 
          } else {
            if (!requestLineFound) { request = currentLine; requestLineFound = true; }
            currentLine = "";
          }
        } else if (c != '\r') { currentLine += c; }
      }
    }
    client.stop();
    Serial.println("Client Disconnected.");
  }
}
