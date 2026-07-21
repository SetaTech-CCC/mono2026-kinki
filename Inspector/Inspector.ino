#include "mono2026.h"

void start() {
}

int stepCount(const int current, const boolean increment) {
  int next = current + (increment ? 1 : -1);
  if (next > 9) return 0;
  if (next < 0) return 9;
  return next;
}

void board(const boolean toggle, const boolean tact) {
  static byte seg_l = 0, seg_r = 0;
  if (tact) seg_l = stepCount(seg_l, toggle);
  int32_t d = getEncoderDelta();
  for (int32_t i = 0; i < abs(d); i++) {
    seg_r = stepCount(seg_r, d > 0);
  }
  seg((Segment) (num[seg_l] | (isPhotoReflected() ? DP : 0)), (Segment) (num[seg_r] | (toggle ? DP : 0)), num[map(getPot(), 0, 1023, 0, 9)]);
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

void inspection() {
  boolean toggle = isToggleEnabled();
  boolean tact = isTactEnabled();

  board(toggle, tact);
  motor(toggle, tact);
  light(tact);
}

void loop() {
  inspection();
}