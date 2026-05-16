// SCS Bus Sniffer — Bticino Classe 100 V16B
// ESP32 reads 9600 baud UART from SAMD20 PA08 (SERCOM0 RX)
//
// Wiring:
//   ESP32 GPIO 16 (UART2 RX) -> Yellow wire -> SAMD20 Pin 9 (PA08, Rx from bus)
//   ESP32 GPIO 17 (UART2 TX) -> Orange wire -> SAMD20 Pin 7 (PA06, Tx to bus) [optional]
//   ESP32 GND                -> DGND (Classe 100)
//
// Trigger traffic by pressing doorbell or door-release buttons.

#define BUS_RX 16   // UART2 RX on ESP32 DevKit v1 / WROOM-32
#define BUS_TX 17   // UART2 TX (not used for sniffing, required for init)

void setup() {
  Serial.begin(115200);
  while (!Serial) { ; }

  Serial.println("SCS Bus Sniffer starting...");
  Serial.println("Waiting for OpenWebNet frames...");

  // UART2: 9600 baud, 8 data bits, no parity, 1 stop bit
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
