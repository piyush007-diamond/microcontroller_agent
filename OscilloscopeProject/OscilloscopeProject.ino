#include <WiFi.h>

const char* ssid = "Redmi Note 13 5G";
const char* password = "password";

WiFiServer server(80);

const int chargePin = 27;     
const int measurePin = 34;    
const int interval = 2000;    
unsigned long lastToggle = 0;
bool isCharging = true;

void setup() {
  Serial.begin(115200);
  pinMode(chargePin, OUTPUT);
  
  digitalWrite(chargePin, HIGH);
  isCharging = true;
  lastToggle = millis();
  
  analogReadResolution(12); 
  analogSetAttenuation(ADC_11db); 

  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected.");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
  server.begin();
}

void loop() {
  unsigned long now = millis();
  
  if (now - lastToggle >= interval) {
    isCharging = !isCharging;
    digitalWrite(chargePin, isCharging ? HIGH : LOW);
    lastToggle = now;
  }

  WiFiClient client = server.available();
  if (client) {
    String currentLine = "";
    while (client.connected()) {
      if (client.available()) {
        char c = client.read();
        if (c == '\n') {
          if (currentLine.length() == 0) {
            // Send HTML
            client.println("HTTP/1.1 200 OK");
            client.println("Content-type:text/html");
            client.println("Connection: close");
            client.println();
            
            client.println("<!DOCTYPE html><html>");
            client.println("<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">");
            client.println("<title>AI NanoScope</title>");
            client.println("<script src=\"https://cdn.jsdelivr.net/npm/chart.js\"></script>");
            client.println("<style>");
            client.println("body { font-family: 'Inter', sans-serif; background: #0f172a; color: #f8fafc; margin: 0; display: flex; flex-direction: column; align-items: center; justify-content: center; min-height: 100vh; }");
            client.println(".glass { background: rgba(30, 41, 59, 0.7); backdrop-filter: blur(12px); border: 1px solid rgba(255,255,255,0.1); border-radius: 24px; padding: 2rem; box-shadow: 0 25px 50px -12px rgba(0,0,0,0.5); width: 90%; max-width: 800px; }");
            client.println("h1 { font-size: 2rem; margin-bottom: 0.5rem; background: linear-gradient(to right, #38bdf8, #818cf8); -webkit-background-clip: text; -webkit-text-fill-color: transparent; }");
            client.println(".status { color: #94a3b8; margin-bottom: 2rem; font-size: 0.9rem; letter-spacing: 0.05em; text-transform: uppercase; }");
            client.println("canvas { width: 100% !important; height: 400px !important; }");
            client.println("</style></head><body>");
            
            client.println("<div class=\"glass\">");
            client.println("<h1>AI NanoScope</h1>");
            client.println("<div class=\"status\" id=\"stat\">System Live | Sampling: 50Hz</div>");
            client.println("<canvas id=\"oscope\"></canvas>");
            client.println("</div>");

            client.println("<script>");
            client.println("const ctx = document.getElementById('oscope').getContext('2d');");
            client.println("const chart = new Chart(ctx, { type: 'line', data: { labels: [], datasets: [");
            client.println("{ label: 'Target (V)', borderColor: '#38bdf8', data: [], borderDash: [5,5], fill: false, tension: 0.1 },");
            client.println("{ label: 'Capacitor Voltage (V)', borderColor: '#f43f5e', data: [], backgroundColor: 'rgba(244, 63, 94, 0.1)', fill: true, tension: 0.4 }");
            client.println("] }, options: { animation: false, responsive: true, scales: { y: { min: -0.5, max: 4, grid: { color: 'rgba(255,255,255,0.05)' } }, x: { display: false } }, plugins: { legend: { labels: { color: '#f8fafc' } } } } });");
            
            client.println("async function update() {");
            client.println("  try {");
            client.println("    const res = await fetch('/data');");
            client.println("    const d = await res.json();");
            client.println("    chart.data.labels.push('');");
            client.println("    chart.data.datasets[0].data.push(d.t);");
            client.println("    chart.data.datasets[1].data.push(d.v);");
            client.println("    if (chart.data.labels.length > 50) { chart.data.labels.shift(); chart.data.datasets[0].data.shift(); chart.data.datasets[1].data.shift(); }");
            client.println("    chart.update();");
            client.println("  } catch(e) {}");
            client.println("  setTimeout(update, 50);");
            client.println("}");
            client.println("update();");
            client.println("</script></body></html>");
            break;
          } else if (currentLine.startsWith("GET /data")) {
            // Send JSON Data
            client.println("HTTP/1.1 200 OK");
            client.println("Content-type:application/json");
            client.println("Connection: close");
            client.println();
            int raw = analogRead(measurePin);
            float v = (raw * 3.3) / 4095.0;
            client.print("{\"t\":");
            client.print(isCharging ? 3.3 : 0.0);
            client.print(",\"v\":");
            client.print(v);
            client.println("}");
            break;
          }
          currentLine = "";
        } else if (c != '\r') {
          currentLine += c;
        }
      }
    }
    client.stop();
  }
}
