#import "AltoKeyListenerSpy.hpp"
#import "AltoKeyboardView.h"
#import "KeyboardPanelView.h"
#import "MouseButtonListenerSpy.hpp"
#import "MouseButtonsView.h"

#import <XCTest/XCTest.h>

#include <memory>
#include <string>
#include <vector>

static const CGRect KEYBOARD_PANEL = { { 0, 0 }, { 684, 256 } };

@interface KeyboardPanelViewTests : XCTestCase
@end

@implementation KeyboardPanelViewTests {
  std::shared_ptr<AltoKeyListenerSpy>     _keyListener;
  std::shared_ptr<MouseButtonListenerSpy> _mouseButtonListener;
  KeyboardPanelView*                      _view;
}

- (void)setUp {
  _keyListener         = std::make_shared<AltoKeyListenerSpy>();
  _mouseButtonListener = std::make_shared<MouseButtonListenerSpy>();
  _view                = [[KeyboardPanelView alloc] initWithKeyListener:_keyListener mouseButtonListener:_mouseButtonListener];
  _view.frame          = KEYBOARD_PANEL;
  [_view layoutIfNeeded];
}

- (void)testShowsPasteAtTheLeftOfTheRowAboveTheKeys {
  XCTAssertTrue([_view.subviews containsObject:_view.pasteButton]);
  XCTAssertEqualObjects([_view.pasteButton attributedTitleForState:UIControlStateNormal].string, @"Paste\ntext → Alto");
  XCTAssertTrue(CGRectEqualToRect(_view.pasteButton.frame, CGRectMake(4, 4, 96, 44)), @"%@", NSStringFromCGRect(_view.pasteButton.frame));
}

- (void)testShrinksTheCaptionOfPasteToFitTheNarrowerKeysOfAnIPhone {
  XCTAssertTrue(_view.pasteButton.titleLabel.adjustsFontSizeToFitWidth);
}

- (void)testHidesTypeRightOfPasteUntilARunOffersCommands {
  XCTAssertTrue([_view.subviews containsObject:_view.typeButton]);
  XCTAssertTrue(_view.typeButton.hidden);
  XCTAssertTrue(CGRectEqualToRect(_view.typeButton.frame, CGRectMake(124, 4, 96, 44)), @"%@", NSStringFromCGRect(_view.typeButton.frame));
}

- (void)testShowsTypeCaptionedWithWhatItTypesOnceOffered {
  [_view offerTypeTitled:@"Type" detail:@"resume xmsmall.boot"];
  XCTAssertFalse(_view.typeButton.hidden);
  XCTAssertEqualObjects([_view.typeButton attributedTitleForState:UIControlStateNormal].string, @"Type\nresume xmsmall.boot");
  XCTAssertTrue(_view.typeButton.titleLabel.adjustsFontSizeToFitWidth);
}

- (void)testHidesTypeAgainOnceWithdrawn {
  [_view offerTypeTitled:@"Type" detail:@"resume xmsmall.boot"];
  [_view withdrawType];
  XCTAssertTrue(_view.typeButton.hidden);
}

- (void)testShowsRedYellowAndBlueInTheRestOfTheRow {
  UIView* mouseButtons = [self subviewOfClass:MouseButtonsView.class];
  XCTAssertTrue(CGRectEqualToRect(mouseButtons.frame, CGRectMake(240, 0, 444, 52)), @"%@", NSStringFromCGRect(mouseButtons.frame));
}

- (void)testShowsTheAltoKeyboardUnderTheRow {
  UIView* keyboard = [self subviewOfClass:AltoKeyboardView.class];
  XCTAssertTrue(CGRectEqualToRect(keyboard.frame, CGRectMake(0, 52, 684, 204)), @"%@", NSStringFromCGRect(keyboard.frame));
}

- (void)testHoldsTheMouseButtonsForTheirListener {
  MouseButtonsView* mouseButtons = (MouseButtonsView*) [self subviewOfClass:MouseButtonsView.class];
  NSObject*         finger       = [[NSObject alloc] init];
  [mouseButtons touch:finger beganAt:CGPointMake(10, 26)];
  XCTAssertTrue(_mouseButtonListener->events() == std::vector<std::string>{ "RED down" });
}

- (void)testPressesTheAltoKeysForTheirListener {
  AltoKeyboardView* keyboard = (AltoKeyboardView*) [self subviewOfClass:AltoKeyboardView.class];
  NSObject*         finger   = [[NSObject alloc] init];
  [keyboard touch:finger beganAt:CGPointMake(20, 20)];
  XCTAssertTrue(_keyListener->events() == std::vector<AltoKeyEvent>{ AltoKeyEvent::down(AltoKey::ESC) });
}

- (UIView*)subviewOfClass:(Class)viewClass {
  for (UIView* view in _view.subviews) {
    if ([view isKindOfClass:viewClass]) {
      return view;
    }
  }
  return nil;
}

@end
