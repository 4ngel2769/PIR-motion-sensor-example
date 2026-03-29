// Pins used:
// (from left to right on the back of the PIR sensor board)
// GND -> GND
// SIG -> GPIO16
// VCC -> 3.3V / 5V

#include <Arduino.h>
#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <AsyncTCP.h>
#include <HTTPClient.h>

#define WIFI_SSID "DIGI-TWJP"
#define WIFI_PASS "vfYswNUjpd"
#define NTFY_URL "https://ntfy.sh/_pune_ceva_aici_"
#define DISCORD_WEBHOOK "https://discord.com/api/webhooks/taktaka/taktaka"

const uint8_t PIR_PIN = 17;
volatile bool motionDetected = false;
bool sendNotification = false;

AsyncWebServer server(8000);
AsyncWebSocket ws("/ws");

const char* html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<title>PIR Motion Status</title>
</head>
<body>
<div id="status" style="width:100px; height:100px; background-color: grey;"></div>
<script>
var ws = new WebSocket('ws://' + window.location.host + '/ws');
ws.onmessage = function(event) {
  document.getElementById('status').style.backgroundColor = 'green';
  setTimeout(function() { document.getElementById('status').style.backgroundColor = 'grey'; }, 5000);
};
</script>
</body>
</html>
)rawliteral";

void sendNtfyNotification(String message) {
  HTTPClient http;
  http.begin(NTFY_URL);
  http.addHeader("Content-Type", "text/plain");
  int httpResponseCode = http.POST(message);
  http.end();
}

void sendDiscordNotification(String message) {
  HTTPClient http;
  http.begin(DISCORD_WEBHOOK);
  http.addHeader("Content-Type", "application/json");
  String payload = "{\"content\":\"" + message + "\"}";
  int httpResponseCode = http.POST(payload);
  http.end();
}

void IRAM_ATTR handleMotion() {
  motionDetected = true;
  sendNotification = true;
  ws.textAll("motion");
}

void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT);
  attachInterrupt(digitalPinToInterrupt(PIR_PIN), handleMotion, RISING);

  // Connect to WiFi
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("WiFi connected");
  Serial.println(WiFi.localIP());

  // WebSocket setup
  server.addHandler(&ws);

  // Serve the HTML page
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(200, "text/html", html);
  });

  server.begin();
  Serial.println("Web server started on port 8000");

  sendDiscordNotification("ESP32 PIR sensor started up successfully!");

  Serial.println("PIR warming up...");
  delay(30000); // warmup
  Serial.println("Ready for motion interrupts");
}

void loop() {
  if (motionDetected) {
    Serial.println("Motion detected (interrupt)!");
    motionDetected = false;
  }
  if (sendNotification) {
    sendNtfyNotification("Motion detected at PIR sensor!");
    sendDiscordNotification("Motion detected at PIR sensor!");
    sendNotification = false;
  }
  // Other tasks
  delay(50);
}
