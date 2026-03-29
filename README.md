# Arduino Cable Continuity Tester

Generic N-wire cable continuity tester built with Arduino. Tests each wire for continuity and detects shorts between wires.

Originally designed for testing 3-wire servo cables, but configurable for any wire count.

## Features

- Configurable wire count (`NUM_WIRES`)
- Continuity check for each wire
- Short circuit detection between all wire pairs
- Button-triggered test with debounce
- Green/Red LED for pass/fail indication
- Detailed results via Serial Monitor

## How It Works

```
Connector A (TX)          Cable           Connector B (RX)
  Pin 2  ──────────────── Wire 1 ────────────── Pin 7
  Pin 3  ──────────────── Wire 2 ────────────── Pin 8
  Pin 4  ──────────────── Wire 3 ────────────── Pin 9
```

1. Each TX pin is driven HIGH one at a time
2. The corresponding RX pin should read HIGH → **continuity OK**
3. All other RX pins should read LOW → **no short**
4. If any check fails, the cable is flagged as defective

## Wiring

### Cable Connectors

| Signal | TX Pin (Connector A) | RX Pin (Connector B) |
|--------|---------------------|---------------------|
| Wire 1 | D2 | D7 |
| Wire 2 | D3 | D8 |
| Wire 3 | D4 | D9 |

Add more rows and update `NUM_WIRES`, `TX_PINS[]`, `RX_PINS[]` for more wires.

### RX Pull-Down Resistors

Each RX pin needs a **10kΩ pull-down resistor** to GND. This ensures the pin reads LOW when there is no connection.

```
RX Pin ──┬── to connector
         │
        10kΩ
         │
        GND
```

### UI Components

| Component | Pin | Notes |
|-----------|-----|-------|
| Test Button | D12 | Momentary push button to GND (uses internal pull-up) |
| Green LED | D10 | With 220Ω resistor to GND |
| Red LED | D11 | With 220Ω resistor to GND |

### Full Schematic

```mermaid
graph LR
    subgraph Arduino Uno
        D2[D2 - TX1]
        D3[D3 - TX2]
        D4[D4 - TX3]
        D7[D7 - RX1]
        D8[D8 - RX2]
        D9[D9 - RX3]
        D10[D10]
        D11[D11]
        D12[D12]
    end

    subgraph Connector A
        A1[Pin 1]
        A2[Pin 2]
        A3[Pin 3]
    end

    subgraph Cable Under Test
        W1[Wire 1]
        W2[Wire 2]
        W3[Wire 3]
    end

    subgraph Connector B
        B1[Pin 1]
        B2[Pin 2]
        B3[Pin 3]
    end

    D2 --> A1
    D3 --> A2
    D4 --> A3

    A1 -.- W1 -.- B1
    A2 -.- W2 -.- B2
    A3 -.- W3 -.- B3

    B1 --> D7
    B2 --> D8
    B3 --> D9

    D7 --- R1[10kΩ] --- GND1[GND]
    D8 --- R2[10kΩ] --- GND1
    D9 --- R3[10kΩ] --- GND1

    D10 --- R4[220Ω] --- LED_G[🟢 Green LED] --- GND2[GND]
    D11 --- R5[220Ω] --- LED_R[🔴 Red LED] --- GND2
    D12 --- BTN[Button] --- GND2
```

## Configuration

Edit the top of `cable-tester.ino`:

```cpp
// Number of wires
const int NUM_WIRES = 3;

// TX pins (output side - Connector A)
const int TX_PINS[NUM_WIRES] = { 2, 3, 4 };

// RX pins (input side - Connector B)
const int RX_PINS[NUM_WIRES] = { 7, 8, 9 };
```

### Example: 5-wire cable

```cpp
const int NUM_WIRES = 5;
const int TX_PINS[NUM_WIRES] = { 2, 3, 4, 5, 6 };
const int RX_PINS[NUM_WIRES] = { 7, 8, 9, A0, A1 };
```

## Serial Output Example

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

### Failure example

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

## Parts List

- Arduino Uno (or compatible)
- 2x cable connectors (matching your cable)
- 3x 10kΩ resistors (pull-down for RX pins)
- 2x 220Ω resistors (for LEDs)
- 1x Green LED
- 1x Red LED
- 1x Momentary push button
- Breadboard or perfboard
- Hookup wire

## License

MIT
