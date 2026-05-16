# ESP32 SCS Bus Sniffer

Live-capture OpenWebNet frames from the Bticino Classe 100 V16B without dumping firmware.

## Why This Exists

The SAMD20 SWD port is locked (NVM security bit), so firmware extraction is impossible. Instead, we tap the UART lines between the bus interface and the MCU to decode the protocol in real time.

## Hardware Requirements

- ESP32 DevKit v1 / NodeMCU-32S / WROOM-32 (any board with UART2 exposed)
- 2 jumper wires (yellow + orange, matching test-pad colors)
- USB cable for ESP32 power + serial monitor

## Wiring

| ESP32 Pin | Wire Color | Destination | Function |
|-----------|-----------|-------------|----------|
| **GPIO 16** | Yellow | SAMD20 Pin 9 (PA08) | **Rx** — bus → MCU (start here) |
| **GPIO 17** | Orange | SAMD20 Pin 7 (PA06) | **Tx** — MCU → bus (optional) |
| **GND** | Black | Classe 100 DGND | Common ground |

**Do not connect 3.3V or 5V between the ESP32 and the Classe 100.** The ESP32 is powered from USB; only signal + ground are shared.

## Flashing

1. Open `esp32_scs_sniffer.ino` in Arduino IDE.
2. Select your board (e.g., "ESP32 Dev Module").
3. Upload.
4. Open Serial Monitor at **115200 baud**.

## Triggering Traffic

With the Classe 100 powered normally (24V SCS bus), generate events:

- Press the **outdoor station call button** → incoming call frame
- Press **door-release** on the Classe 100 → outgoing open command
- Toggle **DIP switch** → possible status broadcast

## Expected Output

```
<START> 38 <HASH> 31 23 35 23 34 <START> 31 30 <HASH> <HASH>
```

Decodes to: `*8*1#5#4*10##` (camera on / incoming external call).

## Known OpenWebNet Commands

See `docs/SCS_BUS.md` for a reference table of decoded frames.

## References

- [Michael Stapelberg — SCS Bus Decoding](https://michael.stapelberg.ch/posts/2020-09-28-nuki-scs-bticino-decoding/)
- [Bticino Classe 300X Commands](https://github.com/fquinto/bticinoClasse300x)
