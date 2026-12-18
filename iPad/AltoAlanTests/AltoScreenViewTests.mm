#import "AltoScreenFake.hpp"
#import "AltoScreenView.h"
#import "AltoViewController.h"

#import <XCTest/XCTest.h>

#include "FrameBufferScreen.hpp"
#include "display/FrameBuffer.hpp"

static const CGFloat ALTO_WIDTH  = 606;
static const CGFloat ALTO_HEIGHT = 808;
static const CGFloat HALF_POINT  = 0.5;

@interface AltoScreenViewTests : XCTestCase
@end

@implementation AltoScreenViewTests

- (void)testHasTheSizeOfTheAltoScreenAsItsIntrinsicContentSize {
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

- (void)testFillsTheWidthOfAnIPadFromTheTopAndLeavesTheRestToTheMouseButtons {
  [self checkFrameOnPageOfWidth:834 height:1194 is:CGRectMake(0, 0, 834, 1112)];
}

- (void)testLeavesRoomForTheMouseButtonsOnAPageWithTheProportionsOfTheAltoScreen {
  [self checkFrameOnPageOfWidth:1212 height:1616 is:CGRectMake(22.5, 0, 1167, 1556)];
}

- (void)checkFrameOnPageOfWidth:(CGFloat)width height:(CGFloat)height is:(CGRect)expected {
  const FrameBuffer       frame;
  const FrameBufferScreen screen(&frame);
  AltoScreenView*         view       = [[AltoScreenView alloc] initWithScreen:&screen];
  AltoViewController*     controller = [[AltoViewController alloc] initWithScreenView:view input:nullptr];
  controller.view.frame = CGRectMake(0, 0, width, height);
  [controller.view layoutIfNeeded];
  XCTAssertEqualWithAccuracy(CGRectGetMinX(view.frame), CGRectGetMinX(expected), HALF_POINT);
  XCTAssertEqualWithAccuracy(CGRectGetMinY(view.frame), CGRectGetMinY(expected), HALF_POINT);
  XCTAssertEqualWithAccuracy(CGRectGetWidth(view.frame), CGRectGetWidth(expected), HALF_POINT);
  XCTAssertEqualWithAccuracy(CGRectGetHeight(view.frame), CGRectGetHeight(expected), HALF_POINT);
}

@end
