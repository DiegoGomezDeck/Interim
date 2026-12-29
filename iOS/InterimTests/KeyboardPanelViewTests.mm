#import "AltoKeyListenerSpy.hpp"
#import "AltoKeyboardView.h"
#import "CloseButton.h"
#import "KeyboardPanelView.h"
#import "LobbyPalette.h"
#import "MouseButtonListenerSpy.hpp"
#import "MouseButtonsView.h"

#import <XCTest/XCTest.h>

#include <memory>
#include <string>
#include <vector>

static const CGRect  KEYBOARD_PANEL = { { 0, 0 }, { 680, 256 } };
static const CGFloat ACCURACY       = 0.001;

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

- (void)testShowsTheButtonThatClosesThePanelAtTheLeftOfTheRowAboveTheKeys {
  XCTAssertEqualObjects(_view.closeButton.accessibilityLabel, @"Close");
  XCTAssertEqualObjects([_view.closeButton imageForState:UIControlStateNormal], [CloseButton blackDisc]);
  XCTAssertEqual(_view.closeButton.superview, _view);
  [self expect:_view.closeButton at:CGRectMake(4, 4, 74, 44)];
}

- (void)testShowsTheGroundOfItsPanel {
  XCTAssertNil(_view.backgroundColor);
}

- (void)testCaptionsPasteAndTypeInLightBlueOnBlack {
  [_view offerTypeTitled:@"Type" detail:@"@a"];
  for (UIButton* button in @[ _view.pasteButton, _view.typeButton ]) {
    NSAttributedString* caption = [button attributedTitleForState:UIControlStateNormal];
    XCTAssertEqualObjects(button.backgroundColor, LobbyPalette.background);
    XCTAssertEqualObjects([caption attribute:NSForegroundColorAttributeName atIndex:0 effectiveRange:nil], LobbyPalette.accent);
    XCTAssertEqualObjects([caption attribute:NSForegroundColorAttributeName atIndex:caption.length - 1 effectiveRange:nil], LobbyPalette.accent);
  }
}

- (void)testShowsPasteRightOfTheButtonThatClosesThePanel {
  XCTAssertTrue([_view.subviews containsObject:_view.pasteButton]);
  XCTAssertEqualObjects([_view.pasteButton attributedTitleForState:UIControlStateNormal].string, @"Paste\ntext → Alto");
  [self expect:_view.pasteButton at:CGRectMake(82, 4, 93.5, 44)];
}

- (void)testCaptionsPasteAndTypeWithOneWordOnANarrowPage {
  [_view offerTypeTitled:@"Type" detail:@"resume xmsmall.boot"];
  _view.frame = CGRectMake(0, 0, 440, 264);
  [_view layoutIfNeeded];
  XCTAssertEqualObjects([_view.pasteButton attributedTitleForState:UIControlStateNormal].string, @"Paste");
  XCTAssertEqualObjects([_view.typeButton attributedTitleForState:UIControlStateNormal].string, @"Type");
}

- (void)testHidesTypeRightOfPasteUntilARunOffersCommands {
  XCTAssertTrue([_view.subviews containsObject:_view.typeButton]);
  XCTAssertTrue(_view.typeButton.hidden);
  [self expect:_view.typeButton at:CGRectMake(199, 4, 93.5, 44)];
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

- (void)testShowsRedYellowAndBlueInTheRestOfTheRowAndTheAltoKeyboardUnderIt {
  UIView* mouseButtons = [self subviewOfClass:MouseButtonsView.class];
  [self expect:mouseButtons at:CGRectMake(312, 0, 368, 52)];
  UIView* keyboard = [self subviewOfClass:AltoKeyboardView.class];
  XCTAssertTrue(CGRectEqualToRect(keyboard.frame, CGRectMake(0, 52, 680, 204)), @"%@", NSStringFromCGRect(keyboard.frame));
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
  [keyboard touch:finger beganAt:CGPointMake(60, 20)];
  XCTAssertTrue(_keyListener->events() == std::vector<AltoKeyEvent>{ AltoKeyEvent::down(AltoKey::ESC) });
}

- (void)expect:(UIView*)view at:(CGRect)frame {
  XCTAssertEqualWithAccuracy(CGRectGetMinX(view.frame), CGRectGetMinX(frame), ACCURACY);
  XCTAssertEqualWithAccuracy(CGRectGetMinY(view.frame), CGRectGetMinY(frame), ACCURACY);
  XCTAssertEqualWithAccuracy(CGRectGetWidth(view.frame), CGRectGetWidth(frame), ACCURACY);
  XCTAssertEqualWithAccuracy(CGRectGetHeight(view.frame), CGRectGetHeight(frame), ACCURACY);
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
