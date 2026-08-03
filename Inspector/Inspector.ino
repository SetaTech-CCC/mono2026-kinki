#include "mono2026.h"

void start() {
}

inline Segment withDP(const Segment s, const boolean on) {
  return (Segment) (s | (on ? DP : 0));
}

void board(const boolean toggle, const boolean tact) {
  static byte seg_l = 0, seg_r = 0;
  if (tact) seg_l = stepCount(seg_l, toggle);
  encoder(
    []() { seg_r = stepCount(seg_r, true); },
    []() { seg_r = stepCount(seg_r, false); }
  );
  seg(
    withDP(num[seg_l], isPhotoReflected()),
    withDP(num[seg_r], toggle),
    num[map(getPot(), 0, 1023, 0, 9)]
  );
}

void motor(const boolean toggle, const boolean tact) {
  if (toggle && tact) {
    dc(RT);
    stepper();
  } else if (toggle) {
    dc(LT, false);
    stepper(true);
  } else {
    dc(S);
  }
  if (isPhotoPassed(4 * 3)) {
    buzz(NOTE_G5, 0.3);
  }
}

void light(const boolean tact) {
  ledVol(tact ? R : B);
}

/* ジョイは処理を分離 */

byte segVal[3] = { 0, 0, 0 };
byte where = 0;

void onVertical(const boolean up) {
  segVal[where] = stepCount(segVal[where], up);
  buzz(NOTE_G4, 0.3);
}
void onUp()   { onVertical(true); }
void onDown() { onVertical(false); }

void onHorizontal(const int8_t dir) {
  byte next = where + dir;
  if (next > 2) return;
  where = next;
  buzz(NOTE_D6, 0.3);
}
void onLeft()  { onHorizontal(-1); }
void onRight() { onHorizontal(+1); }

void joyTest() {
  joy(onUp, onDown, onLeft, onRight);

  Segment disp[3];
  for (byte i = 0; i < 3; i++)
    disp[i] = withDP(num[segVal[i]], i == where);
  seg(disp[0], disp[1], disp[2]);
}

void inspection() {
  static boolean joyMode = false;
  static boolean prevToggle = false;

  boolean toggle = isToggleEnabled();
  boolean tact = isTactEnabled();

  if (tact && toggle != prevToggle) {
    joyMode = toggle;
  }
  prevToggle = toggle;

  if (joyMode) {
    joyTest();
  } else {
    board(toggle, tact);
    motor(toggle, tact);
    light(tact);
  }
}

void loop() {
  inspection();
}