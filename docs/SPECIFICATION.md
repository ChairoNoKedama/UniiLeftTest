# kbd_v1 最新仕様

## Purpose of This File

このファイルは、kbd_v1の最新の製品仕様に関するSSOTである。検証済みの事実と、ユーザーが採用を決めた設計方針を区別して記録する。旧仕様と議論の詳細は`01_CONTEXT/NOTES/`を参照する。

**Version:** 0.13
**更新日:** 2026-11-18

## Overall

| 項目           | 現行仕様                                                                                                                                                                         | 状態  |
| ------------ | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | --- |
| 形式           | 左右分割・無線キーボード                                                                                                                                                                 | 採用  |
| 無線 / ファームウェア | BLE / ZMK                                                                                                                                                                    | 採用  |
| MCU          | Seeed Studio XIAO nRF52840 Plus ×2                                                                                                                                           | 採用  |
| 電源           | CR2450 ×2、左右独立                                                                                                                                                               | 採用  |
| 電源経路         | PB-22E60L → SSM3J332R → XIAO BAT、USB VBUSでゲート制御                                                                                                                              | 採用  |
| 通常キー         | 左23、右23、計46                                                                                                                                                                  | 採用  |
| キースイッチ対応     | MX / Choc v1 / Choc v2                                                                                                                                                       | 採用  |
| 補助入力         | 右： デジタルジョイスティック（LY-A07-12）×1、タクトスイッチ（DTS-63-N-V-BLK）×1、<br>左: デジタルジョイスティック（LY-A07-12）×1、タクトスイッチ（DTS-63-N-V-BLK）×1、アナログジョイスティック（B0CZ96JR23）×1、ロータリーエンコーダ（TSWB-3N-CB111 LFS）×1 | 採用  |
| ポインティング      | 右: 34 mmボール、PMW3610DM-SUDU                                                                                                                                                   | 採用  |
| 片側外形         | 約100 × 150 mm                                                                                                                                                                | 採用  |
| Keymap       | Layer 0〜3、通常キー46個、補助入力、コンボキーの割当                                                                                                                                              | 仮確定 |


## Power System

### Components and topology

| 部品         | 型番               | 役割                                                                                    | 状態  |
| ---------- | ---------------- | ------------------------------------------------------------------------------------- | --- |
| 一次電池       | CR2450           | 左右独立電源                                                                                | 採用  |
| ホルダー       | CH274-2450LF     | 基板外に配置し、配線と2ピンコネクタを介して基板へ接続する                                                         | 採用  |
| 電源スイッチ     | PB-22E60L(BLACK) | 2回路ON-ONの一方を未接続にする電源遮断                                                                | 採用  |
| Pch MOSFET | SSM3J332R        | USB接続時の一次電池への逆流抑止                                                                     | 採用  |
| ゲート抵抗      | 1 MΩ             | GNDへのプルダウン                                                                            | 採用  |
| コネクタ       | S2B-PH-SM4-TB    | 実装面積を節約するため、ホルダーにAF-EGMPH2010をはんだ付けしコネクタを介してコイン電池を接続する、ホルダーは基板にははんだづけせずコネクタのみをはんだ付けする | 採用  |
- SSM3J332Rの端子接続（`D=BATT+、S=XIAO BAT、G=VBUS、G–GND=1 MΩ`）

## MCU and Wireless

- 左右各1台のXIAO nRF52840 Plusを用いる。
- 右手Central・左手Peripheralとする。

## Key Layout

### Physical key positions

物理位置を下表で整理する。
物理位置の（行 , 列）を記載している。
例えば、1行目、1列目のキーは（1, 1）としている。
行は上から数え、列は左手は左から、右手は右から数えて番号ふりをしている。
また、例外として0行目は親指キーとして設定している。

物理位置とROW / COL番号は別管理とする。
キーサイズは、左右の端キーを1.5u、それ以外を1uとする。


| 側   | 位置                                                                         |   数 |
| --- | -------------------------------------------------------------------------- | --: |
| 左   | `L(1,1)–L(1,7)`、`L(2,1)–L(2,7)`、`L(3,1)–L(3,6)`、`L(4,1)`、`L(0,1)`、`L(0,2)` |  23 |
| 右   | `R(1,1)–R(1,7)`、`R(2,1)–R(2,7)`、`R(3,1)–R(3,6)`、`R(4,1)`、`R(0,1)`、`R(0,2)` |  23 |
### Key ID Convention

- キー割当の管理には、左右それぞれ `L01〜L23`、`R01〜R23` のキーIDを使用する。
- `L01〜L23` は左手の `K1〜K23` に対応する。
- `R01〜R23` は右手の `K1〜K23` に対応する。
- 各キーIDは、同じ番号の `KeySW1〜KeySW23` に対応する。
- 各キーの物理位置、Matrix座標、GPIOとの対応は、`Key Placement and Diode Allocation` を正とする。
- キーIDはレイヤーによって変化しない。
- キー割当は物理位置およびMatrix定義から分離して管理する。
## Input and Pointing Devices

### Digital joysticks
Leye Electronics製の5方向スイッチ LY-A07-12 を左右一つずつ配置する。

### Left analog joystick

| JS端子 | 信号 | XIAO Plus |
| --- | --- | --- |
| ① | VCC | D2 |
| ② | Y | D1 |
| ③ | SW | D10 |
| ④ | GND | GND |
| ⑤ | X | D0 |

- Nintendo Switch用5端子アナログジョイスティック（ASIN：B0CZ96JR23）を左手に1個置く。
- VCCはGPIO間欠給電、X / YはADC、SWは独立GPIOとする。
- X / Y各信号からGNDへ0.01 µFのコンデンサを置く。
- フレキで基板と接続し、コネクタはMolex製5034800540を使用する。

### Tact switches

- DTS-63-N-V-BLKを左右に各1個を配置する

### Trackball

| 項目         | 仕様                        | 状態  |
| ---------- | ------------------------- | --- |
| 搭載側 / ボール  | 右 / 34 mm                 | 採用  |
| センサー / レンズ | PMW3610DM-SUDU / LM18-LSI | 採用  |



### Rotary Encoder

- ANO Directional Navigation and Scroll Wheel Rotary Encoderを左手に配置する。
- I2Cは使用せず、各ピンに直接接続し、中央ボタンと回転は独立したGPIOを割り当て、そのほかはMatrixに組み込んでGPIOを節約する。

## Matrix

- 左手：6 ROW × 6 COL、33接点。
- 右手：5 ROW × 6 COL、29接点。
- ZMKの `zmk,kscan-gpio-matrix` を使用する。
- ダイオードは各接点に1個（1N4148W）、合計62個。
- ダイオード方向は `col2row`（アノード：COL側、カソード：ROW側）。
- COLは出力、ROWは入力（内部プルダウン）とする。
- デジタルジョイスティックのCOMはROW0に接続する。
- ANOの4方向スイッチは左手MatrixのROW1に組み込み、回転A/Bと中央プッシュは独立GPIOとする。
- アナログジョイスティックのセンタープッシュは独立GPIOとする。
- 物理キー位置とマトリックス座標は別管理とする。
- 各キーのROW/COL割当は「Key Placement and Diode Allocation」を正とする。

### Left Matrix

| ROW | COL0 | COL1 | COL2 | COL3 | COL4 | COL5 |
|---|---|---|---|---|---|---|
| ROW0 | LY1 | LY2 | LY3 | LY4 | LY5 | — |
| ROW1 | ANO2 | ANO3 | ANO4 | ANO5 | TACT | — |
| ROW2 | L(1,1) | L(1,2) | L(1,3) | L(1,4) | L(1,5) | L(1,6) |
| ROW3 | L(2,1) | L(2,3) | L(2,4) | L(2,5) | L(2,6) | L(1,7) |
| ROW4 | L(3,1) | L(2,2) | L(3,4) | L(3,5) | L(3,6) | L(2,7) |
| ROW5 | L(4,1) | L(3,2) | L(3,3) | L(0,2) | L(0,1) | — |

### Right Matrix

| ROW | COL0 | COL1 | COL2 | COL3 | COL4 | COL5 |
|---|---|---|---|---|---|---|
| ROW0 | LY1 | LY2 | LY3 | LY4 | LY5 | TACT |
| ROW1 | R(1,1) | R(1,2) | R(1,3) | R(1,4) | R(1,5) | R(1,6) |
| ROW2 | R(2,1) | R(2,3) | R(2,4) | R(2,5) | R(2,6) | R(1,7) |
| ROW3 | R(3,1) | R(2,2) | R(3,4) | R(3,5) | R(3,6) | R(2,7) |
| ROW4 | R(4,1) | R(3,2) | R(3,3) | R(0,2) | R(0,1) | — |

- `LY1–LY5`：デジタルジョイスティックの5方向入力。
- `ANO2–ANO5`：ANOの4方向入力。
- `TACT`：タクトスイッチ。
- `—`：未使用。

## GPIO Allocation

- XIAO nRF52840 PlusのD0〜D19（計20本）をGPIO割り当て対象とする。
- D14（P0.09）・D15（P0.10）はNFC機能を無効化し、GPIOとして使用可能にする。
- 左右ともCOLを出力、ROWを入力（内部プルダウン）とする。
- PMW3610は3-wire SPIを使用し、SDIOを双方向データ信号とする。
- PMW3610のNRESETにはGPIOを割り当てず、センサー基板側で非アクティブ状態を保持する。
- GPIO割り当ては採用方針とし、ZMKのビルドおよび実機動作は未検証とする。

### Left（Peripheral）

| GPIO | nRF52840 | 割り当て |
| --- | --- | --- |
| D0 | P0.02 | Analog JS：X（ADC） |
| D1 | P0.03 | Analog JS：Y（ADC） |
| D2 | P0.28 | Analog JS：VCC（間欠給電） |
| D3 | P0.29 | ROW0 |
| D4 | P0.04 | ROW1 |
| D5 | P0.05 | ROW2 |
| D6 | P1.11 | ANO：中央プッシュ |
| D7 | P1.12 | ANO：回転A |
| D8 | P1.13 | ANO：回転B |
| D9 | P1.14 | COL0 |
| D10 | P1.15 | Analog JS：SW |
| D11 | P0.15 | ROW3 |
| D12 | P0.19 | ROW4 |
| D13 | P1.01 | ROW5 |
| D14 | P0.09 | COL1 |
| D15 | P0.10 | COL2 |
| D16 | P0.31 | 未使用 |
| D17 | P1.03 | COL3 |
| D18 | P1.05 | COL4 |
| D19 | P1.07 | COL5 |

- 使用GPIO：19本（Matrix 12本、Analog JS 4本、ANO 3本）。
- 予備GPIO：D16。
- ANOのCOM.Aは回転A/Bおよび中央プッシュの共通端子とし、GNDに接続する。
- ANOのCOM.Bは4方向スイッチの共通端子とし、ROW1に接続する。
- デジタルジョイスティックのCOMはROW0に接続する。

### Right（Central）

| GPIO | nRF52840 | 割り当て              |
| ---- | -------- | ----------------- |
| D0   | P0.02    | ROW0              |
| D1   | P0.03    | ROW1              |
| D2   | P0.28    | ROW2              |
| D3   | P0.29    | ROW3              |
| D4   | P0.04    | ROW4              |
| D5   | P0.05    | COL0              |
| D6   | P1.11    | PMW3610：MOTION    |
| D7   | P1.12    | PMW3610：NCS       |
| D8   | P1.13    | PMW3610：SCLK      |
| D9   | P1.14    | COL1              |
| D10  | P1.15    | PMW3610：SDIO（双方向） |
| D11  | P0.15    | COL2              |
| D12  | P0.19    | COL3              |
| D13  | P1.01    | 未使用               |
| D14  | P0.09    | 未使用               |
| D15  | P0.10    | 未使用               |
| D16  | P0.31    | 未使用               |
| D17  | P1.03    | COL4              |
| D18  | P1.05    | COL5              |
| D19  | P1.07    | 未使用               |

- 使用GPIO：15本（Matrix 11本、PMW3610 4本）。
- 未使用GPIO：D13、D14、D15、D16、D19。
- 予備GPIOとしての優先利用候補：D15。
- PMW3610のSPI信号は、NCS、SCLK、SDIOの3本とする。
- PMW3610のMOTIONはActive Lowの割り込み入力とする。
- PMW3610のSDIOはD10（P1.15）に接続された1本の双方向信号線とし、独立したMOSI/MISO配線は設けない。
- Firmware側のSPI制御方式は、使用するZMK/ZephyrおよびPMW3610ドライバとの互換性を検証して選定する。
- D9はCOL1専用とし、SPIのMISOには割り当てない。
- デジタルジョイスティックのCOMはROW0に接続する。

## Key Placement and Diode Allocation

キー番号K1～K23は、KiCadのKeySW1～KeySW23にそれぞれ対応する。

座標はKiCad PCBエディターの座標系を使用し、単位はmmとする。

### Right Key Placement and Diode Allocation

| Key | Physical Position | Switch  | Diode | ROW  | COL  |  X (mm) |  Y (mm) |
| --- | ----------------- | ------- | ----- | ---- | ---- | ------: | ------: |
| K1  | R(1,1)            | KeySW1  | D1    | ROW1 | COL0 | 190.960 |  54.400 |
| K2  | R(1,2)            | KeySW2  | D5    | ROW1 | COL1 | 167.150 |  54.400 |
| K3  | R(1,3)            | KeySW3  | D6    | ROW1 | COL2 | 148.100 |  40.950 |
| K4  | R(1,4)            | KeySW4  | D7    | ROW1 | COL3 | 129.050 |  35.350 |
| K5  | R(1,5)            | KeySW5  | D8    | ROW1 | COL4 | 110.000 |  40.950 |
| K6  | R(1,6)            | KeySW6  | D9    | ROW1 | COL5 |  90.950 |  43.190 |
| K7  | R(1,7)            | KeySW7  | D15   | ROW2 | COL5 |  71.900 |  51.190 |
| K8  | R(2,1)            | KeySW8  | D10   | ROW2 | COL0 | 190.960 |  73.450 |
| K9  | R(2,2)            | KeySW9  | D17   | ROW3 | COL1 | 167.150 |  73.450 |
| K10 | R(2,3)            | KeySW10 | D11   | ROW2 | COL1 | 148.100 |  60.000 |
| K11 | R(2,4)            | KeySW11 | D12   | ROW2 | COL2 | 129.050 |  54.400 |
| K12 | R(2,5)            | KeySW12 | D13   | ROW2 | COL3 | 110.000 |  60.000 |
| K13 | R(2,6)            | KeySW13 | D14   | ROW2 | COL4 |  90.950 |  62.240 |
| K14 | R(2,7)            | KeySW14 | D21   | ROW3 | COL5 |  71.900 |  70.240 |
| K15 | R(3,1)            | KeySW15 | D16   | ROW3 | COL0 | 190.960 |  92.500 |
| K16 | R(3,2)            | KeySW16 | D23   | ROW4 | COL1 | 167.150 |  92.500 |
| K17 | R(3,3)            | KeySW17 | D24   | ROW4 | COL2 | 148.100 |  79.050 |
| K18 | R(3,4)            | KeySW18 | D18   | ROW3 | COL2 | 129.050 |  73.450 |
| K19 | R(3,5)            | KeySW19 | D19   | ROW3 | COL3 | 110.000 |  79.050 |
| K20 | R(3,6)            | KeySW20 | D20   | ROW3 | COL4 |  90.950 |  81.290 |
| K21 | R(4,1)            | KeySW21 | D22   | ROW4 | COL0 | 190.958 | 111.474 |
| K22 | R(0,1)            | KeySW22 | D26   | ROW4 | COL4 |  71.000 |  93.000 |
| K23 | R(0,2)            | KeySW23 | D25   | ROW4 | COL3 |  79.032 | 110.260 |


### Left Key Placement and Diode Allocation

キー番号K1～K23は、KiCadのKeySW1～KeySW23にそれぞれ対応する。

左手の物理配置は右手の左右反転（ミラー）とする。
座標はKiCad PCBエディターの座標系を使用し、単位はmmとする。

ミラー軸は暫定的にX = 130.980 mmとし、以下の式で座標を設定する。

- X_Left = 261.960 - X_Right
- Y_Left = Y_Right

| Key | Physical Position | Switch | Diode | ROW | COL | X (mm) | Y (mm) |
| --- | ----------------- | ------ | ----- | ---- | ---- | ------: | ------: |
| K1  | L(1,1) | KeySW1  | D1  | ROW2 | COL0 | 71.000 | 54.400 |
| K2  | L(1,2) | KeySW2  | D5  | ROW2 | COL1 | 94.810 | 54.400 |
| K3  | L(1,3) | KeySW3  | D6  | ROW2 | COL2 | 113.860 | 40.950 |
| K4  | L(1,4) | KeySW4  | D7  | ROW2 | COL3 | 132.910 | 35.350 |
| K5  | L(1,5) | KeySW5  | D8  | ROW2 | COL4 | 151.960 | 40.950 |
| K6  | L(1,6) | KeySW6  | D9  | ROW2 | COL5 | 171.010 | 43.190 |
| K7  | L(1,7) | KeySW7  | D15 | ROW3 | COL5 | 190.060 | 51.190 |
| K8  | L(2,1) | KeySW8  | D10 | ROW3 | COL0 | 71.000 | 73.450 |
| K9  | L(2,2) | KeySW9  | D17 | ROW4 | COL1 | 94.810 | 73.450 |
| K10 | L(2,3) | KeySW10 | D11 | ROW3 | COL1 | 113.860 | 60.000 |
| K11 | L(2,4) | KeySW11 | D12 | ROW3 | COL2 | 132.910 | 54.400 |
| K12 | L(2,5) | KeySW12 | D13 | ROW3 | COL3 | 151.960 | 60.000 |
| K13 | L(2,6) | KeySW13 | D14 | ROW3 | COL4 | 171.010 | 62.240 |
| K14 | L(2,7) | KeySW14 | D21 | ROW4 | COL5 | 190.060 | 70.240 |
| K15 | L(3,1) | KeySW15 | D16 | ROW4 | COL0 | 71.000 | 92.500 |
| K16 | L(3,2) | KeySW16 | D23 | ROW5 | COL1 | 94.810 | 92.500 |
| K17 | L(3,3) | KeySW17 | D24 | ROW5 | COL2 | 113.860 | 79.050 |
| K18 | L(3,4) | KeySW18 | D18 | ROW4 | COL2 | 132.910 | 73.450 |
| K19 | L(3,5) | KeySW19 | D19 | ROW4 | COL3 | 151.960 | 79.050 |
| K20 | L(3,6) | KeySW20 | D20 | ROW4 | COL4 | 171.010 | 81.290 |
| K21 | L(4,1) | KeySW21 | D22 | ROW5 | COL0 | 71.002 | 111.474 |
| K22 | L(0,1) | KeySW22 | D26 | ROW5 | COL4 | 190.960 | 93.000 |
| K23 | L(0,2) | KeySW23 | D25 | ROW5 | COL3 | 182.928 | 110.260 |

## Design and Manufacturing Status

| 領域 | 現在の状態 | 正本 / 次の扱い |
| --- | --- | --- |
| 回路・PCB | 右手、左手、PMW3610子基板の回路・PCB設計は完了し、基板を発注済み。部品も発注済み。 | 最終データは`03_PCB/20261015_kbd_v1_right/20261015_kbd_v1_right.kicad_pcb`、`03_PCB/20261101_Left/20261101_Left/20261101_Left.kicad_pcb`、`03_PCB/20261031_PMW3610/20261031_PMW3610/20261031_PMW3610.kicad_pcb`を正とする。基板の外形・取付穴はこの最終PCBデータからケースへ転記する。 |
| 筐体 | Autodeskでの筐体設計は一時完了。 | PCB最終外形・取付穴への追従、アナログジョイスティック部とトラックボール部の操作性見直しを行ってから確定する。 |

回路・PCBの設計完了と発注済みは、実装後の電気的・機械的・ファームウェア的な受入完了を意味しない。


## Firmware Requirements

### Development Policy

- FirmwareはZMKをベースとする。
- 右手をCentral、左手をPeripheralとする。
- 左右間通信およびホスト接続はBLEを使用する。
- 通常使用はCR2450による電池駆動を前提とする。
- USBは主にFirmware書込・開発時の検証に使用する。
- GPIOおよび基板配線は本仕様と製造用KiCadデータを正とし、Firmware開発の都合で変更しない。
- 省電力、動作安定性、構造の単純性、保守性を重視する。
- 電池残量の検知・推定・通知・ホストへの報告は初期Firmwareの対象外とし、ZMKの電池残量報告機能は無効化する。

### Key Input Architecture

- Matrix接点：左33、右29、計62接点。
- 内訳：通常キー46、デジタルJS 10、TACT 2、ANO方向入力4。
- Matrix以外の独立ボタン：左2接点。
  - Analog JS SW：D10
  - ANO中央プッシュ：D6
- Analog JSのX/YはADCで取得し、方向入力に変換する。
- Analog JSの方向入力は最大4方向とする。
- ANO回転A/BはMatrixとは別に回転イベントとして扱う。
- トラックボールの移動イベントは通常キー入力と区別する。
- 全入力をZMKのKeymapおよび入力処理機構に統合する。

### Trackball

- センサー：PMW3610DM-SUDU
- 通信方式：3-wire SPI
- SDIO：双方向データ線、D10（P1.15）
- SCLK：D8（P1.13）
- NCS：D7（P1.12）
- MOTION：D6（P1.11）、Active Low
- NRESETはGPIOに接続しない。
- センサーの初期化・読取・省電力制御に対応する。
- CPI、X/Y入替、X/Y反転はFirmwareで調整可能とする。
- 使用するドライバは対象ZMK/Zephyr版との互換性を確認して選定する。

### Analog Joystick

- 搭載側：左手
- X：D0（P0.02 / ADC）
- Y：D1（P0.03 / ADC）
- VCC：D2（P0.28 / GPIO）
- SW：D10（P1.15 / GPIO）
- VCCは間欠給電を基本とする。
- 中立位置校正、デッドゾーン、ヒステリシスを実装する。
- 方向入力は、ワンショット入力と連続入力を動作モードに応じて使い分ける。
- ワンショット入力は1回の傾斜操作につき1回だけ発行する。
- 連続入力は、傾斜状態と設定した繰返し条件に従って発行する。
- 中立位置に戻った場合は連続入力を停止し、保持中のキー入力を解除する。
- ADCの取得周期・給電時間・閾値は調整可能とする。

### Rotary Encoder

- 搭載側：左手Peripheral
- A：D7（P1.12）
- B：D8（P1.13）
- 中央プッシュ：D6（P1.11）
- 回転入力のチャタリング対策を実装する。
- 回転方向と感度は調整可能とする。
- 4方向スイッチは既存の左手Matrix ROW1に含む。
- COM.AはGND、COM.BはROW1に接続する。


### Power Management

- 不要なGPIO駆動、ADC連続変換、センサー連続動作を抑制する。
- BLE Splitの安定接続を維持する。
- Idleへの移行と復帰に対応する。
- Deep Sleepは復帰条件を検証したうえで有効化を判断する。
- Deep Sleepからの復帰はMatrix入力等のWakeup Sourceを使用する。
- アナログジョイスティックの操作単独によるDeep Sleepからの復帰は初期Firmwareの必須要件としない。
- 省電力化によって通常動作時の入力応答性を損なわない。
- 電源OFFは基板上の物理電源スイッチで行う。

### Keymap

#### General

- Keymapの状態は仮確定とし、ZMKでの実装および実機動作は未検証とする。
- Keymapは4レイヤー（Layer 0〜3）で構成する。
- Layer 0を基本レイヤーとする。
- Layer 1はアナログジョイスティックの動作切替用とする。
- Layer 2は左手の記号・ファンクションキー入力用とする。
- Layer 3は右手の記号・Windowsショートカット入力用とする。
- Layer 1〜3で割当を変更しない通常キーは透過キーとし、下位レイヤーの割当を継承する。
- 通常キーのキーIDは `Key ID Convention` に従う。
- 製品用Keymapと入力検証用Keymapは区別する。
- Windowsの日本語JIS配列（106/109キー）での使用を前提とする。

#### Layer 0: Base Keymap

通常キー46個の基本割当を以下に示す。

| Key ID | Left | Key ID | Right |
|---|---|---|---|
| L01 | Tab | R01 | - |
| L02 | Q | R02 | P |
| L03 | W | R03 | O |
| L04 | E | R04 | I |
| L05 | R | R05 | U |
| L06 | T | R06 | Y |
| L07 | Esc | R07 | Delete |
| L08 | Shift | R08 | @ |
| L09 | A | R09 | : |
| L10 | S | R10 | L |
| L11 | D | R11 | K |
| L12 | F | R12 | J |
| L13 | G | R13 | H |
| L14 | 変換 | R14 | Win |
| L15 | Ctrl | R15 | _ |
| L16 | Z | R16 | / |
| L17 | X | R17 | . |
| L18 | C | R18 | , |
| L19 | V | R19 | M |
| L20 | B | R20 | N |
| L21 | Alt | R21 | ; |
| L22 | 半角/全角 | R22 | Enter |
| L23 | Space | R23 | Backspace |

- L23はTapでSpace、HoldでLayer 3を有効化する。
- R23はTapでBackspace、HoldでLayer 2を有効化する。
- L23、R23のHoldはMomentary Layerとし、キーを離すと解除する。

#### Layer 1: Analog Joystick Mode

- 通常キー46個の割当はLayer 0と同一とする。
- 通常キーはすべて透過キーとする。
- アナログジョイスティックの方向入力のみ、Layer 0から変更する。
- アナログジョイスティックの中央プッシュでLayer 0とLayer 1をトグル切替する。

#### Layer 2: Symbols and Function Keys

- R23のHoldで有効化する。
- 以下の左手キーの割当を変更する。
- 記載のない通常キーは透過キーとする。

| Key ID | Output |
|---|---|
| L02 | ! |
| L03 | " |
| L04 | # |
| L05 | $ |
| L06 | % |
| L09 | F1 |
| L10 | F2 |
| L11 | F3 |
| L12 | F4 |
| L13 | F5 |
| L16 | F6 |
| L17 | F7 |
| L18 | F8 |
| L19 | F9 |
| L20 | F10 |

- 記号はJIS配列におけるShift + 1〜5に対応する。
- R23を離すとLayer 2を解除する。

#### Layer 3: Symbols and Windows Shortcuts

- L23のHoldで有効化する。
- 以下の右手キーの割当を変更する。
- 記載のない通常キーは透過キーとする。

| Key ID | Output |
|---|---|
| R06 | & |
| R05 | ' |
| R04 | ( |
| R03 | ) |
| R13 | Win + 1 |
| R12 | Win + 2 |
| R11 | Win + 3 |
| R10 | Win + 4 |
| R09 | Win + 5 |

- 記号はJIS配列におけるShift + 6〜9に対応する。
- JIS配列のShift + 0に対応する記号はないため、R02には記号を割り当てない。
- L23を離すとLayer 3を解除する。

#### Layer Control

| Input | Tap | Hold |
|---|---|---|
| L23 | Space | Layer 3 |
| R23 | Backspace | Layer 2 |
| Analog JS SW | Layer 0 / 1 Toggle | — |

- Layer 0 / 1の切替状態は、Layer 2 / 3のMomentary Layer操作によって変更しない。
- Layer 2 / 3の解除後は、それ以前のLayer 0 / 1の状態に復帰する。
- Layer 2 / 3が有効な間も、アナログジョイスティックの方向入力はLayer 0 / 1の動作モードに従う。
- Layer 2とLayer 3は同時に有効化できる。
- レイヤーの優先順位はLayer 3 > Layer 2 > Layer 1 > Layer 0とする。
- 上位レイヤーの透過キーは、次の有効な下位レイヤーの割当を継承する。
- Layer 2とLayer 3を同時に有効化した場合も、各レイヤー固有の割当を利用できること。
- いずれかのHoldを解除した場合は、残りの有効レイヤーの状態を維持する。
- L23 / R23のHoldはレイヤー操作を優先し、Space / Backspaceの長押しによるキーリピートは行わない。
- Hold-Tapの判定時間および判定方式は、実機での入力性を評価して調整する。

#### Combo Keys

| Keys | Output |
|---|---|
| L11 + L12 | [ |
| R11 + R12 | ] |

- コンボはLayer 0〜3で共通とする。
- 対象キーを単独で押した場合は、各レイヤーで定義された通常のキー入力とする。
- コンボの判定時間は初期値30 msを目安とし、実機評価によって調整する。
- コンボ成立時は、対象キーの単独入力を出力せず、コンボに定義された入力のみを出力する。
- Layer 2でL11 + L12を押した場合は、F3 / F4ではなく `[` を出力する。
- Layer 3でR11 + R12を押した場合は、Win + 3 / Win + 2ではなく `]` を出力する。
- コンボ判定による通常入力の遅延や誤発動を抑制する。

#### Digital Joysticks

左右それぞれに5方向デジタルジョイスティックを配置する。

| Direction | Left | Right |
|---|---|---|
| Up | 1 | 6 |
| Right | 2 | 7 |
| Down | 3 | 8 |
| Left | 4 | 9 |
| Center | 5 | 0 |

- 数字入力はLayer 0〜3で共通とする。
- 数字入力にはレイヤー切替を必要としない。
- センタープッシュは方向入力とは独立した入力とする。

#### Analog Joystick

搭載側：左手

| Direction | Layer 0 | Layer 1 |
|---|---|---|
| Up | ↑ | Scroll Up |
| Right | → | Forward |
| Down | ↓ | Scroll Down |
| Left | ← | Back |
| Center Push | Layer 1へ切替 | Layer 0へ切替 |

Layer 0:
- 浅い傾斜で矢印キーを1回入力する。
- 深い傾斜を保持すると矢印キーを連続入力する。
- 方向と傾斜量はADC値から判定する。

Layer 1:
- 上下方向はスクロール操作とする。
- スクロール速度は傾斜量に応じて変化させる。
- 左方向はBack、右方向はForwardとする。
- Back / Forwardは1回の傾斜操作につき1回入力し、保持中は連続入力しない。

共通:
- 中央プッシュはLayer 0 / 1のトグル切替とする。
- 中立位置校正、デッドゾーン、ヒステリシスを適用する。
- 傾斜閾値、繰返し速度、スクロール感度はFirmwareで調整可能とする。

#### Rotary Encoder

搭載側：左手
製品：ANO Directional Navigation and Scroll Wheel Rotary Encoder

| Input | Output |
|---|---|
| Clockwise | Scroll Down |
| Counterclockwise | Scroll Up |
| Center Push | Print Screen |
| Up | Win + Tab |
| Left | Ctrl + Tab |
| Right | Alt + Tab（単切替） |
| Down | Alt + Tab（選択切替） |

単切替:
- 右方向ボタンの押下でAlt + Tabを1回実行する。
- 直前に使用していたウィンドウへの切替を目的とする。

選択切替:
- 下方向ボタンの押下でAltを保持し、Tabを1回入力する。
- ボタンを保持している間、一定間隔でTabを繰り返し入力する。
- ボタンを離した時点でAltを解除する。
- Tabの繰返し間隔は調整可能とする。

- 回転、中央プッシュ、4方向入力をそれぞれ独立して処理する。
- 全動作をLayer 0〜3で共通とする。

#### Tact Switches

| Input | Output |
|---|---|
| Left TACT | Left Mouse Button |
| Right TACT | Right Mouse Button |

- 押下中はマウスボタンの押下状態を保持する。
- ボタンを離した時点で押下状態を解除する。
- マウスドラッグ操作に対応する。
- Layer 0〜3で共通とする。

#### Trackball

- 搭載側：右手
- センサー：PMW3610DM-SUDU
- ボール直径：34 mm
- マウスカーソル移動に使用する。
- Layer 0〜3で共通とする。
- CPI、X/Y軸の入替および反転はFirmwareで調整可能とする。

#### Implementation Policy

- ZMKのKeymap、Layer、Hold-Tap、Combo、入力処理機構を使用する。
- 標準機能で実現できない動作は、必要に応じてカスタムBehaviorまたはDriverで実装する。
- キー割当の変更はGPIO、Matrix、物理配線に影響させない。
- 未検証の動作を実装済み・検証済みとして扱わない。
- キーコードおよび記号出力はWindows JIS配列で検証する。

### Firmware Validation

- 左右それぞれのFirmwareを個別にビルドできること。
- 全Matrix接点の論理位置に重複・欠落がないこと。
- Matrix外の入力についても検証手段を設けること。
- GPIO競合がないこと。
- センサーおよび入力ドライバの初期化状態を確認できること。
- ビルド検証と実機動作検証を区別して記録すること。

#### Keymap Validation

- Layer 0の通常キー46個が正しい入力を生成すること。
- Layer 1で通常キー46個の入力がLayer 0と一致すること。
- Layer 2の記号5個、ファンクションキー10個が正しく動作すること。
- Layer 3の記号4個、Winショートカット5個が正しく動作すること。
- L23のTapでSpace、HoldでLayer 3が動作すること。
- R23のTapでBackspace、HoldでLayer 2が動作すること。
- Layer 2 / 3のHold解除後に元のLayer 0 / 1へ復帰すること。
- L11 + L12によって `[` が入力されること。
- R11 + R12によって `]` が入力されること。
- コンボ対象キーの単独入力と同時入力を区別できること。
- Layer 2 / 3においてもコンボが正しく動作すること。
- デジタルJSの数字入力1〜0が正しく動作すること。
- アナログJSの方向入力、中央押し、レイヤー切替が正しく動作すること。
- アナログJSの浅倒し・深倒し・スクロール速度が仕様どおりであること。
- ANOの回転、中央プッシュ、4方向入力が正しく動作すること。
- ANOの選択切替でAltの押下状態が残留しないこと。
- 左右TACTの押下保持と解除が正しく動作すること。
- トラックボールとTACTを組み合わせたドラッグ操作が正常に動作すること。
- Windows JIS配列で全記号を正しく入力できること。
- 左右BLE Split接続中も上記の操作が正常に動作すること。
- Hold-Tap、Comboおよび複数キー同時入力時に誤入力が発生しないこと。
- 検証結果はBuild成功、実機動作確認、未検証を区別して記録すること。
- Layer 2とLayer 3の同時有効化時に、両方の固有キー割当が使用できること。
- Layer 2 / 3の片方を解除しても、もう片方の有効状態が維持されること。
- L23 / R23のHold-Tap判定が意図どおり動作すること。
- アナログJSのワンショット入力でキー押下状態が残留しないこと。
- アナログJSの連続入力が中立復帰時に停止すること。
- コンボ成立時に対象キーの単独入力が発行されないこと。

## Update Rule

仕様の変更は、変更内容と理由を明確にし、人間の承認後にこのファイルへ反映する。検証前の設計値は状態を保ったまま、結果と根拠を日付付き`NOTES/`へ保存する。
