#import "AltoSpeedView.h"

#import <XCTest/XCTest.h>

#include "session/Speed.hpp"

static const CGSize SIZE        = { 168, 20 };
static const CGRect BARS        = { { 5, 1 }, { 119, 18 } };
static const CGRect FIGURE      = { { 129, 0 }, { 34, 20 } };
static const Speed  REAL_TIME(5880000, 1000, 60, 600);
static const Speed  HALF_SPEED(2940000, 1000, 60, 600);
static const size_t RED         = 0;
static const size_t GREEN       = 1;
static const size_t CHANNELS    = 4;
static const CGFloat NEWEST_BAR = 122.5;
static const CGFloat OLDER_BAR  = 119.5;

@interface AltoSpeedViewTests : XCTestCase
@end

@implementation AltoSpeedViewTests {
  AltoSpeedView* _speedView;
}

- (void)setUp {
  _speedView        = [[AltoSpeedView alloc] init];
  _speedView.bounds = CGRectMake(0, 0, SIZE.width, SIZE.height);
  [_speedView placeBarsIn:BARS figureIn:FIGURE];
}

- (void)testDrawsNoBarBeforeTheFirstSpeed {
  XCTAssertFalse([self isLit:RED x:NEWEST_BAR y:15]);
  XCTAssertFalse([self isLit:GREEN x:NEWEST_BAR y:15]);
}

- (void)testDrawsAGreenBarOfTheWholeHeightAtRealTimeAndARedOneOfItsPartBelowIt {
  [_speedView showSpeed:HALF_SPEED];
  [_speedView showSpeed:REAL_TIME];
  XCTAssertTrue([self isLit:GREEN x:NEWEST_BAR y:3]);
  XCTAssertTrue([self isLit:GREEN x:NEWEST_BAR y:15]);
  XCTAssertTrue([self isLit:RED x:OLDER_BAR y:15]);
  XCTAssertFalse([self isLit:RED x:OLDER_BAR y:3]);
}

- (void)testDrawsNoBarWhereThereIsNoRoomForThem {
  [_speedView showSpeed:REAL_TIME];
  [_speedView placeBarsIn:CGRectZero figureIn:FIGURE];
  XCTAssertFalse([self isLit:GREEN x:NEWEST_BAR y:15]);
}

- (void)testDrawsOnlyTheNewestBarsWhereThereIsRoomForFewer {
  [_speedView showSpeed:REAL_TIME];
  [_speedView showSpeed:HALF_SPEED];
  [_speedView placeBarsIn:CGRectMake(5, 1, 2, 18) figureIn:FIGURE];
  XCTAssertTrue([self isLit:RED x:5.5 y:15]);
  XCTAssertFalse([self isLit:GREEN x:2.5 y:15]);
}

- (void)testClearsItsBarsAndItsFigure {
  [_speedView showSpeed:REAL_TIME];
  [_speedView clear];
  XCTAssertNil(_speedView.figureLabel.text);
  XCTAssertFalse([self isLit:GREEN x:NEWEST_BAR y:15]);
}

- (BOOL)isLit:(size_t)channel x:(CGFloat)x y:(CGFloat)y {
  unsigned char   pixel[CHANNELS] = { 0, 0, 0, 0 };
  CGColorSpaceRef colors          = CGColorSpaceCreateDeviceRGB();
  CGContextRef    bitmap          = CGBitmapContextCreate(pixel, 1, 1, 8, CHANNELS, colors, (CGBitmapInfo) kCGImageAlphaPremultipliedLast);
  CGContextTranslateCTM(bitmap, -floor(x), -floor(y));
  UIGraphicsPushContext(bitmap);
  [_speedView drawRect:_speedView.bounds];
  UIGraphicsPopContext();
  CGContextRelease(bitmap);
  CGColorSpaceRelease(colors);
  return pixel[channel] > 0x99;
}

@end
