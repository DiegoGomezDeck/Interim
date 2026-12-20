#import "AltoScreenView.h"
#import "AltoViewController.h"
#import "EdgePanelsController.h"
#import "InfoView.h"
#import "InputDevices_iOS.hpp"

#import <XCTest/XCTest.h>

#include "Run.hpp"
#include "display/FrameBuffer.hpp"
#include "input/InputDevices.hpp"
#include "input/PacedInput.hpp"
#include "panels/Edge.hpp"
#include "screen/FrameBufferScreen.hpp"

#include <cmath>
#include <memory>

static const CGRect  IPAD_11_PRO_TALL = { { 0, 0 }, { 834, 1194 } };
static const CGRect  IPAD_11_PRO_WIDE = { { 0, 0 }, { 1194, 834 } };
static const CGRect  IPHONE_SE_WIDE   = { { 0, 0 }, { 667, 375 } };
static const CGFloat RIGHT_PANEL      = 360;
static const CGFloat ALTO_WIDTH       = 606;
static const CGFloat ALTO_HEIGHT      = 808;
static const CGFloat MARGIN           = 16;
static const CGFloat HALF_POINT       = 0.5;

static Run blankRun() {
  return Run("blank.json", "Blank", "", "", "", "Alto II XM", "1K", 042, "none", "", "", false, {}, {});
}

@interface AltoViewControllerInfoTests : XCTestCase
@end

@implementation AltoViewControllerInfoTests {
  FrameBuffer                        _frame;
  std::unique_ptr<FrameBufferScreen> _screen;
  InputDevices                       _devices;
  std::unique_ptr<PacedInput>        _paced;
  std::unique_ptr<InputDevices_iOS>  _input;
  AltoScreenView*                    _screenView;
  InfoView*                          _infoView;
  InfoView*                          _panelInfoView;
  AltoViewController*                _controller;
}

- (void)setUp {
  _screen        = std::make_unique<FrameBufferScreen>(&_frame);
  _paced         = std::make_unique<PacedInput>(&_devices);
  _input         = std::make_unique<InputDevices_iOS>(_paced.get());
  _screenView    = [[AltoScreenView alloc] initWithScreen:_screen.get()];
  _infoView      = [[InfoView alloc] initWithRun:blankRun()];
  _panelInfoView = [[InfoView alloc] initWithRun:blankRun()];
  _controller    = [[AltoViewController alloc] initWithScreenView:_screenView infoView:_infoView panelInfoView:_panelInfoView input:_input.get()];
}

- (void)testShowsTheRightPanelBesideTheScreenInLandscapeAndNoInfoAroundIt {
  [self layOutThePage:IPAD_11_PRO_WIDE];
  XCTAssertTrue([_controller.panels isOpenAtEdge:Edge::RIGHT]);
  XCTAssertTrue(CGRectEqualToRect([_controller.panels panelAtEdge:Edge::RIGHT].frame, CGRectMake(834, 0, RIGHT_PANEL, 834)));
  XCTAssertTrue(CGRectEqualToRect(_screenView.frame, CGRectMake(0, 0, 834, 834)), @"%@", NSStringFromCGRect(_screenView.frame));
  XCTAssertEqual(_infoView.alpha, 0);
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

- (void)testShowsTheInfoBelowThePixelPerfectScreenAtTheTopInPortrait {
  [self layOutThePage:IPAD_11_PRO_TALL];
  [_screenView showPixelPerfect];
  [_controller.view layoutIfNeeded];
  const CGFloat side   = [self wholePixels:834 / ALTO_WIDTH];
  const CGFloat bottom = ALTO_HEIGHT * side;
  XCTAssertEqual(_infoView.alpha, 1);
  [self checkInfoFrameIs:CGRectMake(MARGIN, bottom + MARGIN, 834 - 2 * MARGIN, 1194 - bottom - 2 * MARGIN)];
}

- (void)testHidesTheInfoWhenTheScreenLeavesNoRoomWorthUsing {
  [self layOutThePage:IPAD_11_PRO_TALL];
  XCTAssertEqual(_infoView.alpha, 0);
}

- (void)testHidesTheInfoWhenAPanelTakesTheRoomBelowTheScreen {
  [self layOutThePage:IPAD_11_PRO_TALL];
  [_screenView showPixelPerfect];
  [_controller.panels openAtEdge:Edge::BOTTOM];
  [_controller.view layoutIfNeeded];
  XCTAssertEqual(_infoView.alpha, 0);
}

- (void)testHidesTheInfoWhileTheRightPanelShowsIt {
  [self layOutThePage:IPAD_11_PRO_TALL];
  [_screenView showPixelPerfect];
  [_controller.panels openAtEdge:Edge::RIGHT];
  [_controller.view layoutIfNeeded];
  XCTAssertEqual(_infoView.alpha, 0);
}

- (void)testShowsTheInfoOverTheScreenViewAndUnderThePanels {
  [self layOutThePage:IPAD_11_PRO_WIDE];
  NSArray<UIView*>* views = _controller.view.subviews;
  XCTAssertGreaterThan([views indexOfObject:_infoView], [views indexOfObject:_screenView]);
  XCTAssertLessThan([views indexOfObject:_infoView], [views indexOfObject:[_controller.panels panelAtEdge:Edge::RIGHT]]);
  XCTAssertLessThan([views indexOfObject:_infoView], [views indexOfObject:[_controller.panels panelAtEdge:Edge::BOTTOM]]);
}

- (CGFloat)pixelsPerPoint {
  return _screenView.traitCollection.displayScale;
}

- (CGFloat)wholePixels:(CGFloat)points {
  return floor(points * [self pixelsPerPoint]) / [self pixelsPerPoint];
}

- (void)checkInfoFrameIs:(CGRect)expected {
  const CGRect frame = _infoView.frame;
  XCTAssertEqualWithAccuracy(CGRectGetMinX(frame), CGRectGetMinX(expected), HALF_POINT, @"%@", NSStringFromCGRect(frame));
  XCTAssertEqualWithAccuracy(CGRectGetMinY(frame), CGRectGetMinY(expected), HALF_POINT, @"%@", NSStringFromCGRect(frame));
  XCTAssertEqualWithAccuracy(CGRectGetWidth(frame), CGRectGetWidth(expected), HALF_POINT, @"%@", NSStringFromCGRect(frame));
  XCTAssertEqualWithAccuracy(CGRectGetHeight(frame), CGRectGetHeight(expected), HALF_POINT, @"%@", NSStringFromCGRect(frame));
}

- (void)layOutThePage:(CGRect)page {
  _controller.view.frame = page;
  [_controller.view layoutIfNeeded];
}

@end
