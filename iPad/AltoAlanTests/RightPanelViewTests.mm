#import "MouseButtonListenerSpy.hpp"
#import "MouseButtonsView.h"
#import "RightPanelView.h"

#import <XCTest/XCTest.h>

static const CGRect RIGHT_PANEL = { { 0, 0 }, { 176, 1000 } };

@interface RightPanelViewTests : XCTestCase
@end

@implementation RightPanelViewTests {
  MouseButtonListenerSpy _listener;
  RightPanelView*        _view;
}

- (void)setUp {
  _view       = [[RightPanelView alloc] initWithListener:&_listener];
  _view.frame = RIGHT_PANEL;
  [_view layoutIfNeeded];
}

- (void)testShowsTheRunsButtonInAStripAcrossTheTop {
  XCTAssertEqualObjects([_view.runsButton titleForState:UIControlStateNormal], @"Runs");
  XCTAssertTrue([_view.subviews containsObject:_view.runsButton]);
  XCTAssertTrue(CGRectEqualToRect(_view.runsButton.frame, CGRectMake(8, 8, 160, 44)), @"%@", NSStringFromCGRect(_view.runsButton.frame));
}

- (void)testShowsTheMouseButtonsInAStripAcrossTheBottom {
  XCTAssertTrue(CGRectEqualToRect([self mouseButtons].frame, CGRectMake(0, 920, 176, 80)), @"%@", NSStringFromCGRect([self mouseButtons].frame));
}

- (UIView*)mouseButtons {
  for (UIView* view in _view.subviews) {
    if ([view isKindOfClass:MouseButtonsView.class]) {
      return view;
    }
  }
  return nil;
}

@end
