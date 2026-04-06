#include <Arduino.h>
#include <WiFi.h>
#include <Preferences.h>

#define RELAY_PIN D1

Preferences preferences;

// EDIT THESE for your WiFi
const char* SSID = "GavinAP";
const char* PASSWORD = "YDreams2021";

// Forward declarations
void connectWiFi();
bool checkInternet();

// Timers (ms)
unsigned long checkInterval = 60000;     // Internet check interval
unsigned long retryInterval = 10000;     // WiFi retry interval
unsigned long maxRetryDuration = 300000; // Max WiFi retry time
unsigned long relayOffDuration = 30000;  // Relay OFF duration
unsigned long waitAfterRelayOn = 600000; // Wait after relay ON

unsigned long lastCheckTime = 0;
unsigned long retryStartTime = 0;
bool retrying = false;
bool relayOff = false;

void setup() {
  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH); // Relay ON

  // Load optional settings overrides
  preferences.begin("relay", false);
  checkInterval = preferences.getULong("checkInt", checkInterval);
  retryInterval = preferences.getULong("retryInt", retryInterval);
  maxRetryDuration = preferences.getULong("maxRetry", maxRetryDuration);
  relayOffDuration = preferences.getULong("offDur", relayOffDuration);
  waitAfterRelayOn = preferences.getULong("onWait", waitAfterRelayOn);
  preferences.end();

  Serial.println("Relay4Router");
  Serial.printf("Check:%lu Retry:%lu Max:%lu Off:%lu OnWait:%lu\n", 
    checkInterval, retryInterval, maxRetryDuration, relayOffDuration, waitAfterRelayOn);
  
  connectWiFi();
}

void loop() {
  unsigned long now = millis();

  if (relayOff) {
    if (now - lastCheckTime >= relayOffDuration) {
      Serial.println("*** RELAY CYCLE ON ***");
      digitalWrite(RELAY_PIN, HIGH);
      lastCheckTime = now;
      relayOff = false;
      retrying = false;
      delay(waitAfterRelayOn);
    }
    return;
  }

  if (WiFi.status() != WL_CONNECTED) {
    if (!retrying) {
      retryStartTime = now;
      retrying = true;
    }
    if (now - retryStartTime < maxRetryDuration) {
      if (now - lastCheckTime >= retryInterval) {
        lastCheckTime = now;
        connectWiFi();
      }
    } else {
      Serial.println("*** MAX RETRY - RELAY OFF ***");
      digitalWrite(RELAY_PIN, LOW);
      relayOff = true;
      retrying = false;
      lastCheckTime = now;
    }
  } else {
    if (now - lastCheckTime >= checkInterval) {
      lastCheckTime = now;
      if (!checkInternet()) {
        Serial.println("*** NO INTERNET - WiFi RETRY ***");
        retrying = true;
        retryStartTime = now;
      } else {
        Serial.println("Internet OK");
      }
    }
  }
}

void connectWiFi() {
  WiFi.disconnect(true);
  WiFi.mode(WIFI_STA);
  Serial.print("Connect ");
  Serial.print(SSID);
  Serial.print(" ");
  WiFi.begin(SSID, PASSWORD);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts++ < 20) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("Connected IP: ");
    Serial.println(WiFi.localIP());
    Serial.print("RSSI: ");
    Serial.print(WiFi.RSSI());
    Serial.println(" dBm");
    retrying = false;
  } else {
    Serial.println("WiFi FAILED - will retry");
  }
}

bool checkInternet() {
  WiFiClient client;
  client.setTimeout(3000);
  Serial.print("DNS test ... ");
  if (client.connect("google.com", 80)) {
    Serial.println("PASS");
    client.stop();
    return true;
  }
  Serial.println("FAIL");
  return false;
}

