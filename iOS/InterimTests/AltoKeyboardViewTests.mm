#import "AltoKeyListenerSpy.hpp"
#import "AltoKeyboardView.h"

#import <XCTest/XCTest.h>

#include <memory>
#include <vector>

static const CGRect     KEYBOARD_PANEL = { { 0, 0 }, { 684, 204 } };
static const CGPoint    ON_A           = { 100, 100 };
static const CGPoint    ON_LEFT_SHIFT  = { 50, 140 };
static const CGPoint    ON_BLANK_TOP   = { 660, 20 };
static const CGPoint    ON_SWAT        = { 660, 140 };
static const CGPoint    ON_ABORT       = { 600, 180 };
static const CGPoint    BETWEEN_KEYS   = { 42, 20 };
static const NSUInteger ALTO_KEYS      = 61;
static const NSUInteger ABORT          = 1;

using Events = std::vector<AltoKeyEvent>;

@interface AltoKeyboardViewTests : XCTestCase
@end

@implementation AltoKeyboardViewTests {
  std::shared_ptr<AltoKeyListenerSpy> _listener;
  AltoKeyboardView*                   _view;
}

- (void)setUp {
  _listener   = std::make_shared<AltoKeyListenerSpy>();
  _view       = [[AltoKeyboardView alloc] initWithListener:_listener];
  _view.frame = KEYBOARD_PANEL;
  [_view layoutIfNeeded];
}

- (void)testShowsAKeyCapForEachOfTheAltosKeysTheBlankOnesTooAndAbort {
  XCTAssertEqual(_view.subviews.count, ALTO_KEYS + ABORT);
  XCTAssertNotNil([self keyCapAt:ON_BLANK_TOP]);
  XCTAssertEqual([self keyCapAt:ON_BLANK_TOP].text.length, (NSUInteger) 0);
}

- (void)testLabelsEachKeyCapAsTheAltosKey {
  XCTAssertEqualObjects([self keyCapAt:ON_A].text, @"A");
  XCTAssertEqualObjects([self keyCapAt:ON_LEFT_SHIFT].text, @"SHIFT");
}

- (void)testLabelsTheBottomBlankKeySwatInRed {
  UILabel* swat = [self keyCapAt:ON_SWAT];
  CGFloat  red, green, blue, alpha;
  XCTAssertEqualObjects(swat.text, @"SWAT");
  XCTAssertTrue([swat.textColor getRed:&red green:&green blue:&blue alpha:&alpha]);
  XCTAssertEqual(red, (CGFloat) 1);
  XCTAssertLessThan(green, 0.5);
  XCTAssertLessThan(blue, 0.5);
  XCTAssertEqualObjects([self keyCapAt:ON_A].textColor, UIColor.whiteColor);
}

- (void)testCaptionsAbortWithTheChordItHolds {
  XCTAssertEqualObjects([self keyCapAt:ON_ABORT].text, @"Abort\nleft ⇧ + SWAT");
}

- (void)testHoldsLeftShiftAndSwatWhileAFingerHoldsAbort {
  NSObject* finger = [[NSObject alloc] init];
  [_view touch:finger beganAt:ON_ABORT];
  [_view touchEnded:finger];
  XCTAssertTrue(_listener->events() == (Events{
    AltoKeyEvent::down(AltoKey::SHIFT_LEFT), AltoKeyEvent::down(AltoKey::BLANK_BOTTOM),
    AltoKeyEvent::up(AltoKey::BLANK_BOTTOM), AltoKeyEvent::up(AltoKey::SHIFT_LEFT)
  }));
}

- (void)testHighlightsAbortAndTheKeysItHoldsWhileAFingerHoldsIt {
  NSObject* finger = [[NSObject alloc] init];
  UIColor*  idle   = [self keyCapAt:ON_ABORT].backgroundColor;
  UIColor*  shift  = [self keyCapAt:ON_LEFT_SHIFT].backgroundColor;
  [_view touch:finger beganAt:ON_ABORT];
  XCTAssertNotEqualObjects([self keyCapAt:ON_ABORT].backgroundColor, idle);
  XCTAssertNotEqualObjects([self keyCapAt:ON_LEFT_SHIFT].backgroundColor, shift);
  [_view touchEnded:finger];
  XCTAssertEqualObjects([self keyCapAt:ON_ABORT].backgroundColor, idle);
}

- (void)testListensToEveryFingerOnIt {
  XCTAssertTrue(_view.multipleTouchEnabled);
}

- (void)testHoldsTheKeyAFingerTouchesUntilItLifts {
  NSObject* finger = [[NSObject alloc] init];
  [_view touch:finger beganAt:ON_A];
  XCTAssertTrue(_listener->events() == Events{ AltoKeyEvent::down(AltoKey::A) });
  [_view touchEnded:finger];
  XCTAssertTrue(_listener->events() == (Events{ AltoKeyEvent::down(AltoKey::A), AltoKeyEvent::up(AltoKey::A) }));
}

- (void)testHoldsShiftAndALetterTouchedByTwoFingersAtOnce {
  NSObject* shift  = [[NSObject alloc] init];
  NSObject* letter = [[NSObject alloc] init];
  [_view touch:shift beganAt:ON_LEFT_SHIFT];
  [_view touch:letter beganAt:ON_A];
  [_view touchEnded:letter];
  [_view touchEnded:shift];
  XCTAssertTrue(_listener->events() == (Events{
    AltoKeyEvent::down(AltoKey::SHIFT_LEFT), AltoKeyEvent::down(AltoKey::A),
    AltoKeyEvent::up(AltoKey::A), AltoKeyEvent::up(AltoKey::SHIFT_LEFT)
  }));
}

- (void)testHighlightsAKeyCapWhileItsKeyIsHeld {
  NSObject* finger = [[NSObject alloc] init];
  UIColor*  idle   = [self keyCapAt:ON_A].backgroundColor;
  [_view touch:finger beganAt:ON_A];
  XCTAssertNotEqualObjects([self keyCapAt:ON_A].backgroundColor, idle);
  XCTAssertEqualObjects([self keyCapAt:ON_LEFT_SHIFT].backgroundColor, idle);
  [_view touchEnded:finger];
  XCTAssertEqualObjects([self keyCapAt:ON_A].backgroundColor, idle);
}

- (void)testHoldsNothingForAFingerBetweenTheKeys {
  NSObject* finger = [[NSObject alloc] init];
  [_view touch:finger beganAt:BETWEEN_KEYS];
  [_view touchEnded:finger];
  XCTAssertTrue(_listener->events().empty());
}

- (UILabel*)keyCapAt:(CGPoint)point {
  for (UIView* keyCap in _view.subviews) {
    if (CGRectContainsPoint(keyCap.frame, point)) {
      return (UILabel*) keyCap;
    }
  }
  return nil;
}

@end
