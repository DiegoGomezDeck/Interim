#import "AltoScreenFake.hpp"
#import "AltoScreenView.h"
#import "AltoViewController.h"
#import "InfoView.h"
#import "InputDevices_iPad.hpp"
#import "EdgePanelsController.h"
#import "InputDevicesComparison.hpp"
#import "KeyboardPanelView.h"
#import "PasteboardTextSource.h"
#import "TextSourceFake.h"

#import <XCTest/XCTest.h>

#include "Edge.hpp"
#include "PacedInput.hpp"
#include "Run.hpp"
#include "input/AltoKey.hpp"
#include "input/InputDevices.hpp"
#include "input/InputPacer.hpp"

#include <memory>

static const int HOLD = (int) InputPacer::HOLD_CYCLES;

static Run blankRun() {
  return Run("blank.json", "Blank", "", "", "", "Alto II XM", "1K", "", "", false);
}

@interface AltoViewControllerPasteTests : XCTestCase
@end

@implementation AltoViewControllerPasteTests {
  AltoScreenFake                     _screen;
  InputDevices                       _devices;
  InputDevices                       _expected;
  std::unique_ptr<PacedInput>        _paced;
  std::unique_ptr<InputDevices_iPad> _input;
  AltoViewController*                _controller;
  TextSourceFake*                    _clipboard;
}

- (void)setUp {
  _paced                = std::make_unique<PacedInput>(&_devices);
  _input                = std::make_unique<InputDevices_iPad>(_paced.get());
  _controller           = [self makeController];
  _clipboard            = [[TextSourceFake alloc] init];
  _controller.clipboard = _clipboard;
}

- (AltoViewController*)makeController {
  return [[AltoViewController alloc] initWithScreenView:[[AltoScreenView alloc] initWithScreen:&_screen] infoView:[[InfoView alloc] initWithRun:blankRun()] panelInfoView:[[InfoView alloc] initWithRun:blankRun()] input:_input.get()];
}

- (void)testReadsTheGeneralPasteboardOfIPadOSUnlessToldOtherwise {
  XCTAssertTrue([[self makeController].clipboard isKindOfClass:[PasteboardTextSource class]]);
}

- (void)testTypesTheTextOfTheClipboardOnTheAlto {
  _clipboard.text = @"a";
  [_controller pasteFromClipboard];
  _paced->elapse(HOLD);
  _expected.keyDown(AltoKey::A);
  XCTAssertTrue(InputDevicesComparison::keyboardsReadAlike(_devices, _expected));
}

- (void)testTypesNothingWhenTheClipboardHoldsNoText {
  _clipboard.text = nil;
  [_controller pasteFromClipboard];
  _paced->elapse(HOLD);
  XCTAssertTrue(InputDevicesComparison::keyboardsReadAlike(_devices, _expected));
}

- (void)testTypesNothingWhenTheClipboardTextIsEmpty {
  _clipboard.text = @"";
  [_controller pasteFromClipboard];
  _paced->elapse(HOLD);
  XCTAssertTrue(InputDevicesComparison::keyboardsReadAlike(_devices, _expected));
}

- (void)testPastesWithCommandVOfAHardwareKeyboard {
  NSArray<UIKeyCommand*>* commands = _controller.keyCommands;
  XCTAssertEqual(commands.count, 1u);
  XCTAssertEqualObjects(commands.firstObject.input, @"v");
  XCTAssertEqual(commands.firstObject.modifierFlags, UIKeyModifierCommand);
  XCTAssertTrue(commands.firstObject.action == @selector(paste:));
}

- (void)testThePasteActionTypesTheTextOfTheClipboardOnTheAlto {
  _clipboard.text = @"a";
  [_controller paste:nil];
  _paced->elapse(HOLD);
  _expected.keyDown(AltoKey::A);
  XCTAssertTrue(InputDevicesComparison::keyboardsReadAlike(_devices, _expected));
}

- (void)testPasteInTheKeyboardPanelTypesTheTextOfTheClipboardOnTheAlto {
  _clipboard.text = @"a";
  [[self keyboardPanel].pasteButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  _paced->elapse(HOLD);
  _expected.keyDown(AltoKey::A);
  XCTAssertTrue(InputDevicesComparison::keyboardsReadAlike(_devices, _expected));
}

- (KeyboardPanelView*)keyboardPanel {
  [_controller.view layoutIfNeeded];
  for (UIView* view in [_controller.panels panelAtEdge:Edge::BOTTOM].subviews) {
    if ([view isKindOfClass:KeyboardPanelView.class]) {
      return (KeyboardPanelView*) view;
    }
  }
  return nil;
}

- (void)testCanPerformThePasteActionForTheMenuOfIPadOS {
  XCTAssertTrue([_controller canPerformAction:@selector(paste:) withSender:nil]);
}

@end
