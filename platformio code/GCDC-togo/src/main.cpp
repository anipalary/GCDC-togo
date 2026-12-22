#include <WiFi.h>
#include <WebServer.h>

// =========================
// Wi-Fi
// =========================

const char* ssid = "ani_bedroom";
const char* password = "anyanya_";

IPAddress local_IP(192, 168, 188, 51);
IPAddress gateway(192, 168, 188, 1);
IPAddress subnet(255, 255, 255, 0);


// =========================
// Web server
// =========================

WebServer server(80);


// =========================
// GPIO
// =========================

const int gpioPin = 1;
const int buttonPin = 5;
const int fakeGndPin = 7;

bool relayState = false;


// =========================
// Timer
// =========================

unsigned long offTime = 0;
bool timerActive = false;


// =========================
// Button debounce
// =========================

bool lastButtonState = LOW;
unsigned long lastPressTime = 0;
const unsigned long debounceDelay = 50;


// =========================
// Wi-Fi reconnect
// =========================

unsigned long lastReconnectAttempt = 0;


// =========================
// Relay ON
// =========================

void handleOn() {
  timerActive = false;

  relayState = true;
  digitalWrite(gpioPin, HIGH);

  server.send(200, "text/plain", "ON");
}


// =========================
// Relay OFF
// =========================

void handleOff() {
  timerActive = false;

  relayState = false;
  digitalWrite(gpioPin, LOW);

  server.send(200, "text/plain", "OFF");
}


// =========================
// OFF timeout
// =========================

void handleOffTimeout() {

  if (server.hasArg("time")) {

    unsigned long seconds = server.arg("time").toInt();

    if (seconds > 0) {

      offTime = millis() + (seconds * 1000UL);
      timerActive = true;

      server.send(
        200,
        "text/plain",
        "Timer set: " + String(seconds) + " sec"
      );

      return;
    }
  }

  server.send(400, "text/plain", "Invalid time");
}


// =========================
// Status
// =========================

void handleStatus() {

  unsigned long remaining = 0;

  if (timerActive) {

    unsigned long now = millis();

    if ((long)(offTime - now) > 0) {
      remaining = (offTime - now) / 1000;
    }
    else {
      remaining = 0;
    }
  }

  String json = "{";

  json += "\"state\":\"";
  json += relayState ? "ON" : "OFF";
  json += "\",";

  json += "\"timerActive\":";
  json += timerActive ? "true" : "false";
  json += ",";

  json += "\"remaining\":";
  json += String(remaining);

  json += "}";

  server.send(200, "application/json", json);
}


// =========================
// Setup
// =========================

void setup() {

  Serial.begin(115200);


  // Relay
  pinMode(gpioPin, OUTPUT_OPEN_DRAIN);
  pinMode(fakeGndPin, OUTPUT);
  digitalWrite(fakeGndPin, LOW);
  

  relayState = false;
  digitalWrite(gpioPin, LOW);


  // NC button:
  // not pressed = LOW
  // pressed = HIGH
  pinMode(buttonPin, INPUT_PULLUP);


  // Static IP
  if (!WiFi.config(local_IP, gateway, subnet)) {
    Serial.println("Failed to configure Static IP");
  }


  // Wi-Fi
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.persistent(true);

  WiFi.begin(ssid, password);


  Serial.print("Connecting");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("Connected!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());


  // HTTP routes
  server.on("/relay-on", HTTP_GET, handleOn);
  server.on("/relay-off", HTTP_GET, handleOff);
  server.on("/off-timeout", HTTP_GET, handleOffTimeout);
  server.on("/status", HTTP_GET, handleStatus);


  server.begin();

  Serial.println("HTTP server started");
}


// =========================
// Loop
// =========================

void loop() {

  server.handleClient();


  // =========================
  // Wi-Fi reconnect
  // =========================

  if (WiFi.status() != WL_CONNECTED) {

    unsigned long now = millis();

    if (now - lastReconnectAttempt > 5000) {

      lastReconnectAttempt = now;

      Serial.println("WiFi lost, reconnecting...");

      WiFi.disconnect();
      WiFi.begin(ssid, password);
    }
  }


  // =========================
  // Button
  // =========================

  bool currentState = digitalRead(buttonPin);

  // NC button:
  // LOW -> HIGH = button pressed
  if (currentState == HIGH && lastButtonState == LOW) {

    if (millis() - lastPressTime > debounceDelay) {

      lastPressTime = millis();

      relayState = !relayState;

      digitalWrite(
        gpioPin,
        relayState ? HIGH : LOW
      );

      // Manual button press cancels timer
      timerActive = false;

      Serial.println("Button pressed -> toggle relay");
    }
  }

  lastButtonState = currentState;


  // =========================
  // OFF timer
  // =========================

  if (timerActive &&
      (long)(millis() - offTime) >= 0) {

    relayState = false;

    digitalWrite(gpioPin, LOW);

    timerActive = false;

    Serial.println("Timer expired -> GPIO LOW");
  }
}