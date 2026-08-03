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
    buzz(NOTE_G5, 0.2);
  }
}

void light(const boolean tact) {
  ledVol(tact ? R : B);
}

byte segVal[3] = { 0, 0, 0 };
byte where = 0;
boolean joyMode = false;

byte gestureStep = 0;

void advanceGesture(const byte matchedStep) {
  if (gestureStep == matchedStep) {
    gestureStep++;
    if (gestureStep >= 4) {
      joyMode = !joyMode;
      gestureStep = 0;
      buzz(NOTE_C5, 0.3);
    }
  } else {
    gestureStep = (matchedStep == 0) ? 1 : 0;
  }
}

void onUp() {
  advanceGesture(0);
  if (joyMode) {
    segVal[where] = stepCount(segVal[where], true);
    buzz(NOTE_G4, 0.1);
  }
}
void onDown() {
  advanceGesture(2);
  if (joyMode) {
    segVal[where] = stepCount(segVal[where], false);
    buzz(NOTE_G4, 0.1);
  }
}
void onLeft() {
  advanceGesture(3);
  if (joyMode && where > 0) {
    where--;
    buzz(NOTE_D6, 0.1);
  }
}
void onRight() {
  advanceGesture(1);
  if (joyMode && where < 2) {
    where++;
    buzz(NOTE_D6, 0.1);
  }
}

void joyTest() {
  Segment disp[3];
  for (byte i = 0; i < 3; i++)
    disp[i] = (i == where) ? withDP(num[segVal[i]], true) : num[segVal[i]];
  seg(disp[0], disp[1], disp[2]);
}

void inspection() {
  boolean toggle = isToggleEnabled();
  boolean tact = isTactEnabled();
  boolean once = isTactPressed();

  joy(onUp, onDown, onLeft, onRight);

  if (joyMode) {
    joyTest();
  } else {
    board(toggle, once);
    motor(toggle, tact);
    light(tact);
  }
}

void loop() {
  //inspection();
}