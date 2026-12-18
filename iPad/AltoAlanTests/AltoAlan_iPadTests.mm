#import "AltoAlanBundle.hpp"
#import "AltoAlan_iPad.hpp"
#import "AltoScreenView.h"

#import <XCTest/XCTest.h>

#include "hashing/FNV1a.hpp"

static const double       STEP_MILLIS           = 50;
static const int          STEPS_TO_EXECUTIVE    = 204;
static const long long    EXECUTIVE_CYCLES      = 60000000;
static const long long    PACER_ROUNDING_CYCLES = 1;
static const unsigned int CONTRALTO_2_EXECUTIVE = 0xF18CF414u;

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
  XCTAssertNil(altoAlan.screenView().layer.contents);
  altoAlan.step();
  XCTAssertNotNil(altoAlan.screenView().layer.contents);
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

@end
