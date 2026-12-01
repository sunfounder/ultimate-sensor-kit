/*************************************************************
   Blynk quick start for the ESPC2-01 module (ESP32-C2).

   Fill in the three lines below and your Wi-Fi name/password,
   upload, open the Serial Monitor at 115200 and press RESET.
 *************************************************************/

// From the Blynk device page: Device Info -> the three lines
#define BLYNK_TEMPLATE_ID   "TMPLxxxxxx"
#define BLYNK_TEMPLATE_NAME "Ultimate Sensor Kit"
#define BLYNK_AUTH_TOKEN    "YourAuthToken"

#define BLYNK_PRINT Serial

#include <ESP8266_Lib.h>
#include <BlynkSimpleShieldEsp8266.h>

char auth[] = BLYNK_AUTH_TOKEN;

// Your own Wi-Fi. 2.4 GHz only - the ESPC2-01 cannot see 5 GHz networks.
char ssid[] = "your_ssid";
char pass[] = "your_password";

#define EspSerial Serial1       // module on D0/D1
#define ESP8266_BAUD 115200

ESP8266 wifi(&EspSerial);

void setup() {
  Serial.begin(115200);
  delay(1500);                  // R4 Minima: wait for the USB port to attach
  Serial.println();
  Serial.println("=== ESPC2-01 Blynk quick start ===");

  EspSerial.begin(ESP8266_BAUD);
  delay(100);

  // 1) is the module answering at all?
  Serial.print("module test: ");
  String r = at("AT", 2000);
  if (r.indexOf("OK") < 0) {
    Serial.println("NO REPLY - check the 4 wires, the 9V battery and that IO9 floats");
    Serial.println("Upload 00-Blynk_check.ino to see the raw module replies.");
    return;
  }
  Serial.println("OK");

  // 2) module booted? wait for "ready" and switch echo off
  espModuleInit();

  // 3) placeholders left in the sketch?
  if (String(ssid) == "your_ssid" || String(auth) == "YourAuthToken") {
    Serial.println();
    Serial.println("[!] ssid / password / auth token are still the placeholders.");
    Serial.println("    Edit them, upload again.");
    return;
  }

  // 4) connect
  Serial.println("connecting to Blynk ...");
  Blynk.begin(auth, wifi, ssid, pass);
}

void loop() {
  Blynk.run();
}

// ---- helpers ----
void espModuleInit() {
  unsigned long t0 = millis();
  String buf;
  while (millis() - t0 < 5000) {
    while (EspSerial.available() && buf.length() < 512) {
      buf += (char)EspSerial.read();
      if (buf.indexOf("ready") >= 0) t0 = millis() - 5000;
    }
  }
  while (EspSerial.available()) EspSerial.read();
  EspSerial.print("ATE0\r\n");
  delay(300);
  while (EspSerial.available()) EspSerial.read();
}

String at(const char* cmd, unsigned long waitMs) {
  while (EspSerial.available()) EspSerial.read();
  EspSerial.print(cmd);
  EspSerial.print("\r\n");

  unsigned long t0 = millis();
  String r;
  while (millis() - t0 < waitMs) {
    while (EspSerial.available() && r.length() < 512) {
      r += (char)EspSerial.read();
    }
    if (r.indexOf("OK") >= 0 || r.indexOf("ERROR") >= 0) break;
  }
  return r;
}
