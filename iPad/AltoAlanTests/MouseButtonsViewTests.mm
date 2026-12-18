#import "MouseButtonListenerSpy.hpp"
#import "MouseButtonsView.h"

#import <XCTest/XCTest.h>

#include <string>
#include <vector>

static const CGRect  BUTTONS_PANEL = { { 0, 0 }, { 176, 1000 } };
static const CGPoint ON_RED        = { 10, 500 };
static const CGPoint ON_YELLOW     = { 88, 500 };
static const CGPoint ON_BLUE       = { 160, 500 };
static const CGPoint BETWEEN       = { 60, 500 };

using Events = std::vector<std::string>;

@interface TypedTouchFake : UITouch
@property(nonatomic) UITouchType touchType;
@property(nonatomic) CGPoint     location;
@end

@implementation TypedTouchFake

- (UITouchType)type {
  return self.touchType;
}

- (CGPoint)locationInView:(UIView*)view {
  return self.location;
}

@end

@interface MouseButtonsViewTests : XCTestCase
@end

@implementation MouseButtonsViewTests {
  MouseButtonListenerSpy _listener;
  MouseButtonsView*      _view;
}

- (void)setUp {
  _view       = [[MouseButtonsView alloc] initWithListener:&_listener];
  _view.frame = BUTTONS_PANEL;
  [_view layoutIfNeeded];
}

- (void)testShowsRedYellowAndBlueFromLeftToRight {
  NSArray<UIView*>*         buttons = [_view.subviews sortedArrayUsingComparator:^NSComparisonResult(UIView* one, UIView* other) {
    return [@(one.frame.origin.x) compare:@(other.frame.origin.x)];
  }];
  NSMutableArray<NSString*>* titles  = [NSMutableArray array];
  for (UIView* button in buttons) {
    [titles addObject:((UILabel*) button).text];
  }
  XCTAssertEqualObjects(titles, (@[ @"RED", @"YELLOW", @"BLUE" ]));
}

- (void)testListensToEveryFingerOnIt {
  XCTAssertTrue(_view.multipleTouchEnabled);
}

- (void)testHoldsTheButtonAFingerTouchesUntilItLifts {
  NSObject* finger = [[NSObject alloc] init];
  [_view touch:finger beganAt:ON_RED];
  XCTAssertTrue(_listener.events() == Events{ "RED down" });
  [_view touchEnded:finger];
  XCTAssertTrue(_listener.events() == (Events{ "RED down", "RED up" }));
}

- (void)testHoldsTwoButtonsTouchedByTwoFingersAtOnce {
  NSObject* first  = [[NSObject alloc] init];
  NSObject* second = [[NSObject alloc] init];
  [_view touch:first beganAt:ON_RED];
  [_view touch:second beganAt:ON_BLUE];
  [_view touchEnded:second];
  [_view touchEnded:first];
  XCTAssertTrue(_listener.events() == (Events{ "RED down", "BLUE down", "BLUE up", "RED up" }));
}

- (void)testHoldsTheButtonAFingerTouches {
  [self touchYellowWith:UITouchTypeDirect];
  XCTAssertTrue(_listener.events() == Events{ "YELLOW down" });
}

- (void)testLeavesAClickOfTheMouseToItsOwnButtons {
  [self touchYellowWith:UITouchTypeIndirectPointer];
  XCTAssertTrue(_listener.events().empty());
}

- (void)testHoldsNothingForAFingerBetweenTheButtons {
  NSObject* finger = [[NSObject alloc] init];
  [_view touch:finger beganAt:BETWEEN];
  [_view touchEnded:finger];
  XCTAssertTrue(_listener.events().empty());
}

- (void)touchYellowWith:(UITouchType)type {
  TypedTouchFake* touch = [[TypedTouchFake alloc] init];
  touch.touchType = type;
  touch.location  = ON_YELLOW;
  [_view touchesBegan:[NSSet setWithObject:touch] withEvent:nil];
}

@end
