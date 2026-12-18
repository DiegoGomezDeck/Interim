#import "AltoAlanBundle.hpp"
#import "AltoAlan_iPad.hpp"
#import "AltoScreenView.h"

#import <XCTest/XCTest.h>

#include "hashing/FNV1a.hpp"

#include <set>

static const double       STEP_MILLIS           = 50;
static const int          STEPS_TO_EXECUTIVE    = 204;
static const long long    EXECUTIVE_CYCLES      = 60000000;
static const long long    PACER_ROUNDING_CYCLES = 1;
static const unsigned int CONTRALTO_2_EXECUTIVE = 0xF18CF414u;

static const int          IDLE_STEPS            = 40;
static const int          TYPING_STEPS          = 20;

static const int          SMALL_MOVES           = 50;
static const int          MOUSE_STEPS           = 4;

class SteppedAltoAlan_iPad : public AltoAlan_iPad {
private:
  double _nowMillis;

public:
  SteppedAltoAlan_iPad() :
    AltoAlan_iPad(AltoAlanBundle::promFolder(), AltoAlanBundle::diskPath("xmsmall.dsk")),
    _nowMillis(0)
  {
  }

  double nowMillis() override {
    return _nowMillis;
  }

  void stepAfter(double millis) {
    _nowMillis += millis;
    step();
  }

};

static unsigned int frameHash(const AltoScreen* screen) {
  FNV1a hash;
  for (int scanline = 0; scanline < screen->height(); scanline++) {
    for (int word = 0; word < screen->scanlineWords(); word++) {
      hash.addWord16(screen->word(scanline, word));
    }
  }
  return hash.hash();
}

@interface AltoAlan_iPadTests : XCTestCase
@end

@implementation AltoAlan_iPadTests

- (void)testShowsTheFrameInItsScreenViewAtEachStep {
  SteppedAltoAlan_iPad altoAlan;
  XCTAssertNil(altoAlan.screenView().screenLayer.contents);
  altoAlan.step();
  XCTAssertNotNil(altoAlan.screenView().screenLayer.contents);
}

- (void)testBootsXmsmallToTheSameExecutiveFrameAsContrAlto2 {
  SteppedAltoAlan_iPad altoAlan;
  altoAlan.step();
  for (int step = 0; step < STEPS_TO_EXECUTIVE; step++) {
    altoAlan.stepAfter(STEP_MILLIS);
  }
  XCTAssertEqualWithAccuracy(altoAlan.cycles(), EXECUTIVE_CYCLES, PACER_ROUNDING_CYCLES);
  XCTAssertEqual(frameHash(altoAlan.screen()), CONTRALTO_2_EXECUTIVE);
}

- (void)testMovesTheCursorAsFarWithManySmallMovesAsWithALongOneInTheSameTime {
  SteppedAltoAlan_iPad longMove;
  SteppedAltoAlan_iPad smallMoves;
  for (SteppedAltoAlan_iPad* altoAlan : { &longMove, &smallMoves }) {
    altoAlan->step();
    for (int step = 0; step < STEPS_TO_EXECUTIVE; step++) {
      altoAlan->stepAfter(STEP_MILLIS);
    }
  }
  longMove.input()->mouseMoved(SMALL_MOVES * 5, SMALL_MOVES * 3);
  for (int move = 0; move < SMALL_MOVES; move++) {
    smallMoves.input()->mouseMoved(5, 3);
  }
  for (int step = 0; step < MOUSE_STEPS; step++) {
    longMove.stepAfter(STEP_MILLIS);
    smallMoves.stepAfter(STEP_MILLIS);
  }
  XCTAssertNotEqual(frameHash(longMove.screen()), CONTRALTO_2_EXECUTIVE);
  XCTAssertEqual(frameHash(smallMoves.screen()), frameHash(longMove.screen()));
}

- (void)testTypesTheKeysOfTheIPadAtTheExecutive {
  SteppedAltoAlan_iPad   altoAlan;
  std::set<unsigned int> idleFrames;
  altoAlan.step();
  for (int step = 0; step < STEPS_TO_EXECUTIVE; step++) {
    altoAlan.stepAfter(STEP_MILLIS);
  }
  for (int step = 0; step < IDLE_STEPS; step++) {
    altoAlan.stepAfter(STEP_MILLIS);
    idleFrames.insert(frameHash(altoAlan.screen()));
  }
  for (const UIKeyboardHIDUsage usage : { UIKeyboardHIDUsageKeyboardA, UIKeyboardHIDUsageKeyboardL, UIKeyboardHIDUsageKeyboardT, UIKeyboardHIDUsageKeyboardO }) {
    altoAlan.input()->keyDown((int) usage);
    altoAlan.input()->keyUp((int) usage);
  }
  for (int step = 0; step < TYPING_STEPS; step++) {
    altoAlan.stepAfter(STEP_MILLIS);
  }
  XCTAssertEqual(idleFrames.count(frameHash(altoAlan.screen())), 0u);
  XCTAttachment* typed = [XCTAttachment attachmentWithImage:[UIImage imageWithCGImage:(__bridge CGImageRef) altoAlan.screenView().screenLayer.contents]];
  typed.name     = @"typed-at-the-executive";
  typed.lifetime = XCTAttachmentLifetimeKeepAlways;
  [self addAttachment:typed];
}

@end
