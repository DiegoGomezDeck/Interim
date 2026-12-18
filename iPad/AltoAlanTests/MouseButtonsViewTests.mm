#import "InputDevicesComparison.hpp"
#import "InputDevices_iPad.hpp"
#import "MouseButtonsView.h"

#import <XCTest/XCTest.h>

#include "PacedInput.hpp"
#include "input/InputDevices.hpp"
#include "input/MouseButton.hpp"

#include <memory>

static const NSUInteger YELLOW_INDEX = 1;

@interface TypedTouchFake : UITouch
@property(nonatomic) UITouchType touchType;
@end

@implementation TypedTouchFake

- (UITouchType)type {
  return self.touchType;
}

@end

@interface SingleTouchEventFake : UIEvent
@property(nonatomic) UITouch* touch;
@end

@implementation SingleTouchEventFake

- (UITouch*)_firstTouchForView:(UIView*)view {
  return self.touch;
}

@end

@interface MouseButtonsViewTests : XCTestCase
@end

@implementation MouseButtonsViewTests {
  InputDevices                       _devices;
  std::unique_ptr<PacedInput>        _paced;
  std::unique_ptr<InputDevices_iPad> _input;
  MouseButtonsView*                  _buttons;
}

- (void)setUp {
  _paced   = std::make_unique<PacedInput>(&_devices);
  _input   = std::make_unique<InputDevices_iPad>(_paced.get());
  _buttons = [[MouseButtonsView alloc] initWithInput:_input.get()];
}

- (void)testHoldsTheButtonAFingerTouches {
  InputDevices yellowDown;
  yellowDown.mouseButtonDown(MouseButton::YELLOW);
  [self touchYellowWith:UITouchTypeDirect];
  XCTAssertTrue(InputDevicesComparison::buttonsReadAlike(_devices, yellowDown));
}

- (void)testLeavesAClickOfTheMouseToItsOwnButtons {
  const InputDevices idle;
  [self touchYellowWith:UITouchTypeIndirectPointer];
  XCTAssertTrue(InputDevicesComparison::buttonsReadAlike(_devices, idle));
}

- (void)touchYellowWith:(UITouchType)type {
  TypedTouchFake* touch = [[TypedTouchFake alloc] init];
  touch.touchType = type;
  SingleTouchEventFake* event = [[SingleTouchEventFake alloc] init];
  event.touch = touch;
  [_buttons.arrangedSubviews[YELLOW_INDEX] touchesBegan:[NSSet setWithObject:touch] withEvent:event];
}

@end
