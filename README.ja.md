**[English version](README.md)**

# Arduino ケーブル導通テスター

Arduino Uno で作る汎用ケーブル導通テスター。
各ワイヤの導通確認と、ワイヤ間のショート検出を自動で行います。

![ケーブルテスター全体像](images/cable-tester-overview.jpg)

---

## できること

- 1〜5線のケーブルをテスト（定数を1箇所変えるだけ）
- 各ワイヤの **導通チェック**（断線していないか）
- 全ワイヤペアの **ショート検出**（隣の線と接触していないか）
- ボタンを押すだけでテスト開始
- LED で結果表示（合格: **3秒間点灯** / 不合格: **6回点滅**）
- シリアルモニターで詳細ログ出力

---

## 線数の変え方

`cable-tester.ino` の先頭にある **`NUM_WIRES` を変えるだけ** です。
ピン割り当ては5線分すべて定義済みなので、他の変更は不要です。

```cpp
// デフォルトは3線（サーボケーブルなど）
const int NUM_WIRES = 3;

// 5線ケーブルをテストしたいときは 5 に変えるだけ
const int NUM_WIRES = 5;
```

---

## ピン割り当て

### ケーブル接続（5線分すべて定義済み）

| ワイヤ | TX ピン（コネクタA側） | RX ピン（コネクタB側） |
|--------|----------------------|----------------------|
| Wire 1 | D2 | D7 |
| Wire 2 | D3 | D8 |
| Wire 3 | D4 | D9 |
| Wire 4 | D5 | A0 |
| Wire 5 | D6 | A1 |

`NUM_WIRES = 3` なら Wire 1〜3 だけが使われます。Wire 4・5 のピンは無視されます。

> A0・A1 は Arduino Uno 上でデジタル入力としても使用できます。

### UI

| 部品 | ピン | 接続 |
|------|------|------|
| テストボタン | D12 | もう片方を GND へ（内部プルアップ使用） |
| LED | D10 | 220Ω 抵抗を経由して GND へ |

---

## 動作の仕組み

```
コネクタA (TX)             ケーブル           コネクタB (RX)
  D2  ──────────────────── Wire 1 ────────────── D7
  D3  ──────────────────── Wire 2 ────────────── D8
  D4  ──────────────────── Wire 3 ────────────── D9
  D5  ──────────────────── Wire 4 ────────────── A0
  D6  ──────────────────── Wire 5 ────────────── A1
```

1. TX ピンを **1本ずつ HIGH** に駆動する
2. 対応する RX ピンが HIGH → **導通 OK**
3. 他の RX ピンが全部 LOW → **ショートなし**
4. どれか1つでも失敗 → **ケーブル不良**

---

## 配線のポイント

### RX プルダウン抵抗

使用する RX ピンそれぞれに **10kΩ プルダウン抵抗** を GND に接続してください。
ケーブルが繋がっていないときに確実に LOW を読むためです。

```
RX Pin ──┬── コネクタへ
         │
        10kΩ
         │
        GND
```

> 例：3線テストなら D7・D8・D9 の3本、5線なら D7・D8・D9・A0・A1 の5本。

---

## 回路図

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

    subgraph コネクタA
        A1[Pin 1]
        A2[Pin 2]
        A3[Pin 3]
        A4[Pin 4]
        A5[Pin 5]
    end

    subgraph テスト対象ケーブル
        W1[Wire 1]
        W2[Wire 2]
        W3[Wire 3]
        W4[Wire 4]
        W5[Wire 5]
    end

    subgraph コネクタB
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
    D12 --- BTN[ボタン] --- GND2
```

---

## シリアル出力例

### 合格時（3線）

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

### 不合格時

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

## 部品リスト

| 部品 | 数量 | 備考 |
|------|------|------|
| Arduino Uno（または互換機） | 1 | |
| ケーブルコネクタ | 2 | テスト対象に合うもの |
| 10kΩ 抵抗 | `NUM_WIRES` 本 | RX プルダウン用 |
| 220Ω 抵抗 | 1 | LED 用 |
| LED | 1 | お好みの色で |
| モーメンタリプッシュボタン | 1 | |
| ブレッドボードまたはユニバーサル基板 | 1 | |
| ジャンパーワイヤ | 適量 | |

---

## ライセンス

MIT
