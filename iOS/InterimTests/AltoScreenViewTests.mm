#import "AltoScreenFake.hpp"
#import "AltoScreenView.h"

#import <XCTest/XCTest.h>

#include "display/FrameBuffer.hpp"
#include "screen/FrameBufferScreen.hpp"

#include <memory>
#include <vector>

static const CGFloat        ALTO_WIDTH          = 606;
static const CGFloat        ALTO_HEIGHT         = 808;
static const CGFloat        ALTO_POINT_ROOM     = 834 / ALTO_WIDTH;
static const CGFloat        HALF_POINT          = 0.5;
static const CGFloat        ROUNDING            = 0.001;
static const CGRect         IPAD_11_PAGE        = { { 0, 0 }, { 834, 1134 } };
static const CGRect         IPAD_11_PRO_PAGE    = { { 0, 0 }, { 834, 1194 } };
static const CGRect         IPAD_MINI_PAGE      = { { 0, 0 }, { 744, 1133 } };
static const CGRect         JUST_ABOVE_THE_ALTO = { { 0, 0 }, { 634, 1134 } };
static const unsigned char  BLACK               = 0;
static const unsigned char  WHITE               = 255;
static const unsigned short ALTERNATE_POINTS    = 0125252;
static const NSTimeInterval SLIDE_SECONDS       = 0.25;

@interface AltoScreenViewTests : XCTestCase
@end

@implementation AltoScreenViewTests {
  FrameBuffer                        _frame;
  std::unique_ptr<FrameBufferScreen> _screen;
  AltoScreenView*                    _view;
}

- (void)setUp {
  for (int scanline = 0; scanline < FrameBuffer::HEIGHT; scanline++) {
    for (int word = 0; word < FrameBuffer::SCANLINE_WORDS; word++) {
      _frame.drawWord(scanline, word, ALTERNATE_POINTS);
    }
  }
  _screen     = std::make_unique<FrameBufferScreen>(&_frame);
  _view       = [[AltoScreenView alloc] initWithScreen:_screen.get()];
  _view.frame = IPAD_11_PAGE;
}

- (void)testShowsNothingUntilAskedToShowTheFrame {
  const AltoScreenFake screen;
  AltoScreenView*      view = [[AltoScreenView alloc] initWithScreen:&screen];
  XCTAssertNil(view.screenLayer.contents);
  [view showFrame];
  XCTAssertEqual(CGImageGetWidth((__bridge CGImageRef) view.screenLayer.contents), (size_t) AltoScreenFake::WIDTH);
}

- (void)testShowsAFrameItPaintedOnTheThreadOfTheAltosLaneWhenTheMainThreadShowsIt {
  const AltoScreenFake screen;
  AltoScreenView*      view = [[AltoScreenView alloc] initWithScreen:&screen];
  __block UIImage*     frame = nil;
  dispatch_sync(dispatch_get_global_queue(QOS_CLASS_USER_INTERACTIVE, 0), ^{
    frame = [view paintFrame];
  });
  XCTAssertNil(view.screenLayer.contents);
  [view showPaintedFrame:frame];
  XCTAssertEqual(CGImageGetWidth((__bridge CGImageRef) view.screenLayer.contents), (size_t) AltoScreenFake::WIDTH);
}

- (void)testFillsItsWidthAtFirstInTheProportionsOfTheAltoScreenCentred {
  _view.frame = IPAD_MINI_PAGE;
  [_view layoutIfNeeded];
  [self checkScreenFrameIs:CGRectMake(0, 70.5, 744, 992)];
}

- (void)testShowsTheButtonThatPowersTheAltoOnInTheMiddleOfItsScreenOnlyWhileItIsOff {
  [_view layoutIfNeeded];
  XCTAssertTrue(_view.powerOnButton.hidden);
  [_view showPower:NO];
  XCTAssertFalse(_view.powerOnButton.hidden);
  XCTAssertEqualObjects([_view.powerOnButton titleForState:UIControlStateNormal], @"Power on");
  XCTAssertEqualWithAccuracy(CGRectGetMidX(_view.powerOnButton.frame), CGRectGetMidX(_view.screenLayer.frame), ROUNDING);
  XCTAssertEqualWithAccuracy(CGRectGetMidY(_view.powerOnButton.frame), CGRectGetMidY(_view.screenLayer.frame), ROUNDING);
  [_view showPower:YES];
  XCTAssertTrue(_view.powerOnButton.hidden);
}

- (void)testAnswersTheFrameItShowsPointForPoint {
  XCTAssertNil(_view.shownFrame);
  [_view showFrame];
  XCTAssertEqual(CGImageGetWidth(_view.shownFrame.CGImage), (size_t) ALTO_WIDTH);
  XCTAssertEqual(CGImageGetHeight(_view.shownFrame.CGImage), (size_t) ALTO_HEIGHT);
}

- (void)checkTheBorderIsOutsideTheScreenBy:(CGFloat)thickness {
  const CGRect border = _view.borderLayer.frame;
  const CGRect around = CGRectInset(_view.screenLayer.frame, -thickness, -thickness);
  XCTAssertEqualWithAccuracy(CGRectGetMinX(border), CGRectGetMinX(around), ROUNDING);
  XCTAssertEqualWithAccuracy(CGRectGetMinY(border), CGRectGetMinY(around), ROUNDING);
  XCTAssertEqualWithAccuracy(CGRectGetWidth(border), CGRectGetWidth(around), ROUNDING);
  XCTAssertEqualWithAccuracy(CGRectGetHeight(border), CGRectGetHeight(around), ROUNDING);
}

- (void)testDrawsNoBorderAtFirst {
  [_view layoutIfNeeded];
  XCTAssertEqual(_view.borderLayer.borderWidth, 0);
}

- (void)testDrawsAThinGrayBorderJustOutsideTheScreenWhenAsked {
  [_view showBorder:YES];
  [_view layoutIfNeeded];
  XCTAssertEqual(_view.borderLayer.borderWidth, 1);
  XCTAssertTrue(CGColorEqualToColor(_view.borderLayer.borderColor, UIColor.grayColor.CGColor));
  [self checkTheBorderIsOutsideTheScreenBy:1];
  [_view showBorder:NO];
  XCTAssertEqual(_view.borderLayer.borderWidth, 0);
}

- (void)testDrawsABorderOfTheChosenColorTwiceAsThickJustOutsideTheScreen {
  [_view showBorderOf:UIColor.whiteColor];
  [_view layoutIfNeeded];
  XCTAssertEqual(_view.borderLayer.borderWidth, 2);
  XCTAssertTrue(CGColorEqualToColor(_view.borderLayer.borderColor, UIColor.whiteColor.CGColor));
  [self checkTheBorderIsOutsideTheScreenBy:2];
}

- (void)testShowsEachAltoPointAsWholePixelsCentredWhenPixelPerfect {
  [_view showPixelPerfect];
  [_view layoutIfNeeded];
  const CGFloat side = floor(ALTO_POINT_ROOM * _view.traitCollection.displayScale) / _view.traitCollection.displayScale;
  [self checkScreenFrameIs:CGRectMake((834 - ALTO_WIDTH * side) / 2, (1134 - ALTO_HEIGHT * side) / 2, ALTO_WIDTH * side, ALTO_HEIGHT * side)];
}

- (void)testFillsItsWidthAgainAfterPixelPerfect {
  _view.frame = IPAD_MINI_PAGE;
  [_view showPixelPerfect];
  [_view layoutIfNeeded];
  [_view showAntialiased];
  [_view layoutIfNeeded];
  [self checkScreenFrameIs:CGRectMake(0, 70.5, 744, 992)];
}

- (void)testShowsEachAltoPointAsWholePixelsCentredWhenItsFillIsLessThanATenthAboveThem {
  _view.frame = JUST_ABOVE_THE_ALTO;
  [_view layoutIfNeeded];
  [self checkScreenFrameIs:CGRectMake(14, 163, ALTO_WIDTH, ALTO_HEIGHT)];
  XCTAssertFalse(_view.screenLayer.shouldRasterize);
}

- (void)testDrawsOnlyBlackAndWhitePixelsWhenItsFillIsLessThanATenthAboveWholePixels {
  _view.frame = JUST_ABOVE_THE_ALTO;
  XCTAssertEqual([self grayPixelsOnTheDisplay:@"whole-pixel-fill"], 0);
}

- (void)testDrawsOnlyBlackAndWhitePixelsWhenPixelPerfect {
  [_view showPixelPerfect];
  XCTAssertEqual([self grayPixelsOnTheDisplay:@"pixel-perfect"], 0);
}

- (void)testSmoothsTheEdgesOfTheAltoPointsWhenAntialiased {
  _view.frame = IPAD_MINI_PAGE;
  [_view showAntialiased];
  XCTAssertGreaterThan([self grayPixelsOnTheDisplay:@"antialiased"], 0);
}

- (void)testTellsHowManyAltoPointsAPointOfTheIPadIs {
  _view.frame = IPAD_MINI_PAGE;
  [_view layoutIfNeeded];
  XCTAssertEqualWithAccuracy(_view.altoPointsPerPoint, ALTO_WIDTH / 744, 0.001);
}

- (void)testTakesAllThePageThePanelsLeaveFreeWhenAntialiased {
  const CGRect free = CGRectMake(0, 0, 634, 1194);
  XCTAssertTrue(CGRectEqualToRect([_view frameInPage:IPAD_11_PRO_PAGE free:free], free));
}

- (void)testKeepsItsSizeOnTheWholePageCentredInThePageThePanelsLeaveFreeWhenPixelPerfect {
  [_view showPixelPerfect];
  const CGRect frame = [_view frameInPage:IPAD_11_PRO_PAGE free:CGRectMake(0, 0, 820, 1194)];
  XCTAssertTrue(CGSizeEqualToSize(frame.size, IPAD_11_PRO_PAGE.size), @"%@", NSStringFromCGRect(frame));
  XCTAssertEqualWithAccuracy(CGRectGetMidX(frame), 410, HALF_POINT);
  XCTAssertEqualWithAccuracy(CGRectGetMidY(frame), 597, HALF_POINT);
}

- (void)testAsksItsSuperviewToPlaceItAgainWhenItsScalingChanges {
  UIView* page = [[UIView alloc] initWithFrame:IPAD_11_PRO_PAGE];
  [page addSubview:_view];
  [page layoutIfNeeded];
  [_view showPixelPerfect];
  XCTAssertTrue(page.layer.needsLayout);
  [page layoutIfNeeded];
  [_view showAntialiased];
  XCTAssertTrue(page.layer.needsLayout);
}

- (void)testShrinksAlongWithItsFrameWhenTheFrameChangesInAnAnimation {
  UIWindow* window = [self windowShowingTheView];
  [_view layoutIfNeeded];
  [CATransaction flush];
  [UIView animateWithDuration:SLIDE_SECONDS animations:^{
    self->_view.frame = CGRectMake(0, 0, 634, 1134);
    [self->_view layoutIfNeeded];
  }];
  XCTAssertNotNil([_view.screenLayer animationForKey:@"transform"]);
  XCTAssertNotNil([_view.screenLayer animationForKey:@"position"]);
  window.hidden = YES;
}

- (void)testChangesAtOnceWhenTheFrameChangesOutsideAnAnimation {
  UIWindow* window = [self windowShowingTheView];
  [_view layoutIfNeeded];
  [CATransaction flush];
  _view.frame = CGRectMake(0, 0, 634, 1134);
  [_view layoutIfNeeded];
  XCTAssertNil([_view.screenLayer animationForKey:@"transform"]);
  window.hidden = YES;
}

- (UIWindow*)windowShowingTheView {
  UIWindowScene* scene  = (UIWindowScene*) UIApplication.sharedApplication.connectedScenes.anyObject;
  UIWindow*      window = [[UIWindow alloc] initWithWindowScene:scene];
  window.hidden = NO;
  [window addSubview:_view];
  return window;
}

- (void)checkScreenFrameIs:(CGRect)expected {
  const CGRect frame = _view.screenLayer.frame;
  XCTAssertEqualWithAccuracy(CGRectGetMinX(frame), CGRectGetMinX(expected), HALF_POINT);
  XCTAssertEqualWithAccuracy(CGRectGetMinY(frame), CGRectGetMinY(expected), HALF_POINT);
  XCTAssertEqualWithAccuracy(CGRectGetWidth(frame), CGRectGetWidth(expected), HALF_POINT);
  XCTAssertEqualWithAccuracy(CGRectGetHeight(frame), CGRectGetHeight(expected), HALF_POINT);
}

- (int)grayPixelsOnTheDisplay:(NSString*)name {
  UIWindowScene* scene  = (UIWindowScene*) UIApplication.sharedApplication.connectedScenes.anyObject;
  UIWindow*      window = [[UIWindow alloc] initWithWindowScene:scene];
  window.hidden = NO;
  [window addSubview:_view];
  [_view showFrame];
  [_view layoutIfNeeded];
  UIGraphicsImageRenderer* renderer = [[UIGraphicsImageRenderer alloc] initWithBounds:_view.bounds];
  UIImage*                 display  = [renderer imageWithActions:^(UIGraphicsImageRendererContext* context) {
    [self->_view drawViewHierarchyInRect:self->_view.bounds afterScreenUpdates:YES];
  }];
  XCTAttachment* attachment = [XCTAttachment attachmentWithImage:display];
  attachment.name     = name;
  attachment.lifetime = XCTAttachmentLifetimeKeepAlways;
  [self addAttachment:attachment];
  return [self grayPixelsOfTheMiddleRowOf:display.CGImage];
}

- (int)grayPixelsOfTheMiddleRowOf:(CGImageRef)image {
  const size_t               width   = CGImageGetWidth(image);
  const size_t               height  = CGImageGetHeight(image);
  std::vector<unsigned char> pixels(width * height);
  CGColorSpaceRef            gray    = CGColorSpaceCreateDeviceGray();
  CGContextRef               context = CGBitmapContextCreate(pixels.data(), width, height, 8, width, gray, (CGBitmapInfo) kCGImageAlphaNone);
  CGContextDrawImage(context, CGRectMake(0, 0, (CGFloat) width, (CGFloat) height), image);
  CGContextRelease(context);
  CGColorSpaceRelease(gray);
  int grays  = 0;
  int blacks = 0;
  for (size_t x = 0; x < width; x++) {
    const unsigned char pixel = pixels[width * (height / 2) + x];
    grays  += pixel != BLACK && pixel != WHITE ? 1 : 0;
    blacks += pixel == BLACK ? 1 : 0;
  }
  XCTAssertGreaterThan(blacks, 0);
  return grays;
}

@end
