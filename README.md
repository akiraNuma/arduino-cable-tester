**[日本語版](README.ja.md)**

# Arduino Cable Continuity Tester

A generic cable continuity tester built with Arduino Uno.
Automatically checks each wire for continuity and detects shorts between wires.

![Cable Tester Overview](images/cable-tester-overview.jpg)

---

## What It Does

- Test 1 to 5 wire cables (just change one constant)
- **Continuity check** for each wire (is it broken?)
- **Short detection** across all wire pairs (are two wires touching?)
- Press a button to start the test
- LED shows the result (pass: **steady on for 3s** / fail: **blinks 6 times**)
- Detailed log via Serial Monitor

---

## Changing the Wire Count

Change **`NUM_WIRES`** at the top of `cable-tester.ino` — that's it.
All pin mappings are pre-defined for up to 5 wires, so no other changes are needed.

```cpp
// Default: 3-wire cable (e.g. servo cable)
const int NUM_WIRES = 3;

// Testing a 5-wire cable? Just change it to 5
const int NUM_WIRES = 5;
```

---

## Pin Assignments

### Cable Connections (all 5 pre-defined)

| Wire | TX Pin (Connector A) | RX Pin (Connector B) |
|------|---------------------|---------------------|
| Wire 1 | D2 | D7 |
| Wire 2 | D3 | D8 |
| Wire 3 | D4 | D9 |
| Wire 4 | D5 | A0 |
| Wire 5 | D6 | A1 |

If `NUM_WIRES = 3`, only Wire 1–3 are used. Wire 4 and 5 pins are ignored.

> A0 and A1 can be used as digital inputs on Arduino Uno.

### UI

| Component | Pin | Connection |
|-----------|-----|------------|
| Test Button | D12 | Other leg to GND (uses internal pull-up) |
| LED | D10 | Via 220Ω resistor to GND |

---

## How It Works

```
Connector A (TX)          Cable           Connector B (RX)
  D2  ──────────────────── Wire 1 ────────────── D7
  D3  ──────────────────── Wire 2 ────────────── D8
  D4  ──────────────────── Wire 3 ────────────── D9
  D5  ──────────────────── Wire 4 ────────────── A0
  D6  ──────────────────── Wire 5 ────────────── A1
```

1. Each TX pin is driven **HIGH one at a time**
2. The corresponding RX pin should read HIGH → **continuity OK**
3. All other RX pins should read LOW → **no short**
4. If any check fails → **cable defective**

---

## Wiring Notes

### RX Pull-Down Resistors

Each RX pin in use needs a **10kΩ pull-down resistor** to GND.
This ensures the pin reads LOW when there is no connection.

```
RX Pin ──┬── to connector
         │
        10kΩ
         │
        GND
```

> Example: 3-wire test → resistors on D7, D8, D9. 5-wire test → also on A0, A1.

---

## Schematic

```mermaid
graph LR
    subgraph Arduino Uno
        D2[D2 - TX1]
        D3[D3 - TX2]
        D4[D4 - TX3]
        D5[D5 - TX4]
        D6[D6 - TX5]
        D7[D7 - RX1]
        D8[D8 - RX2]
        D9[D9 - RX3]
        DA0[A0 - RX4]
        DA1[A1 - RX5]
        D10[D10]
        D12[D12]
    end

    subgraph Connector A
        A1[Pin 1]
        A2[Pin 2]
        A3[Pin 3]
        A4[Pin 4]
        A5[Pin 5]
    end

    subgraph Cable Under Test
        W1[Wire 1]
        W2[Wire 2]
        W3[Wire 3]
        W4[Wire 4]
        W5[Wire 5]
    end

    subgraph Connector B
        B1[Pin 1]
        B2[Pin 2]
        B3[Pin 3]
        B4[Pin 4]
        B5[Pin 5]
    end

    D2 --> A1
    D3 --> A2
    D4 --> A3
    D5 --> A4
    D6 --> A5

    A1 -.- W1 -.- B1
    A2 -.- W2 -.- B2
    A3 -.- W3 -.- B3
    A4 -.- W4 -.- B4
    A5 -.- W5 -.- B5

    B1 --> D7
    B2 --> D8
    B3 --> D9
    B4 --> DA0
    B5 --> DA1

    D7 --- R1[10kΩ] --- GND1[GND]
    D8 --- R2[10kΩ] --- GND1
    D9 --- R3[10kΩ] --- GND1
    DA0 --- R4[10kΩ] --- GND1
    DA1 --- R5[10kΩ] --- GND1

    D10 --- R6[220Ω] --- LED[LED] --- GND2[GND]
    D12 --- BTN[Button] --- GND2
```

---

## Serial Output Examples

### Pass (3-wire)

```
========================================
  Arduino Cable Continuity Tester
  Configured for 3-wire cable
========================================
Press button to start test.

----------------------------------------
Starting cable test...

  Wire 1: OK (continuity)
  Wire 2: OK (continuity)
  Wire 3: OK (continuity)

  >>> PASS: All wires OK, no shorts <<<
----------------------------------------
```

### Fail

```
----------------------------------------
Starting cable test...

  Wire 1: OK (continuity)
  Wire 2: FAIL (open / no continuity)
  Wire 3: OK (continuity)
  SHORT detected: wire 3 <-> wire 2

  >>> FAIL: 1 open, 1 short(s) <<<
----------------------------------------
```

---

## Parts List

| Part | Qty | Notes |
|------|-----|-------|
| Arduino Uno (or compatible) | 1 | |
| Cable connectors | 2 | Matching your cable |
| 10kΩ resistors | `NUM_WIRES` | RX pull-down |
| 220Ω resistor | 1 | For LED |
| LED | 1 | Any color |
| Momentary push button | 1 | |
| Breadboard or perfboard | 1 | |
| Hookup wire | as needed | |

---

## License

MIT
