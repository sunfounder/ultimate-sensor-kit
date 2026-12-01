/*************************************************************
   ESPC2-01 Wi-Fi check - no Blynk, no libraries, just AT commands.

   Bluetooth works but Blynk does not? Run this sketch first: it
   shows whether the MODULE can join your Wi-Fi.

   1. Put your Wi-Fi name and password in the two lines below.
   2. Upload, open the Serial Monitor at 115200, press RESET.

   Reading the result:
     WIFI GOT IP          the module joined the network - module and
                          power supply are fine, the problem is in the
                          Blynk sketch or the auth token.
     FAIL / no AP found   wrong name or password, or a 5 GHz network
                          (the ESPC2-01 only sees 2.4 GHz).
     ready / rst cause    THE MODULE REBOOTED while transmitting: the
                          power supply collapsed. Plug the 9V battery
                          (or a 6.5-12V supply) into the DC jack.
 *************************************************************/

// ---- your network ----
const char* SSID = "your_ssid";
const char* PASS = "your_password";

#define EspSerial Serial1      // module on D0/D1

void setup() {
  Serial.begin(115200);
  delay(1500);                 // R4 Minima: wait for the USB port to attach
  Serial.println();
  Serial.println("=== ESPC2-01 Wi-Fi check ===");

  EspSerial.begin(115200);
  delay(100);

  Serial.println("--- AT (is the module alive?) ---");
  Serial.print(at("AT", 2000, true));

  Serial.println("--- AT+GMR (firmware) ---");
  Serial.print(at("AT+GMR", 3000, true));

  Serial.println("--- AT+CWMODE? ---");
  Serial.print(at("AT+CWMODE?", 2000, true));

  Serial.print("--- AT+CWMODE=1 -> ");
  Serial.println(at("AT+CWMODE=1", 2000, false).indexOf("OK") >= 0 ? "OK" : "ERROR");

  Serial.println();
  Serial.println("--- AT+CWJAP ... joining, this takes up to 20 s ---");
  Serial.println("    (every line the module sends is printed below)");
  String cmd = String("AT+CWJAP=\"") + SSID + "\",\"" + PASS + "\"";
  String r = at(cmd.c_str(), 25000, true);

  Serial.println();
  if (r.indexOf("WIFI GOT IP") >= 0) {
    Serial.println("[OK] the module joined your Wi-Fi.");
    Serial.println("     Wi-Fi and power are fine - the problem is the Blynk sketch:");
    Serial.println("     auth token / template lines, or the Blynk account.");
  } else if (r.indexOf("FAIL") >= 0 || r.indexOf("no AP") >= 0) {
    Serial.println("[X] the module could not join.");
    Serial.println("    Check the name and password, and make sure the router runs");
    Serial.println("    2.4 GHz - the ESPC2-01 cannot see a 5 GHz network.");
  } else if (r.indexOf("ready") >= 0 || r.indexOf("rst cause") >= 0) {
    Serial.println("[X] THE MODULE REBOOTED while joining.");
    Serial.println("    That is a power problem: plug the 9V battery (or a 6.5-12V");
    Serial.println("    supply) into the DC jack of the R4 Minima. Wi-Fi needs far");
    Serial.println("    more current than Bluetooth, which is why BLE still works.");
  } else {
    Serial.println("[?] no clear answer - send the lines above to support.");
  }
}

void loop() {
}

// send one command; live=true echoes everything the module sends
String at(const char* cmd, unsigned long waitMs, bool live) {
  while (EspSerial.available()) EspSerial.read();
  EspSerial.print(cmd);
  EspSerial.print("\r\n");

  unsigned long t0 = millis();
  String r;
  while (millis() - t0 < waitMs) {
    while (EspSerial.available() && r.length() < 1024) {
      char c = (char)EspSerial.read();
      r += c;
      if (live) Serial.write(c);
    }
    if (r.indexOf("OK\r\n") >= 0 || r.indexOf("ERROR") >= 0) break;
  }
  while (EspSerial.available() && r.length() < 1024) r += (char)EspSerial.read();
  return r;
}
