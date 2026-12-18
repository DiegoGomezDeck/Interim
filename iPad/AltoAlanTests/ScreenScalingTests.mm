#import <XCTest/XCTest.h>

#include "AntialiasedScaling.hpp"
#include "PixelPerfectScaling.hpp"

static const double ALTO_WIDTH       = 606;
static const double ALTO_HEIGHT      = 808;
static const double ACCURACY         = 0.0001;
static const double PIXELS_PER_POINT = 2;

@interface ScreenScalingTests : XCTestCase
@end

@implementation ScreenScalingTests

- (void)testPixelPerfectScalingTakesTheMostWholePixelsForEachAltoPointThatFit {
  const PixelPerfectScaling scaling;
  XCTAssertEqualWithAccuracy(scaling.pointsPerAltoPoint(834 / ALTO_WIDTH, PIXELS_PER_POINT), 1, ACCURACY);
  XCTAssertEqualWithAccuracy(scaling.pointsPerAltoPoint(1032 / ALTO_WIDTH, PIXELS_PER_POINT), 1.5, ACCURACY);
}

- (void)testPixelPerfectScalingTakesOnePixelWhenLessThanOneFits {
  const PixelPerfectScaling scaling;
  XCTAssertEqualWithAccuracy(scaling.pointsPerAltoPoint(400 / ALTO_HEIGHT, PIXELS_PER_POINT), 0.5, ACCURACY);
}

- (void)testPixelPerfectScalingNeedsNoSmoothing {
  const PixelPerfectScaling scaling;
  XCTAssertFalse(scaling.isSmooth());
}

- (void)testAntialiasedScalingFillsTheRoomThereIsSmoothly {
  const AntialiasedScaling scaling;
  const double             fitting = 834 / ALTO_WIDTH;
  XCTAssertEqualWithAccuracy(scaling.pointsPerAltoPoint(fitting, PIXELS_PER_POINT), fitting, ACCURACY);
  XCTAssertTrue(scaling.isSmooth());
}

@end
