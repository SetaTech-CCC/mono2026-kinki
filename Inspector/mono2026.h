/*
  Copyright 2026 Syuugo
  
  Licensed under the Apache License, Version 2.0 (the "License");
  you may not use this file except in compliance with the License.
  You may obtain a copy of the License at
      http://www.apache.org/licenses/LICENSE-2.0
  Unless required by applicable law or agreed to in writing, software
  distributed under the License is distributed on an "AS IS" BASIS,
  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
  See the License for the specific language governing permissions and
  limitations under the License.
 */

/*
 *  関数の説明
 *
 * ・secs()
 *   経過時間を秒単位で返す。小数第一位まで対応。
 * 
 * ・delaySecs(time)
 *   秒単位で遅延させる。小数第一位まで対応。
 * 
 * ・stepCount(current, increment)
 *   current に入れた値を増減させる。
 *   increment を true にすると増加し、false で減少。
 *   9+1=0, 0-1=9 のように、オーバーヘッド防止用
 * 
 * ・splitCount(sum, result, increment)
 *   3桁の数字の増減(000~999)
 *   ただし、ベースの３桁の変数と、各桁の配列の変数が必要となる。
 *   sum は word 型の数値
 *   result は byte[3] 型の数値
 *   increment を true にすると増加し、false で減少。
 *   999+1=000, 0-1=999 のように、オーバーヘッド防止用
 * 
 * ・getPot()
 *   半固定抵抗の値を返す。
 * 
 * ・stepper(reverse)
 *   ステッピングモーター制御関数
 *   引数なしでは時計回りに動く。
 *   引数の reverse を true にすると、反時計回りに動く。
 * 
 * ・step(angle)
 *   指定した角度分回る。
 *   マイナス値も可能。
 * 
 * ・dc(action, fast)
 *   DCモーターを制御する。
 *   action には、RT(Right Turn：右回り)、LT(Left Turn：左回り)、S(Stop：即停止)、F(Free：減速)がある。
 *   fast を false にすると、回転速度が遅くなる。
 *
 * ・dcVol(action, level)
 *   規定では半固定抵抗で速度を同期する版。
 *   action の引数は同じ。
 *   level は、半固定抵抗以外で PWM 制御を行いたいときに使用。
 *   0~255 で制御可能。
 * 
 * ・buzz(level, duration)
 *   ブザー鳴動関数。
 *   level は周波数で、定義を要確認。ドレミ(NOTEの音階参照)を入れる。
 +   特定の周波数を数値で直接入れることも可能。
 *   音の長さは２つ目の引数である duration に秒数で入れる。小数第一位まで対応。
 * 
 * ・seg(left, center, right)
 *   7セグ制御関数。
 *   以下は引数の例：
 *   番号：num[8] (0〜9) ※10~16 で A~F の 16 進数を表せる。
 *   アルファベット：Seg::A (A B C D E F H L N O P U Y のみ)
 *   特定のセグ：(L1 + C3 + R2) (L1(左上), L2(左下), C1(中央上), C2(中央真ん中), C3(中央下), R1(右上), R2(右下), DP(小数点))
 *   消灯は Seg::X を入れる。
 * 
 * ・led(color)
 *   LED制御関数。
 *   color は、R(赤), G(緑), B(青), W(白), C(水), Y(黄), M(紫), K(消) を入れる。
 * 
 * ・ledVol(color, level)
 *   規定では半固定抵抗で明るさを同期する版。
 *   color の引数は同じ。
 *   level は、半固定抵抗以外で PWM 制御を行いたいときに使用。
 *   0~255 で制御可能。
 * 
 * ・isPhotoEnabled()
 *   フォトインタラプタが遮断されている間 true を返す。
 * 
 * ・isPhotoPassed(rotation)
 *   羽が引数に指定した回数通過した瞬間 true を返す。
 * 
 * ・isToggleEnabled()
 *   トグルスイッチが上向きの状態なら true を返す。
 * 
 * ・isTactEnabled()
 *   タクトスイッチが押され続けている間は true を返す。
 * 
 * ・isTactPressed()
 *   タクトスイッチが押された一瞬のみ true を返す。
 * 
 * ・joy(up, down, left, right, center, keep)
 *   方向変数は関数を入れる。
 *   処理を入れない場合は、nullptr を入れる。
 *   keep は、同じ方向に倒し続けたときに処理を実行し続けるかどうか。規定は false
 * 
 * ・isPhotoReflected()
 *   フォトリフレクタが反応しているかどうかを真偽値で返す
 * 
 * ・encoder(cw, ccw)
 *   ロータリーエンコーダを1クリック回した瞬間に処理を実行する関数。
 *   cw は時計回り、ccw は反時計回りに呼ばれる。
 *   処理を入れない場合は、nullptr を入れる。
 */

#pragma once

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))

using Callback = void (*)();

/***********
 * 制御ピン *
 ***********/

// LED
const byte LED_G_PIN = 2; // CN1-2
const byte LED_B_PIN = 3; // CN1-3
const byte LED_R_PIN = 4; // CN1-4
// ブザー
const byte BUZZER_PIN = 5; // CN1-5
// 7セグ
const byte SRCLK_PIN = 6; // CN1-6
const byte SER_PIN = 7; // CN1-7
const byte RCLK_PIN = 8;  // CN1-8
// ステッピングモーター
const byte STEPPER_1_PIN = 30; // CN4-2
const byte STEPPER_2_PIN = 31; // CN4-3
const byte STEPPER_3_PIN = 32; // CN4-4
const byte STEPPER_4_PIN = 33; // CN4-5
// DCモーター
const byte DC_1_PIN = 10; // CN4-6
const byte DC_2_PIN = 11; // CN4-7
// 出力ピン
const byte PIN_WRITE[] = { LED_G_PIN, LED_B_PIN, LED_R_PIN, BUZZER_PIN, SRCLK_PIN, SER_PIN, RCLK_PIN, STEPPER_1_PIN, STEPPER_2_PIN, STEPPER_3_PIN, STEPPER_4_PIN, DC_1_PIN, DC_2_PIN };

// フォトインタラプタ
const byte PHOTO_INTERRUPTER_PIN = 40; // CN4-9
// タクトスイッチ
const byte TACT_PIN = 48;
// トグルスイッチ
const byte TOGGLE_PIN = 49;
// 可変抵抗器
const byte POTENTIOMETER_PIN = A0;
// ジョイスティック
const byte JOY_X_PIN = A15;
const byte JOY_Y_PIN = A3;
// フォトリフレクタ
const byte PHOTO_REFLECTOR_PIN = A2;
// ロータリーエンコーダー
const byte ENC_A_PIN = 18;
const byte ENC_B_PIN = 19;
// 入力ピン
const byte PIN_READ[] = { PHOTO_INTERRUPTER_PIN, TACT_PIN, TOGGLE_PIN, POTENTIOMETER_PIN, JOY_X_PIN, JOY_Y_PIN, PHOTO_REFLECTOR_PIN };

/***********
 * 補助関数 *
 ***********/

// 秒数計算
inline float secs(void) {
  return millis() / 1000.0f;
}

// 秒単位で遅延
inline void delaySecs(const float time) {
  delay((unsigned long) (time * 1000.0f));
}

// アナログ値の値を反転
inline word analogReverser(const byte analogPin) {
  return map(analogRead(analogPin), 1023, 0, 0, 1023);
}

// 0~9 のオーバーヘッド処理対応
int8_t stepCount(const int8_t current, const boolean increment) {
  int8_t next = current + (increment ? 1 : -1); // とりあえず増減
  return (next > 9) ? 0 : (next < 0) ? 9 : next; // current 値に基づき、9+1=0, 0-1=9
}

// 3桁数のオーバーヘッド対応
void splitStep(word &sum, byte result[3], const boolean increment) {
  sum = (sum + 1000 + (increment ? 1 : -1)) % 1000; // これで 000~999 を常に成立させられる。

  result[0] = sum / 100; // 100の位
  result[1] = (sum % 100) / 10; // 10の位
  result[2] = sum % 10; // 1の位
}

/***************
 * 処理ここから *
 ***************/
 
/*************
 * 可変抵抗器 *
 *************/

// 可変抵抗器の値を取得
inline word getPot(void) {
  return analogReverser(POTENTIOMETER_PIN);
}

/**********************
 * ステッピングモーター *
 **********************/

// ピン配列
const byte STEPPER_PINS[4] = { STEPPER_1_PIN, STEPPER_2_PIN, STEPPER_3_PIN, STEPPER_4_PIN };
// 1-2相励磁の駆動パターンを2次元配列で定義
const byte STEPPER_PATTERNS[8][4] = {
  { HIGH, LOW,  LOW,  LOW  },
  { HIGH, HIGH, LOW,  LOW  },
  { LOW,  HIGH, LOW,  LOW  },
  { LOW,  HIGH, HIGH, LOW  },
  { LOW,  LOW,  HIGH, LOW  },
  { LOW,  LOW,  HIGH, HIGH },
  { LOW,  LOW,  LOW,  HIGH },
  { HIGH, LOW,  LOW,  HIGH }
};

// ステッピングモーター制御関数
void stepper(const boolean reverse = false) {
  // 現在のステップ位置を0から7のインデックスで管理
  static byte step_index = 0;
  // 定義したパターンを4つのピンに一括で書き込む
  for (byte i = 0; i < 4; i++)
    digitalWrite(STEPPER_PINS[i], STEPPER_PATTERNS[reverse ? step_index : (7 - step_index)][i]);
  // 次のステップのインデックスを計算
  step_index = (step_index + 1) % 8;
  // 強制遅延
  delay(2);
}

// 角度指定で制御
void step(const long angle) {
  if (angle == 0) return; // バグ阻止
  for (long i = abs((long) angle) * 4096L / 360; i > 0; i--) {
    stepper(angle < 0);
  }
}

/*************
 * DCモーター *
 *************/

// DCモーターの動作モードを定義する列挙型
enum DC { LT, RT, S, F };
// DC モーター制御
void dc(const DC action = S, const boolean fast = true) {
  // 速度調整
  uint8_t power = (action == S) ? 255 : (action == F ? 0 : (fast ? 255 : 63));
  // ２ピンを４パターンで制御
  analogWrite(DC_1_PIN, (action == LT || action == S) ? power : 0);
  analogWrite(DC_2_PIN, (action == RT || action == S) ? power : 0);
}

// 速度同期(PWM) DC モーター
void dcVol(const DC action = S, const byte level = map(getPot(), 0, 1023, 0, 255)) {
  // ２ピンを４パターンで制御
  analogWrite(DC_1_PIN, (action == LT || action == S) ? constrain(level, 0, 255) : 0);
  analogWrite(DC_2_PIN, (action == RT || action == S) ? constrain(level, 0, 255) : 0);
}

/**********
 * ブザー *
 **********/

// 音階
const word NOTE_C4  = 262; // ド
const word NOTE_CS4 = 277;
const word NOTE_D4  = 294; // レ
const word NOTE_DS4 = 311;
const word NOTE_E4  = 330; // ミ
const word NOTE_F4  = 349; // ファ
const word NOTE_FS4 = 370;
const word NOTE_G4  = 392; // ソ（低音目安）
const word NOTE_GS4 = 415;
const word NOTE_A4  = 440; // ラ
const word NOTE_AS4 = 466;
const word NOTE_B4  = 494; // シ
const word NOTE_C5  = 523;
const word NOTE_CS5 = 554;
const word NOTE_D5  = 587;
const word NOTE_DS5 = 622;
const word NOTE_E5  = 659;
const word NOTE_F5  = 698;
const word NOTE_FS5 = 740;
const word NOTE_G5  = 784; // （中音目安）
const word NOTE_GS5 = 831;
const word NOTE_A5  = 880;
const word NOTE_AS5 = 932;
const word NOTE_B5  = 988;
const word NOTE_C6  = 1047;
const word NOTE_CS6 = 1109;
const word NOTE_D6  = 1175; // （高音目安）
const word NOTE_DS6 = 1245;
const word NOTE_E6  = 1319;

// ブザー鳴動制御
void buzz(const word level = 0, const float duration = 0.0f) {
  if (level != 0 || duration > 0.0f) {
    // 鳴動
    tone(BUZZER_PIN, level, (unsigned long) (duration * 1000.0f));
  } else {
    // 消音
    noTone(BUZZER_PIN);
  }
}

/*******
 * LED *
 *******/

// LED 制御
enum Color { R = 0x1, G = 0x2, B = 0x4 };
struct RgbPins { byte pin; Color color; };
const RgbPins rgb_pins[3] = { { LED_R_PIN, R }, { LED_G_PIN, G }, { LED_B_PIN, B } };
// 白（ホワイト）
const Color W = (Color) (R | G | B);
// 水色（シアン）
const Color C = (Color) (G | B);
// 黄色（イエロー）
const Color Y = (Color) (R | G);
// 紫（マゼンタ）
const Color M = (Color) (R | B);
// 消灯（ブラック）
const Color K = (Color) 0;

// LED 制御関数
void led(const Color color = K) {
  for (const auto& rgb : rgb_pins)
    digitalWrite(rgb.pin, (color & rgb.color));
}

// 明るさ同期(PWM) LED
void ledVol(const Color color = K, const byte level = map(getPot(), 0, 1023, 0, 255)) {
  for (const auto& rgb : rgb_pins)
    analogWrite(rgb.pin, (color & rgb.color) ? constrain(level, 0, 255) : 0);
}

/*********
 * 7セグ *
 *********/

// 7セグ の列挙型
enum Segment { L1 = 0x01, L2 = 0x02, C1 = 0x04, C2 = 0x08, C3 = 0x10, R1 = 0x20, R2 = 0x40, DP = 0x80 };
struct SegPins { byte pin; Segment mask; };
const SegPins seg_pins[8] = {
  { B00100000, L1 },
  { B00010000, L2 },
  { B00000001, C1 },
  { B01000000, C2 },
  { B00001000, C3 },
  { B00000010, R1 },
  { B00000100, R2 },
  { B10000000, DP }
};

// アルファベット
namespace Seg {
  const Segment A = (Segment) (L1 | L2 | C1 | C2 | R1 | R2);
  const Segment B = (Segment) (L1 | L2 | C2 | C3 | R2);
  const Segment C = (Segment) (L2 | C2 | C3);
  const Segment D = (Segment) (L2 | C2 | C3 | R1 | R2);
  const Segment E = (Segment) (L1 | L2 | C1 | C2 | C3);
  const Segment F = (Segment) (L1 | L2 | C1 | C2);
  const Segment H = (Segment) (L2 | L2 | C2 | R1 | R2);
  const Segment L = (Segment) (L1 | L2 | C3);
  const Segment N = (Segment) (L2 | C2 | R2);
  const Segment O = (Segment) (L2 | C2 | C3 | R2);
  const Segment P = (Segment) (L1 | L2 | C1 | C2 | R1);
  const Segment U = (Segment) (L2 | C3 | R2);
  const Segment X = (Segment) 0;  // 消灯
  const Segment Y = (Segment) (L1 | C2 | C3 | R1 | R2);
}

// int で直接描写できるように数字のみの配列を用意
const Segment num[16] = {
  /* 0 */ (Segment) (L1 | L2 | C1 | C3 | R1 | R2),
  /* 1 */ (Segment) (R1 | R2),
  /* 2 */ (Segment) (L2 | C1 | C2 | C3 | R1),
  /* 3 */ (Segment) (C1 | C2 | C3 | R1 | R2),
  /* 4 */ (Segment) (L1 | C2 | R1 | R2),
  /* 5 */ (Segment) (L1 | C1 | C2 | C3 | R2),
  /* 6 */ (Segment) (L1 | L2 | C1 | C2 | C3 | R2),
  /* 7 */ (Segment) (L1 | C1 | R1 | R2),
  /* 8 */ (Segment) (L1 | L2 | C1 | C2 | C3 | R1 | R2),
  /* 9 */ (Segment) (L1 | C1 | C2 | C3 | R1 | R2),
  /* A */ Seg::A,
  /* b */ Seg::B,
  /* c */ Seg::C,
  /* d */ Seg::D,
  /* E */ Seg::E,
  /* F */ Seg::F
};

// セグ引数整列関数
byte seg_encode(const Segment s) {
  byte out = 0;
  for (const auto& sp : seg_pins)
    if (s & sp.mask) out |= sp.pin;
  return out;
}

// セグ制御関数
void seg(const Segment left = Seg::X, const Segment center = Seg::X, const Segment right = Seg::X) {
  digitalWrite(RCLK_PIN, LOW);
  shiftOut(SER_PIN, SRCLK_PIN, MSBFIRST, seg_encode(left));
  shiftOut(SER_PIN, SRCLK_PIN, MSBFIRST, seg_encode(center));
  shiftOut(SER_PIN, SRCLK_PIN, MSBFIRST, seg_encode(right));
  digitalWrite(RCLK_PIN, HIGH);
}

/*****************
 * トグルスイッチ *
 *****************/

// トグルスイッチが奥側の時は true
inline boolean isToggleEnabled(void) {
  return digitalRead(TOGGLE_PIN) == HIGH;
}

/*****************
 * タクトスイッチ *
 *****************/

// 指定された側のタクトスイッチが押され続けている時は true
inline boolean isTactEnabled(void) {
  return digitalRead(TACT_PIN) == HIGH;
}

// 指定された側のタクトスイッチが１回押された時に true
boolean isTactPressed(void) {
  // 初回呼び出しフラグ
  static boolean initialized = false;
  // 前回の状態
  static boolean prev = LOW;
  // 最後に状態が変化した時刻
  static unsigned long last = 0;
  // 現在の状態を取得
  boolean curr = isTactEnabled();
  // 初回は現在の状態を基準として設定し、誤検知を防ぐ
  if (!initialized) {
    // 現在の状態を初期値として記録
    prev = curr;
    // 初期化完了
    initialized = true;
    // 初回は押下とみなさない
    return false;
  }
  // 状態が変化、かつ前回の変化から <-- 20ms --> 以上経過している場合のみ有効
  if (curr != prev && (millis() - last) > 20) {
    // 変化時刻を更新
    last = millis();
    // 状態を更新
    prev = curr;
    // 押下なら true、離放なら false
    return curr;
  }
  // 変化なし、またはチャタリング
  return false;
}

/********************
 * フォトインタラプタ *
 ********************/

// フォトインタラプタが反応し続けている時は true
inline boolean isPhotoEnabled(void) {
  return digitalRead(PHOTO_INTERRUPTER_PIN) == LOW;
}

// フォトインタラプタの羽が指定回数通過した瞬間に true
boolean isPhotoPassed(const byte rotation = 1) {
  // 瞬間検知のための状態保持フラグ
  static boolean state = false;
  // 通過回数カウンター
  static byte count = 0;
  // 羽が1枚通過した瞬間かを判定
  boolean rotate = false;
  // 現在の遮光状態を一度だけ読み取る
  boolean current = isPhotoEnabled();
  // 通過の瞬間を検知
  if (!state && current) {
    // 状態を検知済みに更新
    state = true;
    // 1回通過したと判定
    rotate = true;
  }
  // 状態をリセット
  else if (!current) {
    // 状態を未検知にリセット
    state = false;
  }
  // 1回通過を検知した場合のみ回数判断へ
  if (!rotate) {
    return false;
  }
  // 1回通過が検知された場合
  if (rotation == 1) {
    // 目標が1回なら、そのまま true
    return true;
  } else {
    // 目標が複数回なら、カウンター処理を行う
    count++;
    if (count >= rotation) {
      count = 0;
      // 目標回数に到達した
      return true;
    }
  }
  // 目標回数に達していない場合は false
  return false;
}

/*****************
 * ジョイスティック *
 *****************/

// X軸取得
inline word getJoyX(void) {
  return analogReverser(JOY_X_PIN);
}

// Y軸取得
inline word getJoyY(void) {
  return analogReverser(JOY_Y_PIN);
}

// ジョイ列挙型
enum class Dir : byte { None, Up, Down, Left, Right, Center };

const word DEAD_AREA = 250; // 中央から移動とみなすしきい値
const word THRESHOLD_LOW = 100 + DEAD_AREA; // 最小範囲
const word THRESHOLD_HIGH = 900 - DEAD_AREA; // 最大範囲

// ジョイ関数
void joy(Callback up = nullptr, Callback down = nullptr, Callback left = nullptr, Callback right = nullptr, Callback center = nullptr, boolean keep = false) {
  // 最後の状態
  static Dir last = Dir::None;
  
  // 軸取得
  word x = getJoyX();
  word y = getJoyY();

  // 現在の状態
  Dir dir = Dir::None;

  // 最終実行する関数
  Callback fn = nullptr;

  // 座標に基づき処理
  if (y > THRESHOLD_HIGH) { dir = Dir::Up; fn = up; } // 上
  else if (y < THRESHOLD_LOW) { dir = Dir::Down; fn = down; } // 下
  else if (x < THRESHOLD_LOW) { dir = Dir::Left; fn = left; } // 左
  else if (x > THRESHOLD_HIGH) { dir = Dir::Right; fn = right; } // 右
  else { dir = Dir::Center; fn = center; } // 中央

  // 処理実行
  if ((keep || dir != last) && fn) fn();

  // 状態を更新
  last = dir;
}

/*****************
 * フォトリフレクタ *
 *****************/

// デジタル値で取得
inline boolean isPhotoReflected(void) {
  return digitalRead(PHOTO_REFLECTOR_PIN) == HIGH;
}

/*
// アナログ値で取得
inline word getReflector(void) {
  return analogRead(PHOTO_REFLECTOR_PIN);
}
*/

/**********************
 * ロータリーエンコーダー *
 **********************/

const byte ENC_PINS[2] = { ENC_A_PIN, ENC_B_PIN };

// 1クリックあたりの状態遷移数
const int8_t ENC_DETENT_STEPS = 4; // 1クリックの間に4回状態が変わるため
// チャタリング対策
const unsigned long ENC_EDGE_MIN_MS = 3; // 3ms 未満の連続変化はノイズとみなす

// 状態遷移テーブル
const int8_t ENC_TABLE[16] = {
   0, -1, +1,  0, // 00
  +1,  0,  0, -1, // 01
  -1,  0,  0, +1, // 10
   0, +1, -1,  0  // 11
};

volatile int32_t enc_clicks = 0; // 確定した1クリック単位の累積値

// エンコーダ割り込み処理
void enc_isr(void) {
  static int8_t enc_q = 0; // 1クリックに満たない途中経過の積算
  static uint8_t enc_prev = 0; // 直前の状態
  static unsigned long enc_lastMs = 0; // 直前にクリック確定を反映した時刻

  uint8_t ab = (digitalRead(ENC_PINS[0]) << 1) | digitalRead(ENC_PINS[1]); // 現在の状態を 2bit にまとめる
  uint8_t idx = (enc_prev << 2) | ab; // 状態の結合
  enc_prev = ab; // 状態更新

  int8_t step = ENC_TABLE[idx]; // テーブルを引いて +1/-1/0 を取得
  if (!step) return; // 0 なら何もせず終了

  unsigned long now = millis(); // 現在時刻を取得
  if (now - enc_lastMs < ENC_EDGE_MIN_MS) return; // 前回から 3ms 未満ならノイズとみなし無視
  enc_lastMs = now; // 時刻を更新

  enc_q += step; // 途中経過に増減を積算
  if (enc_q >= ENC_DETENT_STEPS) { // 右方向に1クリック確定
    enc_q = 0; // 途中経過をリセット
    enc_clicks++; // クリック数を +1
  } else if (enc_q <= -ENC_DETENT_STEPS) { // 左方向に1クリック確定
    enc_q = 0; // 途中経過をリセット
    enc_clicks--; // クリック数を -1
  }
}

// 回転量の差分を取得
int32_t getEncoderDelta(void) {
  static int32_t last = 0; // 前回このタイミングで見た enc_clicks の値を保持
  noInterrupts(); // 読み取り中に割り込みで enc_clicks が変わらないよう一時停止
  int32_t current = enc_clicks; // 現在のクリック数をコピー
  interrupts(); // 割り込みを再開
  int32_t delta = current - last; // 差分を計算
  last = current; // 現在値を保存
  return delta; // 差分を返す
}

// 1クリックごとにコールバックを実行
void encoder(Callback cw = nullptr, Callback ccw = nullptr) {
  int32_t delta = getEncoderDelta(); // 前回からの差分を取得
  if (delta == 0) return; // 変化なしなら終了
  Callback fn = (delta > 0) ? cw : ccw; // ±で関数決定
  if (!fn) return; // null なら終了
  for (int32_t i = 0; i < abs(delta); i++) fn(); // 差分の回数分だけ実行
}

/***********
 * 実行準備 *
 ***********/

// 任意初期化
void start(void);

// 初期化
void setup(void) {
  // ボードレートの初期化
  Serial.begin(9600);
  // 出力ピンの割り当て
  for (byte i = 0; i < ARRAY_SIZE(PIN_WRITE); i++) pinMode(PIN_WRITE[i], OUTPUT);
  // 入力ピンの割り当て
  for (byte i = 0; i < ARRAY_SIZE(PIN_READ); i++) pinMode(PIN_READ[i], INPUT);
  // エンコーダピンの割り当て
  for (byte i = 0; i < ARRAY_SIZE(ENC_PINS); i++) {
    pinMode(ENC_PINS[i], INPUT_PULLUP); // プルアップ
    attachInterrupt(digitalPinToInterrupt(ENC_PINS[i]), enc_isr, CHANGE); // 割り込み処理登録
  }
  // 7セグを全消灯
  seg();
  // DC モーターを停止
  dc();
  // ブザー消音
  buzz();
  // LED を消灯
  led();
  // オプション関数
  start();
}
