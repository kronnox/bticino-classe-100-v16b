# ESP32 SCS Bus Sniffer + Injector

Live-capture or inject OpenWebNet frames on the Bticino Classe 100 V16B SCS bus without dumping firmware.

## Why This Exists

The SAMD20 SWD port is locked (NVM security bit), so firmware extraction is impossible. Instead, we tap the UART lines between the bus interface and the MCU to:
- **Sniff** real OpenWebNet traffic when other SCS devices are present
- **Inject** fake frames to trigger Classe 100 responses when no other devices exist

## Hardware Requirements

- ESP32 DevKit v1 / NodeMCU-32S / WROOM-32 (any board with UART2 exposed)
- 1× 460Ω resistor (or 160Ω — limits current when driving the bus line)
- 2× 10kΩ resistors (to fake N configurators on the Classe 100)
- Jumper wires matching test-pad colors (yellow + orange)
- USB cable for ESP32 power + serial monitor

## Wiring

| ESP32 Pin | Wire | Resistor | Destination | Function |
|-----------|------|----------|-------------|----------|
| **GPIO 16** (RX2) | Orange | **None** | SAMD20 Pin 7 (PA06) | **Listen** to MCU Tx |
| **GPIO 17** (TX2) | Yellow | **460Ω series** | SAMD20 Pin 9 (PA08) | **Drive** MCU Rx |
| **GND** | Black | — | Classe 100 DGND | Common ground |

**Safety:**
- Do **not** connect 3.3V or 5V between the ESP32 and the Classe 100.
- The ESP32 is powered from USB; only signal + ground are shared.
- The 460Ω resistor on TX2 protects both the ESP32 and the W16 transistor when both try to drive the line.

## Configurator Setup

The Classe 100 requires **N configurators** (bus address) before it will participate in bus traffic.

**Quick fake:** Insert a **10kΩ resistor** into each **N** socket on the rear panel (N1 + N2). This creates a valid 2-digit address without buying official Bticino configurators.

If you do not populate N configurators, the unit may:
- Emit audible error beeps (`**-*-*-*` or `..-*-*-*` patterns)
- Refuse to send or receive any UART data
- Show a blank or uninitialized screen

## Flashing

1. Open `esp32_scs_sniffer.ino` in Arduino IDE.
2. Uncomment **one** mode at the top of the file:
   - `#define MODE_SNIFFER` — passive listen (use when another SCS device generates traffic)
   - `#define MODE_INJECTOR` — send fake frames + capture responses (use when alone on the bench)
3. Select your board (e.g., "ESP32 Dev Module").
4. Upload.
5. Open Serial Monitor at **115200 baud**.

## Modes

### Sniffer Mode

Use this when you have an **outdoor station** or second indoor unit on the same 24V bus.

The ESP32 prints every byte it hears:

```
<START> 38 <HASH> 31 23 35 23 34 <START> 31 30 <HASH> <HASH>
```

Decodes to: `*8*1#5#4*10##` (camera on / incoming external call).

### Injector Mode

Use this when you only have **one Classe 100** and no outdoor station.

The ESP32 sends a fake "incoming call" frame every 5 seconds:

```
--> TX: *8*1#1#4#21*10##
<-- RX: ...
```

If the Classe 100 accepts the frame, it will:
- Turn on the LCD backlight
- Show "CALLING" or a similar screen
- Possibly play a ringtone
- Send an acknowledgment back (captured on orange wire)

## Expected Behavior

| Scenario | Result |
|----------|--------|
| Sniffer, bus has traffic | Hex + ASCII frames printed continuously |
| Sniffer, bus idle | Silence (idle line is high, no bytes) |
| Injector, N configurators missing | ESP32 sends, but Classe 100 ignores — no RX |
| Injector, N configurators present | ESP32 sends, Classe 100 responds — RX printed |

## Triggering Real Traffic (Sniffer Mode)

With a full SCS system:

| Action | Expected Frame |
|--------|---------------|
| Press outdoor call button | `*8*1#...` incoming call |
| Press door-release | `*8*19*...` door open command |
| Toggle DIP switch | Possible status broadcast |

## Known OpenWebNet Commands

See `docs/SCS_BUS.md` for a reference table of decoded frames.

## Troubleshooting

| Problem | Cause | Fix |
|---------|-------|-----|
| No bytes at all | Wrong pin (Tx/Rx swapped) | Swap orange and yellow |
| No bytes at all | No N configurators | Insert 10kΩ resistors in N1 + N2 |
| No bytes at all | Unit not powered | Check 24V supply and LCD |
| Garbled output | Baud rate mismatch | Verify 9600 8N1 |
| Garbled output | Floating pin | Check GND connection |
| ESP32 resets | Short circuit | Check 460Ω resistor is inline on yellow |

## References

- [Michael Stapelberg — SCS Bus Decoding](https://michael.stapelberg.ch/posts/2020-09-28-nuki-scs-bticino-decoding/)
- [Michael Stapelberg — SCS Processing Microcontroller](https://michael.stapelberg.ch/posts/2020-11-30-scs-processing-microcontroller/)
- [Bticino Classe 300X Commands (GitHub)](https://github.com/fquinto/bticinoClasse300x)
- [Bus SCS (Wikipedia)](https://en.wikipedia.org/wiki/Bus_SCS)
