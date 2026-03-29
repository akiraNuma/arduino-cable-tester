# Arduino ケーブル導通テスター

Arduinoで作る汎用N線ケーブル導通テスター。各線の導通チェックとワイヤ間のショート検出を行います。

もともと3線サーボケーブルのテスト用に設計しましたが、線数を変更するだけで任意のケーブルに対応できます。

## 特徴

- 線数を自由に設定可能（`NUM_WIRES`）
- 各ワイヤの導通チェック
- 全ワイヤペア間のショート検出
- ボタントリガー式（デバウンス処理付き）
- 緑/赤LEDによるPass/Fail表示
- シリアルモニターで詳細結果を出力

## 動作原理

```
コネクタA (TX)             ケーブル           コネクタB (RX)
  Pin 2  ──────────────── Wire 1 ────────────── Pin 7
  Pin 3  ──────────────── Wire 2 ────────────── Pin 8
  Pin 4  ──────────────── Wire 3 ────────────── Pin 9
```

1. TXピンを1本ずつHIGHに駆動
2. 対応するRXピンがHIGHなら → **導通OK**
3. 他のRXピンがすべてLOWなら → **ショートなし**
4. いずれかのチェックに失敗した場合、ケーブル不良と判定

## 配線

### ケーブルコネクタ

| 信号 | TXピン（コネクタA） | RXピン（コネクタB） |
|------|---------------------|---------------------|
| Wire 1 | D2 | D7 |
| Wire 2 | D3 | D8 |
| Wire 3 | D4 | D9 |

線数を増やす場合は行を追加し、`NUM_WIRES`、`TX_PINS[]`、`RX_PINS[]` を更新してください。

### RXプルダウン抵抗

各RXピンには **10kΩプルダウン抵抗** をGNDに接続します。接続がないときにピンがLOWになることを保証するためです。

```
RX Pin ──┬── コネクタへ
         │
        10kΩ
         │
        GND
```

### UIコンポーネント

| 部品 | ピン | 備考 |
|------|------|------|
| テストボタン | D12 | モーメンタリスイッチ、GNDへ接続（内部プルアップ使用） |
| 緑LED | D10 | 220Ω抵抗を経由してGNDへ |
| 赤LED | D11 | 220Ω抵抗を経由してGNDへ |

### 全体回路図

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

    subgraph コネクタA
        A1[Pin 1]
        A2[Pin 2]
        A3[Pin 3]
    end

    subgraph テスト対象ケーブル
        W1[Wire 1]
        W2[Wire 2]
        W3[Wire 3]
    end

    subgraph コネクタB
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

    D10 --- R4[220Ω] --- LED_G[🟢 緑LED] --- GND2[GND]
    D11 --- R5[220Ω] --- LED_R[🔴 赤LED] --- GND2
    D12 --- BTN[ボタン] --- GND2
```

## 設定

`cable-tester.ino` の先頭部分を編集してください：

```cpp
// ワイヤ本数
const int NUM_WIRES = 3;

// TXピン（出力側 - コネクタA）
const int TX_PINS[NUM_WIRES] = { 2, 3, 4 };

// RXピン（入力側 - コネクタB）
const int RX_PINS[NUM_WIRES] = { 7, 8, 9 };
```

### 例：5線ケーブルの場合

```cpp
const int NUM_WIRES = 5;
const int TX_PINS[NUM_WIRES] = { 2, 3, 4, 5, 6 };
const int RX_PINS[NUM_WIRES] = { 7, 8, 9, A0, A1 };
```

## シリアル出力例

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

### 失敗時の例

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

## 部品リスト

- Arduino Uno（または互換機）
- ケーブルコネクタ 2個（テスト対象ケーブルに合うもの）
- 10kΩ抵抗 3本（RXピンのプルダウン用）
- 220Ω抵抗 2本（LED用）
- 緑LED 1個
- 赤LED 1個
- モーメンタリプッシュボタン 1個
- ブレッドボードまたはユニバーサル基板
- ジャンパーワイヤ

## ライセンス

MIT
