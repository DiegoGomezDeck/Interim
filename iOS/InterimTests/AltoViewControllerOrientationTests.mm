#import "AltoScreenView.h"
#import "AltoViewController.h"
#import "EdgePanelsController.h"
#import "InfoView.h"
#import "RoomOfOneFake.hpp"
#import "TestRuns.hpp"

#import <XCTest/XCTest.h>

#include "display/FrameBuffer.hpp"
#include "input/InputDevices.hpp"
#include "input/PacedInput.hpp"
#include "panels/Edge.hpp"
#include "room/RoomInput.hpp"
#include "screen/FrameBufferScreen.hpp"

#include <memory>
#include <utility>

static const CGRect  IPAD_11_PRO_WIDE = { { 0, 0 }, { 1194, 834 } };
static const CGRect  IPAD_11_PRO_TALL = { { 0, 0 }, { 834, 1194 } };
static const CGFloat HOME_INDICATOR   = 20;
static const CGRect  IPHONE_SE_WIDE   = { { 0, 0 }, { 667, 375 } };

@interface AltoViewControllerOrientationTests : XCTestCase
@end

@implementation AltoViewControllerOrientationTests {
  FrameBuffer                        _frame;
  std::unique_ptr<FrameBufferScreen> _screen;
  InputDevices                       _devices;
  std::unique_ptr<PacedInput>        _paced;
  std::unique_ptr<RoomOfOneFake>     _room;
  std::shared_ptr<RoomInput>         _input;
  AltoScreenView*                    _screenView;
  InfoView*                          _panelInfoView;
  AltoViewController*                _controller;
}

- (void)setUp {
  _screen        = std::make_unique<FrameBufferScreen>(&_frame);
  _paced         = std::make_unique<PacedInput>(&_devices);
  _room          = std::make_unique<RoomOfOneFake>(_paced.get());
  _input         = std::make_shared<RoomInput>(_room->focus(), _room->lock());
  _screenView    = [[AltoScreenView alloc] initWithScreen:_screen.get()];
  _panelInfoView = [[InfoView alloc] initWithRun:TestRuns::blank()];
  _controller    = [[AltoViewController alloc] initWithScreenView:_screenView panelInfoView:_panelInfoView input:_input];
}

- (void)testLeavesTheScreenTheWholePageInLandscapeWithTheRightPanelClosedOrOverIt {
  for (const auto& [page, rightPanel] : { std::pair<CGRect, CGFloat>(IPAD_11_PRO_WIDE, 417), std::pair<CGRect, CGFloat>(IPHONE_SE_WIDE, 337.5) }) {
    [self setUp];
    [self layOutThePage:page];
    XCTAssertFalse([_controller.panels isOpenAtEdge:Edge::RIGHT]);
    XCTAssertTrue(CGRectEqualToRect(_screenView.frame, page), @"%@", NSStringFromCGRect(_screenView.frame));
    [_controller.panels openAtEdge:Edge::RIGHT];
    [_controller.view layoutIfNeeded];
    XCTAssertEqual(CGRectGetMinX([_controller.panels panelAtEdge:Edge::RIGHT].frame), page.size.width - rightPanel);
    XCTAssertTrue(CGRectEqualToRect(_screenView.frame, page), @"%@", NSStringFromCGRect(_screenView.frame));
  }
}

- (void)testGivesTheScreenTheWholeHeightOverTheHomeIndicatorInLandscapeAndInPortrait {
  _controller.additionalSafeAreaInsets = UIEdgeInsetsMake(0, 0, HOME_INDICATOR, 0);
  UIWindow* window                     = [[UIWindow alloc] initWithFrame:IPAD_11_PRO_WIDE];
  window.rootViewController            = _controller;
  window.hidden                        = NO;
  [self layOutThePage:IPAD_11_PRO_WIDE];
  XCTAssertLessThan(CGRectGetMaxY(_controller.panels.pageRect), CGRectGetMaxY(IPAD_11_PRO_WIDE));
  XCTAssertEqual(CGRectGetMaxY(_screenView.frame), CGRectGetMaxY(IPAD_11_PRO_WIDE));
  [self layOutThePage:IPAD_11_PRO_TALL];
  XCTAssertLessThan(CGRectGetMaxY(_controller.panels.pageRect), CGRectGetMaxY(IPAD_11_PRO_TALL));
  XCTAssertEqual(CGRectGetMaxY(_screenView.frame), CGRectGetMaxY(IPAD_11_PRO_TALL));
  window.hidden = YES;
}

- (void)layOutThePage:(CGRect)page {
  _controller.view.frame = page;
  [_controller.view layoutIfNeeded];
}

@end
