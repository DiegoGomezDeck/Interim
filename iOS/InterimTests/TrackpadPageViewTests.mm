#import "InputDevicesComparison.hpp"
#import "MouseButtonsView.h"
#import "RoomOfOneFake.hpp"
#import "TrackpadPageView.h"
#import "TrackpadView.h"

#import <XCTest/XCTest.h>

#include "input/InputDevices.hpp"
#include "input/MouseButton.hpp"
#include "input/PacedInput.hpp"
#include "room/RoomInput.hpp"

#include <memory>

static const CGRect IPHONE_PAGE = { { 0, 0 }, { 440, 863 } };

@interface TrackpadPageViewTests : XCTestCase
@end

@implementation TrackpadPageViewTests {
  InputDevices                   _devices;
  std::unique_ptr<PacedInput>    _paced;
  std::unique_ptr<RoomOfOneFake> _room;
  std::shared_ptr<RoomInput>     _input;
  TrackpadPageView*              _page;
}

- (void)setUp {
  _paced      = std::make_unique<PacedInput>(&_devices);
  _room       = std::make_unique<RoomOfOneFake>(_paced.get());
  _input      = std::make_shared<RoomInput>(_room->focus(), _room->lock());
  _page       = [[TrackpadPageView alloc] initWithMouseButtonListener:_input];
  _page.frame = IPHONE_PAGE;
  [_page layoutIfNeeded];
}

- (void)testShowsTheMouseButtonsAndTheButtonOfThePanelUnderTheTrackpad {
  XCTAssertFalse(_page.mouseButtons.hidden);
  XCTAssertGreaterThan(CGRectGetMinY(_page.mouseButtons.frame), CGRectGetMaxY(_page.trackpad.frame));
  XCTAssertGreaterThan(CGRectGetMinX(_page.panelButton.frame), CGRectGetMaxX(_page.mouseButtons.frame));
}

- (void)testLeavesTheMouseButtonsToTheKeyboardWhileItIsOpen {
  const CGFloat height = CGRectGetHeight(_page.trackpad.frame);
  _page.showsMouseButtons = NO;
  [_page layoutIfNeeded];
  XCTAssertTrue(_page.mouseButtons.hidden);
  XCTAssertGreaterThan(CGRectGetHeight(_page.trackpad.frame), height);
}

- (void)testTakesThePageThatThePanelsLeaveFree {
  const CGRect free = CGRectMake(0, 0, 440, 600);
  XCTAssertTrue(CGRectEqualToRect([_page frameInPage:IPHONE_PAGE free:free], free));
}

- (void)testMovesTheMouseOneAndAHalfAltoPointsForEachPointOfTheFinger {
  XCTAssertEqual(_page.trackpad.altoPointsPerPoint, 1.5);
}

- (void)testItsButtonsPressThoseOfTheAlto {
  InputDevices redDown;
  redDown.mouseButtonDown(MouseButton::RED);
  [_page.mouseButtons touch:self beganAt:CGPointMake(20, 30)];
  XCTAssertTrue(InputDevicesComparison::buttonsReadAlike(_devices, redDown));
}

@end
