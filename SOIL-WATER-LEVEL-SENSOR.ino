#include <WiFi.h>
#include <WebServer.h>

// WiFi Credentials
const char* ssid = "MECH";
const char* password = "123456789";

// Hardware Pins
const int waterSensorPin = 34;

const int buzzer = 27;

// Water Thresholds
const int DRY_THRESHOLD = 1500;
const int WET_THRESHOLD = 3500;

WebServer server(80);

void setup() {
  Serial.begin(115200);
  

  pinMode(buzzer, OUTPUT);
  
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(500);
  Serial.println("Connected! IP: " + WiFi.localIP().toString());

  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.begin();
}

void loop() {
  server.handleClient();
  
  int waterLevel = analogRead(waterSensorPin);
  bool waterLow = (waterLevel < DRY_THRESHOLD);
  
  if (waterLow) {
    
    tone(buzzer, 2000, 500);
  } else {

    noTone(buzzer);
  }
  
  delay(1000);
}

void handleRoot() {
  String html = R"rawliteral(
  <!DOCTYPE html>
  <html>
  <head>
    <title> Soil Water Level Monitor</title>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <style>
      body { font-family: Arial; max-width: 600px; margin: 0 auto; padding: 20px; text-align: center; }
      .status-box { padding: 20px; border-radius: 10px; margin: 20px 0; font-size: 24px; font-weight: bold; }
      .dry { background-color: #ffcccc; color: #cc0000; }
      .wet { background-color: #ccffcc; color: #006600; }
      .value { font-size: 48px; margin: 20px 0; }
    </style>
    <script>
      function updateData() {
        fetch('/data')
          .then(response => response.json())
          .then(data => {
            document.getElementById("value").textContent = data.level;
            document.getElementById("status").textContent = data.status;
            document.getElementById("status").className = "status-box " + (data.low ? "dry" : "wet");
            setTimeout(updateData, 1000);
          });
      }
      window.onload = updateData;
    </script>
  </head>
  <body>
    <h1>🌊 Water Level Monitor</h1>
    <div class="value"><span id="value">--</span></div>
    <div id="status" class="status-box">Loading...</div>
    <p>Connected to: )rawliteral";
  html += WiFi.localIP().toString();
  html += R"rawliteral(</p>
  </body>
  </html>
  )rawliteral";
  
  server.send(200, "text/html", html);
}

void handleData() {
  int waterLevel = analogRead(waterSensorPin);
  bool waterLow = (waterLevel < DRY_THRESHOLD);
  
  String json = "{";
  json += "\"level\":" + String(waterLevel);
  json += ",\"low\":" + String(waterLow ? "true" : "false");
  json += ",\"status\":\"";
  json += waterLow ? "LOW WATER - NEED REFILL!" : "Water Level OK";
  json += "\"}";
  
  server.send(200, "application/json", json);
}

