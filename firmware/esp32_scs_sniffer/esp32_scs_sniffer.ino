// SCS Bus Sniffer + Injector — Bticino Classe 100 V16B
// ESP32 captures and/or injects 9600 baud OpenWebNet frames on the SCS bus.
//
// The SAMD20 SWD port is locked, so we use live bus sniffing/injection instead.
//
// === WIRING ===
//   ESP32 GPIO 16 (RX2) --+--> Orange wire (no resistor) --> SAMD20 Pin 7 (PA06, Tx to bus)
//                         |
//   ESP32 GPIO 17 (TX2) --+--> Yellow wire + 460Ω resistor --> SAMD20 Pin 9 (PA08, Rx from bus)
//                         |
//   ESP32 GND             ----> DGND (Classe 100)
//
//   DO NOT connect 3.3V or 5V between the boards.
//   The ESP32 is powered from USB; only signal + ground are shared.
//
// === CONFIGURATORS ===
//   The Classe 100 requires N configurators to have a valid bus address.
//   Populate N1 and N2 with 10kΩ resistors in the rear sockets before testing.
//
// === MODES ===
//   Uncomment the mode you want below. Only one mode at a time.

#define MODE_SNIFFER   // Passive listen only (orange wire, GPIO 16)
// #define MODE_INJECTOR  // Send fake frames + capture responses (both wires)

#define BUS_RX 16   // UART2 RX on ESP32 — listens to SAMD20 Tx (orange)
#define BUS_TX 17   // UART2 TX on ESP32 — drives SAMD20 Rx (yellow + 460Ω)

// ---------------------------------------------------------------------------
// MODE: SNIFFER
// Use this when another SCS device is on the bus generating real traffic.
// ---------------------------------------------------------------------------
#ifdef MODE_SNIFFER

void setup() {
  Serial.begin(115200);
  while (!Serial) { ; }

  Serial.println("SCS Bus Sniffer starting...");
  Serial.println("Waiting for OpenWebNet frames...");

  Serial2.begin(9600, SERIAL_8N1, BUS_RX, BUS_TX);
}

void loop() {
  while (Serial2.available()) {
    uint8_t b = Serial2.read();

    // Print hex
    if (b < 0x10) Serial.print("0");
    Serial.print(b, HEX);
    Serial.print(" ");

    // Print ASCII if printable
    if (b >= 0x20 && b < 0x7F) {
      Serial.write(b);
    } else {
      Serial.print(".");
    }

    // Newline on frame delimiters for readability
    if (b == 0x2A) {      // '*'
      Serial.println();
      Serial.print("<START> ");
    }
    if (b == 0x23) {      // '#'
      Serial.print("<HASH> ");
    }
  }
}

#endif

// ---------------------------------------------------------------------------
// MODE: INJECTOR
// Use this when no other SCS device is present.
// Sends fake OpenWebNet frames to trigger Classe 100 responses.
// ---------------------------------------------------------------------------
#ifdef MODE_INJECTOR

void setup() {
  Serial.begin(115200);
  while (!Serial);

  Serial.println("SCS Bus Injector + Sniffer");
  Serial.println("Sending fake incoming call frames every 5 seconds...");

  Serial2.begin(9600, SERIAL_8N1, BUS_RX, BUS_TX);
}

void loop() {
  // Fake "incoming external call" frame
  // *8*1#1#4#21*10## — typical call from outdoor panel
  const char* fakeCall = "*8*1#1#4#21*10##";

  Serial.println();
  Serial.print("--> TX: ");
  Serial.println(fakeCall);
  Serial2.print(fakeCall);

  // Listen for Classe 100 response for 2 seconds
  unsigned long start = millis();
  bool gotData = false;
  while (millis() - start < 2000) {
    while (Serial2.available()) {
      if (!gotData) {
        gotData = true;
        Serial.print("<-- RX: ");
      }
      uint8_t b = Serial2.read();
      if (b < 0x10) Serial.print("0");
      Serial.print(b, HEX);
      Serial.print(" ");
      if (b >= 0x20 && b < 0x7F) Serial.write(b);
      else Serial.print(".");
    }
  }
  if (gotData) Serial.println();
  else Serial.println("(no response)");

  delay(5000);
}

#endif
