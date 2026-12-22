#import "AltoScreenView.h"
#import "AltoViewController.h"
#import "EdgePanelsController.h"
#import "InfoView.h"
#import "InputDevices_iOS.hpp"
#import "RoomOfOneFake.hpp"

#import <XCTest/XCTest.h>

#include "BackgroundColor.hpp"
#include "Run.hpp"
#include "display/FrameBuffer.hpp"
#include "input/InputDevices.hpp"
#include "input/PacedInput.hpp"
#include "panels/Edge.hpp"
#include "screen/FrameBufferScreen.hpp"

#include <memory>

static const CGRect  IPAD_11_PRO_TALL = { { 0, 0 }, { 834, 1194 } };
static const CGRect  IPAD_11_PRO_WIDE = { { 0, 0 }, { 1194, 834 } };
static const CGRect  IPHONE_SE_WIDE   = { { 0, 0 }, { 667, 375 } };
static const CGFloat RIGHT_PANEL      = 360;

static Run blankRun() {
  return Run("blank.json", "Blank", "", "", "", "Alto II XM", "1K", 042, "none", "", "", false, false, {}, {}, BackgroundColor::BLACK);
}

@interface AltoViewControllerOrientationTests : XCTestCase
@end

@implementation AltoViewControllerOrientationTests {
  FrameBuffer                        _frame;
  std::unique_ptr<FrameBufferScreen> _screen;
  InputDevices                       _devices;
  std::unique_ptr<PacedInput>        _paced;
  std::unique_ptr<RoomOfOneFake>     _room;
  std::unique_ptr<InputDevices_iOS>  _input;
  AltoScreenView*                    _screenView;
  InfoView*                          _panelInfoView;
  AltoViewController*                _controller;
}

- (void)setUp {
  _screen        = std::make_unique<FrameBufferScreen>(&_frame);
  _paced         = std::make_unique<PacedInput>(&_devices);
  _room          = std::make_unique<RoomOfOneFake>(_paced.get());
  _input         = std::make_unique<InputDevices_iOS>(_room->focus(), _room->lock());
  _screenView    = [[AltoScreenView alloc] initWithScreen:_screen.get()];
  _panelInfoView = [[InfoView alloc] initWithRun:blankRun()];
  _controller    = [[AltoViewController alloc] initWithScreenView:_screenView panelInfoView:_panelInfoView input:_input.get()];
}

- (void)testShowsTheRightPanelBesideTheScreenInLandscape {
  [self layOutThePage:IPAD_11_PRO_WIDE];
  XCTAssertTrue([_controller.panels isOpenAtEdge:Edge::RIGHT]);
  XCTAssertTrue(CGRectEqualToRect([_controller.panels panelAtEdge:Edge::RIGHT].frame, CGRectMake(834, 0, RIGHT_PANEL, 834)));
  XCTAssertTrue(CGRectEqualToRect(_screenView.frame, CGRectMake(0, 0, 834, 834)), @"%@", NSStringFromCGRect(_screenView.frame));
}

- (void)testShowsTheRightPanelBesideTheScreenOnAnIPhoneInLandscape {
  [self layOutThePage:IPHONE_SE_WIDE];
  XCTAssertTrue(CGRectEqualToRect([_controller.panels panelAtEdge:Edge::RIGHT].frame, CGRectMake(667 - RIGHT_PANEL, 0, RIGHT_PANEL, 375)));
  XCTAssertTrue(CGRectEqualToRect(_screenView.frame, CGRectMake(0, 0, 667 - RIGHT_PANEL, 375)), @"%@", NSStringFromCGRect(_screenView.frame));
}

- (void)testGivesTheRightPanelBackOverTheScreenWhenTurnedToPortrait {
  [self layOutThePage:IPAD_11_PRO_WIDE];
  [self layOutThePage:IPAD_11_PRO_TALL];
  XCTAssertFalse([_controller.panels isOpenAtEdge:Edge::RIGHT]);
  XCTAssertTrue(CGRectEqualToRect(_screenView.frame, IPAD_11_PRO_TALL), @"%@", NSStringFromCGRect(_screenView.frame));
}

- (void)layOutThePage:(CGRect)page {
  _controller.view.frame = page;
  [_controller.view layoutIfNeeded];
}

@end
