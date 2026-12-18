#import "AltoScreenImage.hpp"
#import "AltoScreenFake.hpp"

#import <XCTest/XCTest.h>

#include <vector>

static const unsigned char  BLACK                = 0;
static const unsigned char  WHITE                = 255;
static const unsigned short LEFTMOST_AND_SECOND  = 0140000;
static const unsigned short LEFTMOST             = 0100000;

static std::vector<unsigned char> grayPoints(UIImage* image) {
  const size_t               width  = AltoScreenFake::WIDTH;
  const size_t               height = AltoScreenFake::HEIGHT;
  std::vector<unsigned char> points(width * height);
  CGColorSpaceRef            gray    = CGColorSpaceCreateDeviceGray();
  CGContextRef               context = CGBitmapContextCreate(points.data(), width, height, 8, width, gray, (CGBitmapInfo) kCGImageAlphaNone);
  CGContextDrawImage(context, CGRectMake(0, 0, width, height), image.CGImage);
  CGContextRelease(context);
  CGColorSpaceRelease(gray);
  return points;
}

@interface AltoScreenImageTests : XCTestCase
@end

@implementation AltoScreenImageTests

- (void)testHasOnePixelForEachPointOfTheScreen {
  AltoScreenFake  screen;
  AltoScreenImage image(&screen);
  UIImage*        painted = image.paint();
  XCTAssertEqual(CGImageGetWidth(painted.CGImage), (size_t) AltoScreenFake::WIDTH);
  XCTAssertEqual(CGImageGetHeight(painted.CGImage), (size_t) AltoScreenFake::HEIGHT);
}

- (void)testPaintsA1BitBlackAndA0BitWhiteWithScanline0AtTheTop {
  AltoScreenFake screen;
  screen.draw(0, 0, LEFTMOST_AND_SECOND);
  AltoScreenImage                  image(&screen);
  const std::vector<unsigned char> points = grayPoints(image.paint());
  XCTAssertEqual(points[0], BLACK);
  XCTAssertEqual(points[1], BLACK);
  XCTAssertEqual(points[2], WHITE);
  XCTAssertEqual(points[AltoScreenFake::WIDTH], WHITE);
}

- (void)testKeepsAPaintedImageUnchangedWhenTheScreenIsPaintedAgain {
  AltoScreenFake screen;
  screen.draw(0, 0, LEFTMOST);
  AltoScreenImage image(&screen);
  UIImage*        first = image.paint();
  screen.draw(0, 0, 0);
  UIImage* second = image.paint();
  XCTAssertEqual(grayPoints(first)[0], BLACK);
  XCTAssertEqual(grayPoints(second)[0], WHITE);
}

@end
