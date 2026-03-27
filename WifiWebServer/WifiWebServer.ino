#include <WiFi.h>

const char* ssid = "Redmi Note 13 5G";
const char* password = "password";

WiFiServer server(80);

const int ledPin = 23;
bool ledState = LOW;

void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, ledState);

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
}

void loop() {
  WiFiClient client = server.available();

  if (client) {
    String header = "";
    String currentLine = "";
    while (client.connected()) {
      if (client.available()) {
        char c = client.read();
        header += c;
        if (c == '\n') {
          if (currentLine.length() == 0) {
            // Handle requests
            if (header.indexOf("GET /H") >= 0) {
              ledState = HIGH;
              digitalWrite(ledPin, ledState);
            } else if (header.indexOf("GET /L") >= 0) {
              ledState = LOW;
              digitalWrite(ledPin, ledState);
            } else if (header.indexOf("GET /json") >= 0) {
              // Simulated Sensor Data
              int simulatedLight = random(0, 4096); 
              client.println("HTTP/1.1 200 OK");
              client.println("Content-type:application/json");
              client.println("Connection: close");
              client.println();
              client.print("{\"led_status\":\"");
              client.print(ledState ? "ON" : "OFF");
              client.print("\",\"light_level\":");
              client.print(simulatedLight);
              client.println("}");
              break;
            }

            // HTTP Response
            client.println("HTTP/1.1 200 OK");
            client.println("Content-type:text/html");
            client.println("Connection: close");
            client.println();
            
            // HTML/CSS/JS
            client.println("<!DOCTYPE html><html>");
            client.println("<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">");
            client.println("<link rel=\"icon\" href=\"data:,\">");
            client.println("<style>");
            client.println("body { font-family: 'Inter', -apple-system, sans-serif; background: #0f172a; color: #f8fafc; display: flex; justify-content: center; align-items: center; height: 100vh; margin: 0; }");
            client.println(".card { background: rgba(30, 41, 59, 0.7); backdrop-filter: blur(12px); border: 1px solid rgba(255, 255, 255, 0.1); border-radius: 24px; padding: 40px; box-shadow: 0 25px 50px -12px rgba(0, 0, 0, 0.5); text-align: center; max-width: 320px; width: 90%; }");
            client.println("h2 { margin-bottom: 8px; font-weight: 700; background: linear-gradient(to right, #38bdf8, #818cf8); -webkit-background-clip: text; -webkit-text-fill-color: transparent; }");
            client.println(".status { font-size: 0.875rem; color: #94a3b8; margin-bottom: 32px; }");
            client.println(".switch { position: relative; display: inline-block; width: 80px; height: 44px; }");
            client.println(".switch input { opacity: 0; width: 0; height: 0; }");
            client.println(".slider { position: absolute; cursor: pointer; top: 0; left: 0; right: 0; bottom: 0; background-color: #334155; transition: .4s; border-radius: 34px; }");
            client.println(".slider:before { position: absolute; content: \"\"; height: 36px; width: 36px; left: 4px; bottom: 4px; background-color: white; transition: .4s; border-radius: 50%; box-shadow: 0 4px 6px -1px rgba(0, 0, 0, 0.1); }");
            client.println("input:checked + .slider { background: linear-gradient(to right, #0ea5e9, #6366f1); }");
            client.println("input:checked + .slider:before { transform: translateX(36px); }");
            client.println(".led-state { margin-top: 24px; font-weight: 600; font-size: 1.125rem; }");
            client.println(".on { color: #38bdf8; } .off { color: #64748b; }");
            client.println("</style></head>");
            client.println("<body>");
            client.println("<div class=\"card\">");
            client.println("<h2>ESP32 Dashboard</h2>");
            client.println("<div class=\"status\">Controlled via WiFi</div>");
            client.print("<label class=\"switch\"><input type=\"checkbox\" onchange=\"toggleLED(this)\"");
            if (ledState == HIGH) client.print(" checked");
            client.println("><span class=\"slider\"></span></label>");
            client.println("<div class=\"led-state\">LED is <span id=\"state-text\" class=\"" + String(ledState ? "on" : "off") + "\">" + String(ledState ? "ON" : "OFF") + "</span></div>");
            client.println("</div>");
            
            client.println("<script>");
            client.println("function toggleLED(el) {");
            client.println("  var state = el.checked ? 'H' : 'L';");
            client.println("  var text = document.getElementById('state-text');");
            client.println("  text.innerHTML = el.checked ? 'ON' : 'OFF';");
            client.println("  text.className = el.checked ? 'on' : 'off';");
            client.println("  fetch('/' + state).then(response => { if(!response.ok) alert('Update Failed'); });");
            client.println("}");
            client.println("</script>");
            client.println("</body></html>");
            client.println();
            break;
          } else {
            currentLine = "";
          }
        } else if (c != '\r') {
          currentLine += c;
        }
      }
    }
    header = "";
    client.stop();
  }
}
