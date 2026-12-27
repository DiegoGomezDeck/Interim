#import "AltoKeyListenerSpy.hpp"
#import "AltoKeyboardView.h"
#import "LobbyPalette.h"
#import "PressedTime.h"

#import <XCTest/XCTest.h>

#include <memory>
#include <vector>

static const CGRect     KEYBOARD_PANEL = { { 0, 0 }, { 680, 204 } };
static const CGPoint    ON_A           = { 125, 100 };
static const CGPoint    ON_LEFT_SHIFT  = { 80, 140 };
static const CGPoint    ON_BLANK_TOP   = { 655, 60 };
static const CGPoint    ON_SWAT        = { 610, 140 };
static const CGPoint    ON_SPACE       = { 300, 180 };
static const CGPoint    ON_ABORT       = { 600, 180 };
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

- (void)testShowsTheKeysThatPrintInBlackOnWhiteAndTheSpecialOnesInWhiteOnBlack {
  [self expectKeyCapAt:ON_A color:UIColor.whiteColor text:LobbyPalette.background];
  [self expectKeyCapAt:ON_SPACE color:UIColor.whiteColor text:LobbyPalette.background];
  [self expectKeyCapAt:ON_LEFT_SHIFT color:LobbyPalette.background text:UIColor.whiteColor];
  [self expectKeyCapAt:ON_BLANK_TOP color:LobbyPalette.background text:UIColor.whiteColor];
}

- (void)testLabelsTheBottomBlankKeySwatInTheRedOfTheWarnings {
  XCTAssertEqualObjects([self keyCapAt:ON_SWAT].text, @"SWAT");
  [self expectKeyCapAt:ON_SWAT color:LobbyPalette.background text:LobbyPalette.danger];
}

- (void)testShowsAbortInBlackOnTheRedOfTheWarnings {
  UILabel* abort = [self keyCapAt:ON_ABORT];
  XCTAssertEqualObjects(abort.backgroundColor, LobbyPalette.danger);
  XCTAssertEqualObjects([abort.attributedText attribute:NSForegroundColorAttributeName atIndex:0 effectiveRange:nil], LobbyPalette.background);
}

- (void)expectKeyCapAt:(CGPoint)point color:(UIColor*)color text:(UIColor*)textColor {
  XCTAssertEqualObjects([self keyCapAt:point].backgroundColor, color);
  XCTAssertEqualObjects([self keyCapAt:point].textColor, textColor);
}

- (void)testCaptionsAbortWithTheChordItHolds {
  XCTAssertEqualObjects([self keyCapAt:ON_ABORT].text, @"Abort\nleft ⇧ + SWAT");
}

- (void)testHighlightsAbortAndTheKeysItHoldsWhileAFingerHoldsIt {
  NSObject* finger = [[NSObject alloc] init];
  [_view touch:finger beganAt:ON_ABORT];
  XCTAssertEqualObjects([self keyCapAt:ON_ABORT].backgroundColor, LobbyPalette.accent);
  [self expectKeyCapAt:ON_LEFT_SHIFT color:LobbyPalette.accent text:LobbyPalette.background];
  [self expectKeyCapAt:ON_SWAT color:LobbyPalette.accent text:LobbyPalette.background];
  [_view touchEnded:finger];
  [PressedTime letItPass];
  XCTAssertEqualObjects([self keyCapAt:ON_ABORT].backgroundColor, LobbyPalette.danger);
  [self expectKeyCapAt:ON_SWAT color:LobbyPalette.background text:LobbyPalette.danger];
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

- (void)testShowsAKeyCapInLightBlueWhileItsKeyIsHeldLongEnoughToBeSeen {
  NSObject* finger = [[NSObject alloc] init];
  [_view touch:finger beganAt:ON_A];
  [self expectKeyCapAt:ON_A color:LobbyPalette.accent text:LobbyPalette.background];
  [self expectKeyCapAt:ON_LEFT_SHIFT color:LobbyPalette.background text:UIColor.whiteColor];
  [_view touchEnded:finger];
  [self expectKeyCapAt:ON_A color:LobbyPalette.accent text:LobbyPalette.background];
  [PressedTime letItPass];
  [self expectKeyCapAt:ON_A color:UIColor.whiteColor text:LobbyPalette.background];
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
