#import "InfoView.h"
#import "MouseButtonsView.h"
#import "RightPanelView.h"

#import <XCTest/XCTest.h>

#include "Run.hpp"

static const CGRect RIGHT_PANEL = { { 0, 0 }, { 176, 1000 } };

static Run blankRun() {
  return Run("blank.json", "Blank", "", "", "", "Alto II XM", "1K", 042, "none", "", "", false, false, {}, {});
}

@interface RightPanelViewTests : XCTestCase
@end

@implementation RightPanelViewTests {
  InfoView*       _infoView;
  RightPanelView* _view;
}

- (void)setUp {
  _infoView   = [[InfoView alloc] initWithRun:blankRun()];
  _view       = [[RightPanelView alloc] initWithInfoView:_infoView];
  _view.frame = RIGHT_PANEL;
  [_view layoutIfNeeded];
}

- (void)testShowsTheRunsButtonInAStripAcrossTheTop {
  XCTAssertEqualObjects([_view.runsButton titleForState:UIControlStateNormal], @"Runs");
  XCTAssertTrue([_view.subviews containsObject:_view.runsButton]);
  XCTAssertTrue(CGRectEqualToRect(_view.runsButton.frame, CGRectMake(8, 8, 160, 44)), @"%@", NSStringFromCGRect(_view.runsButton.frame));
}

- (void)testLeavesTheMouseButtonsToTheKeyboardPanel {
  XCTAssertNil([self mouseButtons]);
}

- (void)testShowsTheInfoOfTheRunUnderTheRunsButtonDownToTheBottom {
  XCTAssertEqual(_infoView.superview, _view);
  XCTAssertTrue(CGRectEqualToRect(_infoView.frame, CGRectMake(8, 60, 160, 932)), @"%@", NSStringFromCGRect(_infoView.frame));
}

- (void)testLetsThePanelShowThroughTheInfoOfTheRun {
  XCTAssertEqual(CGColorGetAlpha(_infoView.backgroundColor.CGColor), 0);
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
