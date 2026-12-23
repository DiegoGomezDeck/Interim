#import "AltoScreenFake.hpp"
#import "AltoScreenView.h"
#import "AltoViewController.h"
#import "InfoView.h"
#import "InputDevices_iOS.hpp"
#import "EdgePanelsController.h"
#import "InputDevicesComparison.hpp"
#import "KeyboardPanelView.h"
#import "PasteboardTextSource.h"
#import "RoomOfOneFake.hpp"
#import "TestRuns.hpp"
#import "TextSourceFake.h"

#import <XCTest/XCTest.h>

#include "RunCommand.hpp"
#include "input/AltoKey.hpp"
#include "input/InputDevices.hpp"
#include "input/InputPacer.hpp"
#include "input/PacedInput.hpp"
#include "panels/Edge.hpp"

#include <memory>
#include <vector>

static const int HOLD = (int) InputPacer::HOLD_CYCLES;

@interface AltoViewControllerPasteTests : XCTestCase
@end

@implementation AltoViewControllerPasteTests {
  AltoScreenFake                    _screen;
  InputDevices                      _devices;
  InputDevices                      _expected;
  std::unique_ptr<PacedInput>       _paced;
  std::unique_ptr<RoomOfOneFake>    _room;
  std::shared_ptr<InputDevices_iOS> _input;
  AltoViewController*               _controller;
  TextSourceFake*                   _clipboard;
}

- (void)setUp {
  _paced                = std::make_unique<PacedInput>(&_devices);
  _room                 = std::make_unique<RoomOfOneFake>(_paced.get());
  _input                = std::make_shared<InputDevices_iOS>(_room->focus(), _room->lock());
  _controller           = [self makeController];
  _clipboard            = [[TextSourceFake alloc] init];
  _controller.clipboard = _clipboard;
}

- (AltoViewController*)makeController {
  return [[AltoViewController alloc] initWithScreenView:[[AltoScreenView alloc] initWithScreen:&_screen] panelInfoView:[[InfoView alloc] initWithRun:TestRuns::blank()] input:_input];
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

- (void)testTypesTheTextOfAStepOfTheHelpOnTheAlto {
  [_controller typeText:@"a"];
  _paced->elapse(HOLD);
  _expected.keyDown(AltoKey::A);
  XCTAssertTrue(InputDevicesComparison::keyboardsReadAlike(_devices, _expected));
}

- (void)testTypesTheTextOfTheClipboardWhenNobodyElseKeepsItsInput {
  _clipboard.text = @"a";
  _input.reset();
  [_controller pasteFromClipboard];
  _paced->elapse(HOLD);
  _expected.keyDown(AltoKey::A);
  XCTAssertTrue(InputDevicesComparison::keyboardsReadAlike(_devices, _expected));
}

- (void)testTypesACommandOfTheRunWhenNobodyElseKeepsItsInput {
  [_controller offerCommands:std::vector<RunCommand>({ RunCommand("Answer", "a") })];
  _input.reset();
  [_controller typeCommandAt:0];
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

- (void)testHidesTypeWhenOfferedNoCommands {
  [_controller offerCommands:std::vector<RunCommand>()];
  XCTAssertTrue([self keyboardPanel].typeButton.hidden);
}

- (void)testTypeInTheKeyboardPanelTypesTheOneCommandOfTheRunAndReturnOnTheAlto {
  [_controller offerCommands:std::vector<RunCommand>({ RunCommand("Answer", "a") })];
  UIButton* type = [self keyboardPanel].typeButton;
  XCTAssertFalse(type.hidden);
  XCTAssertEqualObjects([type attributedTitleForState:UIControlStateNormal].string, @"Type\na");
  [type sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  _paced->elapse(HOLD);
  _expected.keyDown(AltoKey::A);
  XCTAssertTrue(InputDevicesComparison::keyboardsReadAlike(_devices, _expected));
}

- (void)testTypeOffersTheCommandsOfTheRunAsAMenuByLabelWithTheirTexts {
  [_controller offerCommands:std::vector<RunCommand>({ RunCommand("Answer the date", "12/18 1200"), RunCommand("Load the microcode", "@a") })];
  UIButton* type = [self keyboardPanel].typeButton;
  XCTAssertEqualObjects([type attributedTitleForState:UIControlStateNormal].string, @"Type\n2 commands");
  XCTAssertTrue(type.showsMenuAsPrimaryAction);
  XCTAssertEqual(type.menu.children.count, 2u);
  XCTAssertEqualObjects(type.menu.children[1].title, @"Load the microcode");
  XCTAssertEqualObjects(((UIAction*) type.menu.children[1]).subtitle, @"@a");
}

- (void)testTypesTheCommandChosenAndReturnOnTheAlto {
  [_controller offerCommands:std::vector<RunCommand>({ RunCommand("Answer the date", "12/18 1200"), RunCommand("Answer", "a") })];
  [_controller typeCommandAt:1];
  _paced->elapse(HOLD);
  _expected.keyDown(AltoKey::A);
  XCTAssertTrue(InputDevicesComparison::keyboardsReadAlike(_devices, _expected));
}

- (void)testOffersTheOneCommandOfAnotherRunInPlaceOfTheMenuOfTheFirst {
  [_controller offerCommands:std::vector<RunCommand>({ RunCommand("Answer the date", "12/18 1200"), RunCommand("Load the microcode", "@a") })];
  [_controller offerCommands:std::vector<RunCommand>({ RunCommand("Answer", "a") })];
  UIButton* type = [self keyboardPanel].typeButton;
  XCTAssertFalse(type.showsMenuAsPrimaryAction);
  XCTAssertNil(type.menu);
  XCTAssertEqualObjects([type attributedTitleForState:UIControlStateNormal].string, @"Type\na");
  XCTAssertEqual([type actionsForTarget:_controller forControlEvent:UIControlEventPrimaryActionTriggered].count, 1u);
}

- (void)testHidesTypeOnceOfferedNoCommandsAfterSome {
  [_controller offerCommands:std::vector<RunCommand>({ RunCommand("Answer", "a") })];
  [_controller offerCommands:std::vector<RunCommand>()];
  UIButton* type = [self keyboardPanel].typeButton;
  XCTAssertTrue(type.hidden);
  XCTAssertNil([type actionsForTarget:_controller forControlEvent:UIControlEventPrimaryActionTriggered]);
}

- (void)testCanPerformThePasteActionForTheMenuOfIPadOS {
  XCTAssertTrue([_controller canPerformAction:@selector(paste:) withSender:nil]);
}

@end
