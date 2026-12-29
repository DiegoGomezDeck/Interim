#import "CloseButton.h"
#import "KeysetListenerSpy.hpp"
#import "KeysetView.h"
#import "LobbyPalette.h"
#import "PressedTime.h"
#import "TypedTouchFake.h"

#import <XCTest/XCTest.h>

#include <memory>
#include <string>
#include <vector>

static const CGRect     KEYSET_PANEL = { { 0, 0 }, { 276, 1000 } };
static const CGPoint    ON_KEY_0     = { 30, 500 };
static const CGPoint    ON_KEY_2     = { 140, 500 };
static const CGPoint    ON_KEY_4     = { 250, 500 };
static const NSUInteger KEYSET_KEYS  = 5;

using Events = std::vector<std::string>;

@interface KeysetViewTests : XCTestCase
@end

@implementation KeysetViewTests {
  std::shared_ptr<KeysetListenerSpy> _listener;
  KeysetView*                        _view;
}

- (void)setUp {
  _listener   = std::make_shared<KeysetListenerSpy>();
  _view       = [[KeysetView alloc] initWithListener:_listener];
  _view.frame = KEYSET_PANEL;
  [_view layoutIfNeeded];
}

- (void)testShowsTheFiveKeysFromKey0AtTheLeftToKey4AtTheRight {
  NSArray<UILabel*>*         keys   = [[self keys] sortedArrayUsingComparator:^NSComparisonResult(UIView* one, UIView* other) {
    return [@(one.frame.origin.x) compare:@(other.frame.origin.x)];
  }];
  NSMutableArray<NSString*>* labels = [NSMutableArray array];
  for (UILabel* key in keys) {
    [labels addObject:key.text];
  }
  XCTAssertEqual(keys.count, KEYSET_KEYS);
  XCTAssertEqualObjects(labels, (@[ @"0", @"1", @"2", @"3", @"4" ]));
}

- (void)testShowsTheButtonThatClosesItAtItsTopLeftOverTheKeys {
  XCTAssertEqualObjects(_view.closeButton.accessibilityLabel, @"Close");
  XCTAssertEqualObjects([_view.closeButton imageForState:UIControlStateNormal], [CloseButton blackDisc]);
  XCTAssertEqual(_view.closeButton.superview, _view);
  XCTAssertTrue(CGRectEqualToRect(_view.closeButton.frame, CGRectMake(8, 8, 44, 44)), @"%@", NSStringFromCGRect(_view.closeButton.frame));
  for (UILabel* key in [self keys]) {
    XCTAssertGreaterThanOrEqual(CGRectGetMinY(key.frame), CGRectGetMaxY(_view.closeButton.frame));
  }
}

- (void)testShowsTheButtonThatClosesItAtTheLeftOfItsKeysInARowAlongTheBottomOfThePage {
  _view.frame = CGRectMake(0, 0, 440, 80);
  [_view layoutIfNeeded];
  XCTAssertTrue(CGRectEqualToRect(_view.closeButton.frame, CGRectMake(8, 18, 44, 44)), @"%@", NSStringFromCGRect(_view.closeButton.frame));
  for (UILabel* key in [self keys]) {
    XCTAssertGreaterThanOrEqual(CGRectGetMinX(key.frame), CGRectGetMaxX(_view.closeButton.frame));
  }
}

- (void)testListensToEveryFingerOnIt {
  XCTAssertTrue(_view.multipleTouchEnabled);
}

- (void)testHoldsTheKeyAFingerTouchesUntilItLifts {
  NSObject* finger = [[NSObject alloc] init];
  [_view touch:finger beganAt:ON_KEY_2];
  XCTAssertTrue(_listener->events() == Events{ "KEY_2 down" });
  [_view touchEnded:finger];
  XCTAssertTrue(_listener->events() == (Events{ "KEY_2 down", "KEY_2 up" }));
}

- (void)testHoldsAChordOfKeysTouchedBySeveralFingersAtOnce {
  NSObject* first  = [[NSObject alloc] init];
  NSObject* second = [[NSObject alloc] init];
  NSObject* third  = [[NSObject alloc] init];
  [_view touch:first beganAt:ON_KEY_0];
  [_view touch:second beganAt:ON_KEY_2];
  [_view touch:third beganAt:ON_KEY_4];
  [_view touchEnded:second];
  [_view touchEnded:first];
  [_view touchEnded:third];
  XCTAssertTrue(_listener->events() == (Events{ "KEY_0 down", "KEY_2 down", "KEY_4 down", "KEY_2 up", "KEY_0 up", "KEY_4 up" }));
}

- (void)testShowsTheGroundOfItsPanel {
  XCTAssertNil(_view.backgroundColor);
}

- (void)testNumbersItsWhiteKeysInBlack {
  for (UILabel* key in [self keys]) {
    XCTAssertEqualObjects(key.backgroundColor, UIColor.whiteColor);
    XCTAssertEqualObjects(key.textColor, LobbyPalette.background);
  }
}

- (void)testShowsTheKeysItHoldsInLightBlueLongEnoughToBeSeen {
  NSObject* finger = [[NSObject alloc] init];
  [_view touch:finger beganAt:ON_KEY_2];
  XCTAssertEqualObjects([self keyAt:ON_KEY_2].backgroundColor, LobbyPalette.accent);
  XCTAssertEqualObjects([self keyAt:ON_KEY_0].backgroundColor, UIColor.whiteColor);
  [_view touchEnded:finger];
  XCTAssertEqualObjects([self keyAt:ON_KEY_2].backgroundColor, LobbyPalette.accent);
  [PressedTime letItPass];
  XCTAssertEqualObjects([self keyAt:ON_KEY_2].backgroundColor, UIColor.whiteColor);
}

- (void)testHoldsTheKeyAFingerTouches {
  [self touchKey2With:UITouchTypeDirect];
  XCTAssertTrue(_listener->events() == Events{ "KEY_2 down" });
}

- (void)testLeavesAClickOfTheMouseToItsOwnButtons {
  [self touchKey2With:UITouchTypeIndirectPointer];
  XCTAssertTrue(_listener->events().empty());
}

- (void)touchKey2With:(UITouchType)type {
  TypedTouchFake* touch = [[TypedTouchFake alloc] init];
  touch.touchType = type;
  touch.location  = ON_KEY_2;
  [_view touchesBegan:[NSSet setWithObject:touch] withEvent:nil];
}

- (NSArray<UILabel*>*)keys {
  NSMutableArray<UILabel*>* keys = [NSMutableArray array];
  for (UIView* view in _view.subviews) {
    if ([view isKindOfClass:UILabel.class]) {
      [keys addObject:(UILabel*) view];
    }
  }
  return keys;
}

- (UILabel*)keyAt:(CGPoint)point {
  for (UILabel* key in [self keys]) {
    if (CGRectContainsPoint(key.frame, point)) {
      return key;
    }
  }
  return nil;
}

@end
