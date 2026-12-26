#import "DesktopDither.h"

#import <XCTest/XCTest.h>

static const uint8_t B = 0;
static const uint8_t W = 255;

static const CGFloat HALF_THE_LIGHT = 0.5;
static const CGFloat ONE_GRAY_LEVEL = 0.005;

@interface DesktopDitherTests : XCTestCase
@end

@implementation DesktopDitherTests

- (void)testIsATileOfTwoByTwoPointsAtTheScaleOfTheDisplay {
  UIImage* tile = [DesktopDither tileAtScale:3];
  XCTAssertTrue(CGSizeEqualToSize(tile.size, CGSizeMake(2, 2)), @"%@", NSStringFromCGSize(tile.size));
  XCTAssertEqual(tile.scale, 3);
  XCTAssertEqual(CGImageGetWidth(tile.CGImage), 6);
  XCTAssertEqual(CGImageGetHeight(tile.CGImage), 6);
}

- (void)testChecksOnePointOfBlackAndOneOfWhiteWithNoGrayBetween {
  NSArray<NSNumber*>* expected = @[
    @(B), @(B), @(W), @(W),
    @(B), @(B), @(W), @(W),
    @(W), @(W), @(B), @(B),
    @(W), @(W), @(B), @(B),
  ];
  XCTAssertEqualObjects([self grayLevelsOf:[DesktopDither tileAtScale:2]], expected);
}

- (void)testRepeatsTheTileAsAPatternColor {
  XCTAssertTrue(CGColorGetPattern([DesktopDither colorAtScale:2].CGColor) != NULL);
}

- (void)testLooksFromAfarLikeAFlatGrayWithHalfTheLightOfWhite {
  CGColorSpaceRef light = CGColorSpaceCreateWithName(kCGColorSpaceLinearSRGB);
  CGColorRef      gray  = CGColorCreateCopyByMatchingToColorSpace(light, kCGRenderingIntentDefault, [DesktopDither flatGray].CGColor, NULL);
  XCTAssertTrue(CGColorGetPattern([DesktopDither flatGray].CGColor) == NULL);
  for (size_t i = 0; i < 3; i++) {
    XCTAssertEqualWithAccuracy(CGColorGetComponents(gray)[i], HALF_THE_LIGHT, ONE_GRAY_LEVEL);
  }
  CGColorRelease(gray);
  CGColorSpaceRelease(light);
}

- (NSArray<NSNumber*>*)grayLevelsOf:(UIImage*)image {
  const size_t    width   = CGImageGetWidth(image.CGImage);
  const size_t    height  = CGImageGetHeight(image.CGImage);
  NSMutableData*  pixels  = [NSMutableData dataWithLength:width * height];
  CGColorSpaceRef gray    = CGColorSpaceCreateDeviceGray();
  CGContextRef    context = CGBitmapContextCreate(pixels.mutableBytes, width, height, 8, width, gray, (CGBitmapInfo) kCGImageAlphaNone);
  CGContextDrawImage(context, CGRectMake(0, 0, (CGFloat) width, (CGFloat) height), image.CGImage);
  CGContextRelease(context);
  CGColorSpaceRelease(gray);
  NSMutableArray<NSNumber*>* levels = [NSMutableArray arrayWithCapacity:width * height];
  const uint8_t*             bytes  = (const uint8_t*) pixels.bytes;
  for (size_t i = 0; i < width * height; i++) {
    [levels addObject:@(bytes[i])];
  }
  return levels;
}

@end
