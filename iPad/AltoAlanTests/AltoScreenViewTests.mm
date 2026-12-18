#import "AltoScreenFake.hpp"
#import "AltoScreenView.h"
#import "AltoViewController.h"

#import <XCTest/XCTest.h>

#include "FrameBufferScreen.hpp"
#include "display/FrameBuffer.hpp"

static const CGFloat ALTO_WIDTH  = 606;
static const CGFloat ALTO_HEIGHT = 808;

@interface AltoScreenViewTests : XCTestCase
@end

@implementation AltoScreenViewTests

- (void)testIsOnePointForEachPointOfTheAltoScreen {
  const FrameBuffer       frame;
  const FrameBufferScreen screen(&frame);
  AltoScreenView*         view = [[AltoScreenView alloc] initWithScreen:&screen];
  XCTAssertEqual(view.intrinsicContentSize.width, ALTO_WIDTH);
  XCTAssertEqual(view.intrinsicContentSize.height, ALTO_HEIGHT);
}

- (void)testMagnifiesWithTheNearestPixel {
  const AltoScreenFake screen;
  AltoScreenView*      view = [[AltoScreenView alloc] initWithScreen:&screen];
  XCTAssertEqualObjects(view.layer.magnificationFilter, kCAFilterNearest);
}

- (void)testShowsNothingUntilAskedToShowTheFrame {
  const AltoScreenFake screen;
  AltoScreenView*      view = [[AltoScreenView alloc] initWithScreen:&screen];
  XCTAssertNil(view.layer.contents);
  [view showFrame];
  XCTAssertEqual(CGImageGetWidth((__bridge CGImageRef) view.layer.contents), (size_t) AltoScreenFake::WIDTH);
}

- (void)testIsCenteredOnThePortraitPageOnWholePoints {
  const CGRect            portrait = CGRectMake(0, 0, 834, 1210);
  const CGRect            centered = CGRectMake(114, 201, ALTO_WIDTH, ALTO_HEIGHT);
  const FrameBuffer       frame;
  const FrameBufferScreen screen(&frame);
  AltoScreenView*         view       = [[AltoScreenView alloc] initWithScreen:&screen];
  AltoViewController*     controller = [[AltoViewController alloc] initWithScreenView:view];
  controller.view.frame = portrait;
  [controller.view layoutIfNeeded];
  XCTAssertTrue(CGRectEqualToRect(view.frame, centered), @"%@", NSStringFromCGRect(view.frame));
}

@end
