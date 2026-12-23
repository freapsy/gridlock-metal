#include "pad.h"
#import <CoreHaptics/CoreHaptics.h>
#import <GameController/GameController.h>

static GCController *now;
static CHHapticEngine *motorL, *motorR, *motorD;
static CHHapticEngine *startLoc(GCController *c, GCHapticsLocality loc, CHHapticEngine *__strong *slot) {
  if (!c.haptics || ![c.haptics.supportedLocalities containsObject:loc]) return nil;
  CHHapticEngine *e = [c.haptics createEngineWithLocality:loc];
  if (!e) return nil;
  e.autoShutdownEnabled = YES;
  e.resetHandler = ^{ *slot = nil; };
  e.stoppedHandler = ^(CHHapticEngineStoppedReason r) { (void)r; *slot = nil; };
  return [e startAndReturnError:nil] ? e : nil;
}
static void playPulse(CHHapticEngine *__strong *slot, GCController *c, GCHapticsLocality loc, float intensity, float sharpness, float secs) {
  if (intensity <= .01f) return;
  if (!*slot) *slot = startLoc(c, loc, slot);
  if (!*slot) return;
  const float k = intensity > 1 ? 1 : intensity;
  CHHapticEventParameter *a = [[CHHapticEventParameter alloc] initWithParameterID:CHHapticEventParameterIDHapticIntensity value:k],
                         *b = [[CHHapticEventParameter alloc] initWithParameterID:CHHapticEventParameterIDHapticSharpness value:sharpness];
  CHHapticEvent *e = [[CHHapticEvent alloc] initWithEventType:CHHapticEventTypeHapticContinuous parameters:@[ a, b ] relativeTime:0 duration:secs];
  CHHapticPattern *p = [[CHHapticPattern alloc] initWithEvents:@[ e ] parameters:@[] error:nil];
  id<CHHapticPatternPlayer> q = p ? [*slot createPlayerWithPattern:p error:nil] : nil;
  if (![q startAtTime:0 error:nil]) *slot = nil;  // the controller went to sleep: a new engine next time
}
bool padRead(PadState &s) {
  s = PadState();
  GCController *c = GCController.current;
  if (!c.extendedGamepad) {
    c = nil;
    for (GCController *q in GCController.controllers)
      if (q.extendedGamepad) c = q;
  }
  if (c != now) now = c, motorL = motorR = motorD = nil;
  GCExtendedGamepad *g = c.extendedGamepad;
  if (!g) return false;
  s.on = true;
  s.lx = g.leftThumbstick.xAxis.value;
  s.ly = g.leftThumbstick.yAxis.value;
  s.rx = g.rightThumbstick.xAxis.value;
  s.ry = g.rightThumbstick.yAxis.value;
  s.lt = g.leftTrigger.value;
  s.rt = g.rightTrigger.value;
  GCControllerButtonInput *b[PB_N] = {g.buttonA, g.buttonB, g.buttonX, g.buttonY, g.leftShoulder, g.rightShoulder, g.leftThumbstickButton, g.rightThumbstickButton,
                                      g.dpad.up, g.dpad.down, g.dpad.left, g.dpad.right, g.buttonOptions, g.buttonMenu};
  for (int i = 0; i < PB_N; i++) s.b[i] = b[i].pressed;
  return true;
}
void padRumble(float low, float high, float secs) {
  if (!now.haptics || (low <= 0 && high <= 0)) return;
  const float dur = secs < .03f ? .03f : secs > .8f ? .8f : secs;
  NSSet<GCHapticsLocality> *locs = now.haptics.supportedLocalities;
  if ([locs containsObject:GCHapticsLocalityLeftHandle] && [locs containsObject:GCHapticsLocalityRightHandle]) {
    playPulse(&motorL, now, GCHapticsLocalityLeftHandle, low, .15f, dur);
    playPulse(&motorR, now, GCHapticsLocalityRightHandle, high, .85f, dur);
    return;
  }
  const float k = low > high ? low : high;
  playPulse(&motorD, now, GCHapticsLocalityDefault, k, high / (low + high), dur);
}
