#import "AltoCardView.h"
#import "AltoScreenFake.hpp"
#import "AltoScreenView.h"
#import "AltoSpeedView.h"
#import "AltoTitleView.h"
#import "AudioSinkSpy.hpp"
#import "FocusableMachineSpy.hpp"
#import "InfoView.h"
#import "PageGeometry.hpp"
#import "PanelPartView.h"
#import "RoomPalette.h"
#import "RoomSchematicView.h"
#import "AltoDrawingView.h"
#import "CableSignalView.h"
#import "DeviceLightsView.h"
#import "DrawnDevicesView.h"
#import "HelpPlacesView.h"
#import "PrintTrayView.h"
#import "RoomScreensView.h"
#import "TestRuns.hpp"
#import "TileButton.h"

#import <XCTest/XCTest.h>

#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"
#include "Room.hpp"
#include "RoomMachine.hpp"
#include "RunJSON.hpp"
#include "room/AltoLights.hpp"
#include "room/DrawingColors.hpp"
#include "room/RoomFocus.hpp"
#include "room/RoomStage.hpp"
#include "room/RoomStop.hpp"
#include "room/ScreenPlacement.hpp"

#include <memory>

static const PageSize ALTO_SCREEN(606, 808);
static const CGRect   IPAD_11_PAGE  = { { 0, 0 }, { 1194, 834 } };
static const CGRect   FREE_OF_PANEL = { { 40, 0 }, { 1154, 600 } };
static const CGRect   UNDER_KEYS    = { { 0, 0 }, { 1194, 200 } };
static const CGFloat  ROUNDING      = 0.01;

@interface SpreadFake : UIPinchGestureRecognizer
@property(nonatomic) CGFloat                  scaleNow;
@property(nonatomic) CGPoint                  middle;
@property(nonatomic) UIGestureRecognizerState stateNow;
@end

@implementation SpreadFake

- (CGFloat)scale {
  return self.scaleNow;
}

- (CGPoint)locationInView:(UIView*)view {
  return self.middle;
}

- (UIGestureRecognizerState)state {
  return self.stateNow;
}

@end

@interface TouchOnAView : UITouch
@property(nonatomic) UIView* touched;
@end

@implementation TouchOnAView

- (UIView*)view {
  return self.touched;
}

@end

@interface RoomScreensFocusRecorder : NSObject <RoomScreensViewDelegate>

@property(nonatomic, readonly) NSInteger changes;
@property(nonatomic, readonly) NSNumber* opened;
@property(nonatomic, readonly) NSNumber* power;
@property(nonatomic, readonly) NSInteger poweredMachine;

@end

@implementation RoomScreensFocusRecorder

- (void)roomScreensDidChangeFocus:(RoomScreensView*)roomScreens {
  _changes++;
}

- (void)roomScreens:(RoomScreensView*)roomScreens willOpenCard:(AltoCardView*)card ofMachine:(NSInteger)machine {
  _opened = @(machine);
}

- (void)roomScreens:(RoomScreensView*)roomScreens didAskForPower:(BOOL)on ofMachine:(NSInteger)machine {
  _power          = @(on);
  _poweredMachine = machine;
}

@end

@interface RoomScreensViewTests : XCTestCase
@end

@implementation RoomScreensViewTests {
  FocusableMachineSpy        _first;
  FocusableMachineSpy        _second;
  AudioSinkSpy               _speaker;
  std::unique_ptr<RoomFocus> _focus;
  std::shared_ptr<RoomStage> _stage;
  AltoScreenFake             _screen;
  AltoScreenView*            _firstScreen;
  AltoScreenView*            _secondScreen;
  AltoCardView*              _firstCard;
  AltoCardView*              _secondCard;
  RoomScreensFocusRecorder*  _recorder;
  RoomScreensView*           _view;
}

- (void)setUp {
  _focus         = std::make_unique<RoomFocus>(std::vector<FocusableMachine*>{ &_first, &_second }, &_speaker);
  _stage         = std::make_shared<RoomStage>(_focus.get(), 2, ALTO_SCREEN);
  _firstScreen   = [[AltoScreenView alloc] initWithScreen:&_screen];
  _secondScreen  = [[AltoScreenView alloc] initWithScreen:&_screen];
  _firstCard     = [[AltoCardView alloc] initWithLabel:@"101 Alto II XM" run:TestRuns::blank() alone:NO];
  _secondCard    = [[AltoCardView alloc] initWithLabel:@"102 Alto II XM" run:TestRuns::blank() alone:NO];
  _recorder      = [[RoomScreensFocusRecorder alloc] init];
  _view          = [[RoomScreensView alloc] initWithScreenViews:@[_firstScreen, _secondScreen] titles:@[[[AltoTitleView alloc] initWithLabel:@"101 Alto II XM"], [[AltoTitleView alloc] initWithLabel:@"102 Alto II XM"]] cards:@[_firstCard, _secondCard] stage:_stage];
  _view.delegate = _recorder;
  _view.frame    = IPAD_11_PAGE;
  [_view layoutIfNeeded];
}

- (void)testShowsTheScreenOfEveryAltoOfTheRoom {
  XCTAssertEqual(_firstScreen.superview, _view);
  XCTAssertEqual(_secondScreen.superview, _view);
}

- (void)wireTheRoom {
  const std::vector<RoomMachine> machines({ RoomMachine("101", TestRuns::printing(), true), RoomMachine("102", TestRuns::printingOnHyType(), true) });
  _stage->wire(RoomWiring::of(Room("Wired", "", "", "", false, {}, "", "", machines, {})));
}

- (RoomSchematicView*)schematicView {
  for (UIView* view in _view.subviews) {
    if ([view isKindOfClass:RoomSchematicView.class]) {
      return (RoomSchematicView*) view;
    }
  }
  return nil;
}

- (void)testDrawsTheCableAndTheDevicesUnderTheScreensUntilAskedNotTo {
  XCTAssertFalse(_view.offersWiring);
  [self wireTheRoom];
  XCTAssertTrue(_view.offersWiring);
  [_view layoutIfNeeded];
  XCTAssertTrue(_view.showsWiring);
  XCTAssertEqualObjects(self.schematicView.deviceNames, (@[@"Dover", @"HyType"]));
  XCTAssertEqualObjects(self.schematicView.accessibilityLabel, @"Ethernet, Dover, HyType");
  XCTAssertFalse(self.schematicView.userInteractionEnabled);
  XCTAssertEqual(_view.subviews.firstObject, self.schematicView);
  _view.showsWiring = NO;
  [_view layoutIfNeeded];
  XCTAssertEqualObjects(self.schematicView.deviceNames, @[]);
}

- (AltoDrawingView*)drawingView {
  for (UIView* view in _view.subviews) {
    if ([view isKindOfClass:AltoDrawingView.class]) {
      return (AltoDrawingView*) view;
    }
  }
  return nil;
}

- (void)testDrawsEachAltoAroundItsSmallerScreenOnceAskedTo {
  const CGFloat width = CGRectGetWidth(_firstScreen.frame);
  XCTAssertEqual(self.drawingView.boxCount, (NSUInteger) 0);
  XCTAssertFalse(self.drawingView.userInteractionEnabled);
  _view.portrait = AltoPortrait::WHOLE;
  [_view layoutIfNeeded];
  XCTAssertGreaterThan(self.drawingView.boxCount, (NSUInteger) 0);
  XCTAssertLessThan(CGRectGetWidth(_firstScreen.frame), width);
  [self checkScreen:_firstScreen isAt:_stage->placement().frameOf(0)];
  _view.portrait = AltoPortrait::SCREEN;
  [_view layoutIfNeeded];
  XCTAssertEqual(self.drawingView.boxCount, (NSUInteger) 0);
  XCTAssertEqualWithAccuracy(CGRectGetWidth(_firstScreen.frame), width, 0.01);
}

- (NSUInteger)lampsOfColor:(int)color {
  NSUInteger lamps = 0;
  for (const DrawnBox& box : _stage->drawing()) {
    lamps += box.color() == color ? 1 : 0;
  }
  return lamps;
}

- (void)testDarkensTheLampsOfTheDrawnDrivesOfAnAltoWhileItIsOff {
  _view.portrait = AltoPortrait::WHOLE;
  [_view layoutIfNeeded];
  XCTAssertEqual([self lampsOfColor:DrawingColors::WHITE], (NSUInteger) 2);
  [_secondScreen showPower:NO];
  [_view layoutIfNeeded];
  XCTAssertEqual([self lampsOfColor:DrawingColors::WHITE], (NSUInteger) 1);
  [_secondScreen showPower:YES];
  [_view layoutIfNeeded];
  XCTAssertEqual([self lampsOfColor:DrawingColors::WHITE], (NSUInteger) 2);
}

- (DrawnDevicesView*)devicesView {
  for (UIView* view in _view.subviews) {
    if ([view isKindOfClass:DrawnDevicesView.class]) {
      return (DrawnDevicesView*) view;
    }
  }
  return nil;
}

- (void)testDrawsTheDevicesWithEachDrawnAltoAndAsIconsByItsScreen {
  [self wireTheRoom];
  [_view layoutIfNeeded];
  XCTAssertEqualObjects(self.devicesView.deviceNames, @[]);
  XCTAssertFalse(self.devicesView.userInteractionEnabled);
  _view.portrait = AltoPortrait::WITH_KEYBOARD;
  [_view layoutIfNeeded];
  XCTAssertEqualObjects(self.devicesView.deviceNames, (@[@"Dover", @"HyType"]));
  XCTAssertEqualObjects(self.devicesView.accessibilityLabel, @"Dover, HyType");
  XCTAssertEqualObjects(self.schematicView.deviceNames, @[]);
  _view.showsWiring = NO;
  [_view layoutIfNeeded];
  XCTAssertEqualObjects(self.devicesView.deviceNames, @[]);
}

- (void)testAsksForTheHelpOfTheDrawnKeyboardOrMouseTouchedAndLeavesTheFocusWhereItWas {
  NSMutableArray<NSString*>* asked = [NSMutableArray array];
  _view.helpPlacesView.helpListener = ^(NSString* section) {
    [asked addObject:section];
  };
  XCTAssertEqualObjects(_view.helpPlacesView.buttons, @[]);
  _view.portrait = AltoPortrait::WITH_KEYBOARD;
  [_view layoutIfNeeded];
  NSArray<UIButton*>*      buttons = _view.helpPlacesView.buttons;
  const std::optional<int> focused = _stage->focused();
  XCTAssertEqual(buttons.count, (NSUInteger) 4);
  XCTAssertEqualObjects(buttons.lastObject.accessibilityLabel, @"How to use the keyboard");
  [buttons[2] sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  [buttons[3] sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertEqualObjects(asked, (@[@"mouse", @"keyboard"]));
  XCTAssertTrue(_stage->focused() == focused);
}

- (void)testAsksForTheHelpOfTheCableAndOfTheDeviceTouched {
  NSMutableArray<NSString*>* asked = [NSMutableArray array];
  _view.helpPlacesView.helpListener = ^(NSString* section) {
    [asked addObject:section];
  };
  [self wireTheRoom];
  [_view layoutIfNeeded];
  NSArray<UIButton*>* buttons = _view.helpPlacesView.buttons;
  XCTAssertEqualObjects([buttons valueForKey:@"accessibilityLabel"], (@[@"About the Ethernet", @"About the Dover", @"About the HyType"]));
  for (UIButton* button in buttons) {
    [button sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  }
  XCTAssertEqualObjects(asked, (@[@"ethernet", @"printers", @"printers"]));
}

- (RoomScreensView*)viewOfTwoPrinters {
  _firstCard  = [[AltoCardView alloc] initWithLabel:@"101 Alto II XM" run:TestRuns::printing() alone:NO];
  _secondCard = [[AltoCardView alloc] initWithLabel:@"102 Alto II XM" run:TestRuns::printingOnHyType() alone:NO];
  _view       = [[RoomScreensView alloc] initWithScreenViews:@[_firstScreen, _secondScreen] titles:@[[[AltoTitleView alloc] initWithLabel:@"101 Alto II XM"], [[AltoTitleView alloc] initWithLabel:@"102 Alto II XM"]] cards:@[_firstCard, _secondCard] stage:_stage];
  _view.frame = IPAD_11_PAGE;
  [self wireTheRoom];
  [_view layoutIfNeeded];
  return _view;
}

- (void)testAsksForTheHelpOfAPrinterAtOnceOnlyWhileItHasNoSheets {
  NSMutableArray<NSString*>* asked    = [NSMutableArray array];
  HelpPlacesView*            places   = self.viewOfTwoPrinters.helpPlacesView;
  UIGraphicsImageRenderer*   renderer = [[UIGraphicsImageRenderer alloc] initWithSize:CGSizeMake(100, 130)];
  places.helpListener = ^(NSString* section) {
    [asked addObject:section];
  };
  [places touchPrinterOf:0 from:_view];
  [places touchPrinterOf:1 from:_view];
  XCTAssertEqualObjects(asked, (@[@"printers", @"printers"]));
  for (AltoCardView* card in @[_firstCard, _secondCard]) {
    [card.printTrayView addPage:[renderer imageWithActions:^(UIGraphicsImageRendererContext* context) {
    }]];
  }
  [places touchPrinterOf:0 from:_view];
  [places touchPrinterOf:1 from:_view];
  XCTAssertEqual(asked.count, (NSUInteger) 2);
}

- (void)testTakesATouchOnTheDrawnKeyboardFromTheTapOfTheRoomAndOnlyThere {
  TouchOnAView* touch = [[TouchOnAView alloc] init];
  _view.portrait      = AltoPortrait::WITH_KEYBOARD;
  [_view layoutIfNeeded];
  UIButton* keyboard = _view.helpPlacesView.buttons.lastObject;
  touch.touched      = keyboard;
  for (UIGestureRecognizer* recognizer in _view.gestureRecognizers) {
    const BOOL isTap = [recognizer isKindOfClass:UITapGestureRecognizer.class];
    XCTAssertEqual([recognizer.delegate gestureRecognizer:recognizer shouldReceiveTouch:touch], !isTap);
  }
  XCTAssertEqual([_view hitTest:keyboard.center withEvent:nil], keyboard);
  XCTAssertNotEqual([_view hitTest:CGPointMake(1, 1) withEvent:nil], _view.helpPlacesView);
}

- (CableSignalView*)signalView {
  for (UIView* view in _view.subviews) {
    if ([view isKindOfClass:CableSignalView.class]) {
      return (CableSignalView*) view;
    }
  }
  return nil;
}

- (void)testLightsTheLineOfTheCableWhileAPacketGoesByAndInRedWithACollision {
  DeviceLightsView* const first  = [[DeviceLightsView alloc] initWithFrame:CGRectZero];
  DeviceLightsView* const second = [[DeviceLightsView alloc] initWithFrame:CGRectZero];
  AltoLights              sending;
  AltoLights              colliding;
  sending.show(AltoLights::TRANSCEIVER, DeviceWork::GIVING_OUT);
  colliding.show(AltoLights::TRANSCEIVER, DeviceWork::COLLIDING);
  _view.lightsViews = @[first, second];
  XCTAssertFalse(self.signalView.lit);
  [first showWork:sending];
  XCTAssertTrue(self.signalView.lit);
  XCTAssertEqualObjects(self.signalView.color, [RoomPalette colorOf:DrawingColors::INCOMING]);
  [second showWork:colliding];
  XCTAssertEqualObjects(self.signalView.color, [RoomPalette colorOf:DrawingColors::CLASHING]);
  [first showWork:AltoLights()];
  XCTAssertTrue(self.signalView.lit);
  [second showWork:AltoLights()];
  XCTAssertFalse(self.signalView.lit);
}

- (void)testLightsTheDevicesOfEachAltoAtWorkUnderItsScreen {
  const Run               sounding = RunJSON::read("sounding.json", "{\"drive0\": null, \"utilityPort\": \"loudspeaker\"}");
  DeviceLightsView* const first    = [[DeviceLightsView alloc] initWithFrame:CGRectZero];
  DeviceLightsView* const second   = [[DeviceLightsView alloc] initWithFrame:CGRectZero];
  AltoLights              work;
  work.show(AltoLights::LOUDSPEAKER, DeviceWork::TAKING_IN);
  _stage->wire(RoomWiring::of(Room("Sounding", "", "", "", false, {}, "", "", { RoomMachine("101", TestRuns::blank(), true), RoomMachine("102", sounding, true) }, {})));
  _view.lightsViews = @[first, second];
  [_view layoutIfNeeded];
  XCTAssertEqual(first.lampCount, (NSUInteger) 0);
  XCTAssertEqual(second.lampCount, (NSUInteger) 1);
  XCTAssertEqualObjects(second.litColors, @[]);
  XCTAssertFalse(second.userInteractionEnabled);
  XCTAssertLessThan([_view.subviews indexOfObject:second], [_view.subviews indexOfObject:_firstScreen]);
  [second showWork:work];
  XCTAssertEqualObjects(second.litColors, @[[RoomPalette colorOf:DrawingColors::INCOMING]]);
  XCTAssertEqual(second.soundingCount, (NSUInteger) 1);
  [second showWork:AltoLights()];
  XCTAssertEqualObjects(second.litColors, @[]);
  XCTAssertEqual(second.soundingCount, (NSUInteger) 0);
  _view.portrait = AltoPortrait::WHOLE;
  [_view layoutIfNeeded];
  XCTAssertEqual(first.lampCount, (NSUInteger) 1);
  XCTAssertEqual(second.lampCount, (NSUInteger) 2);
}

- (void)testLetsTheBackgroundOfThePageShowAroundTheScreens {
  XCTAssertEqualObjects(_view.backgroundColor, UIColor.clearColor);
}

- (void)testPlacesEachScreenWhereTheStagePutsItOnItsBounds {
  [self checkScreen:_firstScreen isAt:_stage->placement().frameOf(0)];
  [self checkScreen:_secondScreen isAt:_stage->placement().frameOf(1)];
}

- (void)testTitlesEachScreenWithItsLabelWhereTheStagePutsIt {
  XCTAssertEqual(_view.titleViews.count, (NSUInteger) 2);
  XCTAssertEqualObjects(_view.titleViews[1].nameButton.accessibilityLabel, @"102 Alto II XM");
  XCTAssertEqual(_view.titleViews[1].superview, _view);
  [self checkTitle:0];
  [self checkTitle:1];
  [_view tapAt:[self middleOf:_secondScreen]];
  [_view layoutIfNeeded];
  [self checkTitle:0];
  [self checkTitle:1];
}

- (void)tapEnlargeOf:(NSUInteger)machine {
  [_view.titleViews[machine].enlargeButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  [_view layoutIfNeeded];
}

- (void)tapReduceOf:(NSUInteger)machine {
  [_view.titleViews[machine].reduceButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  [_view layoutIfNeeded];
}

- (void)testMakesAnAltoLargerThenShowsItAloneOnBlackWithTheArrowsOfItsTitleAndGoesBackTheSameWay {
  [self tapEnlargeOf:1];
  XCTAssertTrue(_stage->stop() == RoomStop::FILL);
  XCTAssertEqual(_stage->focused().value_or(-1), 1);
  [self tapEnlargeOf:1];
  XCTAssertTrue(_stage->stop() == RoomStop::ALONE);
  XCTAssertEqual(_firstScreen.alpha, 0);
  XCTAssertEqual(_view.titleViews[0].alpha, 0);
  XCTAssertEqual(_secondScreen.alpha, 1);
  XCTAssertEqualObjects(_view.backgroundColor, UIColor.blackColor);
  XCTAssertTrue(_view.titleViews[1].enlargeButton.hidden);
  XCTAssertEqual(_recorder.changes, 1);
  [self tapReduceOf:1];
  XCTAssertTrue(_stage->stop() == RoomStop::FILL);
  XCTAssertEqual(_firstScreen.alpha, 1);
  XCTAssertEqualObjects(_view.backgroundColor, UIColor.clearColor);
  [self tapReduceOf:1];
  XCTAssertTrue(_stage->stop() == RoomStop::OVERVIEW);
  XCTAssertEqual(_stage->focused().value_or(-1), 1);
}

- (void)testShowsTheBorderOfTheAltoThatTakesTheFocusForAMomentWhereNoTitleTellsIt {
  [_view focusMachine:1];
  XCTAssertEqual(_secondScreen.borderLayer.animationKeys.count, 0u);
  _view.showsTitles = NO;
  [_view focusMachine:0];
  XCTAssertEqual(_firstScreen.borderLayer.animationKeys.count, 1u);
}

- (void)testOpensTheCardOfAnAltoWithItsTitleWithoutFocusingItAndClosesItWithTheTitleAgain {
  XCTAssertTrue(_secondCard.hidden);
  [self tapTheNameOf:1];
  XCTAssertEqual(_view.openCard, _secondCard);
  XCTAssertFalse(_secondCard.hidden);
  XCTAssertTrue(CGRectContainsRect(_view.bounds, _secondCard.frame), @"%@", NSStringFromCGRect(_secondCard.frame));
  XCTAssertGreaterThan(CGRectGetHeight(_secondCard.frame), 0);
  XCTAssertEqual(_recorder.changes, 0);
  [self tapTheNameOf:1];
  XCTAssertNil(_view.openCard);
  XCTAssertTrue(_secondCard.hidden);
}

- (void)testNamesEachDrawnAltoOnItsMonitorAndItsNameOpensItsCardWhichMakesItLarger {
  _view.portrait = AltoPortrait::WITH_KEYBOARD;
  [_view layoutIfNeeded];
  XCTAssertFalse(_view.titleViews[1].stickerLabel.hidden);
  [self checkTitle:1];
  [self tapTheNameOf:1];
  XCTAssertEqual(_view.openCard, _secondCard);
  XCTAssertTrue(_secondCard.reduceButton.hidden);
  [_secondCard.enlargeButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  [_view layoutIfNeeded];
  XCTAssertNil(_view.openCard);
  XCTAssertTrue(_stage->stop() == RoomStop::FILL);
  XCTAssertFalse(_secondCard.reduceButton.hidden);
  [_secondCard.reduceButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  [_view layoutIfNeeded];
  XCTAssertTrue(_stage->stop() == RoomStop::OVERVIEW);
}

- (void)testDrawsTheAltosWithOneFocusedTooAndMarksItsName {
  _view.portrait = AltoPortrait::WITH_KEYBOARD;
  [_view tapAt:[self middleOf:_secondScreen]];
  [_view layoutIfNeeded];
  XCTAssertEqual(_stage->focused().value_or(-1), 1);
  XCTAssertGreaterThan(self.drawingView.boxCount, (NSUInteger) 0);
  XCTAssertFalse(_view.titleViews[1].stickerLabel.hidden);
  XCTAssertEqualObjects(_view.titleViews[1].stickerLabel.backgroundColor, RoomPalette.accent);
  XCTAssertNotEqualObjects(_view.titleViews[0].stickerLabel.backgroundColor, RoomPalette.accent);
}

- (void)testShowsOneCardAtATime {
  [self tapTheNameOf:0];
  [self tapTheNameOf:1];
  XCTAssertTrue(_firstCard.hidden);
  XCTAssertFalse(_secondCard.hidden);
}

- (void)testClosesTheCardWithItsCloseButton {
  [self tapTheNameOf:0];
  [_firstCard.closeButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertTrue(_firstCard.hidden);
}

- (void)testClosesTheCardOfAnAltoTheRoomNoLongerShows {
  [self tapTheNameOf:0];
  [self tapEnlargeOf:1];
  [self tapEnlargeOf:1];
  XCTAssertTrue(_firstCard.hidden);
}

- (void)testOpensTheCardOfAMachineAndSaysSoFirstSoItShowsItsTurn {
  [_view openCardOfMachine:1];
  XCTAssertEqual(_view.openCard, _secondCard);
  XCTAssertEqualObjects(_recorder.opened, @1);
}

- (void)testShowsTheCardAsWideAsTheDrawingsAndMakesItSmallerWhenAPartOfItFolds {
  [self tapTheNameOf:1];
  const CGFloat before = CGRectGetHeight(_secondCard.frame);
  XCTAssertEqual(CGRectGetWidth(_secondCard.frame), 393);
  [_secondCard.activityPart.titleButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  [_view layoutIfNeeded];
  XCTAssertLessThan(CGRectGetHeight(_secondCard.frame), before);
}

- (void)testClosesTheCardInTheOverview {
  [self tapTheNameOf:1];
  [_view showOverview];
  XCTAssertNil(_view.openCard);
}

- (void)testClosesTheCardOfAnAltoThatLosesTheFocusToAnother {
  [_view focusMachine:0];
  [self tapTheNameOf:0];
  [_view focusMachine:1];
  XCTAssertNil(_view.openCard);
  XCTAssertTrue(_firstCard.hidden);
}

- (void)testKeepsTheCardOfTheAltoWithTheFocusOnAPinch {
  SpreadFake* fingers = [[SpreadFake alloc] init];
  fingers.middle      = [self middleOf:_firstScreen];
  [self move:fingers to:2];
  [self tapTheNameOf:0];
  [self move:fingers to:0.5];
  XCTAssertEqual(_stage->focused().value_or(-1), 0);
  XCTAssertEqual(_view.openCard, _firstCard);
}

- (void)testKeepsTheCardOfAnAltoThatTakesTheFocus {
  [_view focusMachine:0];
  [self tapTheNameOf:1];
  [_view focusMachine:1];
  XCTAssertEqual(_view.openCard, _secondCard);
}

- (void)testOpensTheCardOfAnAltoThatHalts {
  [_secondCard showHalt:"the microcode jumped to 0" atCycle:1234];
  XCTAssertEqual(_view.openCard, _secondCard);
}

- (void)testGoesOneStopWithEachSpreadOfTwoFingersAndBackWithEachPinch {
  SpreadFake* fingers = [[SpreadFake alloc] init];
  fingers.middle      = [self middleOf:_secondScreen];
  [self move:fingers to:2];
  XCTAssertEqual(_stage->focused().value_or(-1), 1);
  const RoomStop first = _stage->stop();
  fingers.stateNow = UIGestureRecognizerStateChanged;
  fingers.scaleNow = 3;
  [_view roomPinched:fingers];
  XCTAssertTrue(_stage->stop() == first);
  [self move:fingers to:0.5];
  XCTAssertTrue(_stage->stop() == RoomStop::OVERVIEW);
  XCTAssertEqual(_stage->focused().value_or(-1), 1);
  XCTAssertEqual(_recorder.changes, 1);
}

- (void)testDrawsNoBorderInTheOverviewWithoutAChosenOne {
  XCTAssertEqual(_firstScreen.borderLayer.borderWidth, 0);
  XCTAssertEqual(_secondScreen.borderLayer.borderWidth, 0);
}

- (void)testDrawsTheChosenBorderAroundEveryScreenAndItsTitleFocusedOrNotAndTakesItAway {
  [_view tapAt:[self middleOf:_secondScreen]];
  _view.borderColor = UIColor.whiteColor;
  [_view layoutIfNeeded];
  for (AltoScreenView* screen in @[ _firstScreen, _secondScreen ]) {
    XCTAssertEqual(screen.borderLayer.borderWidth, 2);
    XCTAssertTrue(CGColorEqualToColor(screen.borderLayer.borderColor, UIColor.whiteColor.CGColor));
  }
  for (AltoTitleView* title in _view.titleViews) {
    XCTAssertEqual(title.borderView.layer.borderWidth, 2);
    XCTAssertTrue(CGColorEqualToColor(title.borderView.layer.borderColor, UIColor.whiteColor.CGColor));
  }
  _view.borderColor = nil;
  [_view layoutIfNeeded];
  XCTAssertEqual(_view.titleViews[0].borderView.layer.borderWidth, 0);
  XCTAssertEqual(_secondScreen.borderLayer.borderWidth, 0);
  XCTAssertEqual(_firstScreen.borderLayer.borderWidth, 0);
}

- (void)testShowsAnAltoAloneOnTheColorItIsGiven {
  _view.aloneColor = UIColor.clearColor;
  [self tapEnlargeOf:1];
  [self tapEnlargeOf:1];
  XCTAssertEqualObjects(_view.backgroundColor, UIColor.clearColor);
}

- (void)testFocusesTheAltoOfAMachineAndSaysSo {
  [_view focusMachine:1];
  XCTAssertEqual(_stage->focused().value_or(-1), 1);
  XCTAssertEqual(_recorder.changes, 1);
}

- (void)testTakesThePageFreeOfThePanelsUnlessTheKeyboardLeavesTooLittleOfIt {
  XCTAssertTrue(CGRectEqualToRect([_view frameInPage:IPAD_11_PAGE free:FREE_OF_PANEL], FREE_OF_PANEL));
  XCTAssertTrue(CGRectEqualToRect([_view frameInPage:IPAD_11_PAGE free:UNDER_KEYS], IPAD_11_PAGE));
}

- (void)testFocusesTheAltoTappedAndPlacesTheScreensAgainAndSaysSo {
  [_view tapAt:[self middleOf:_secondScreen]];
  XCTAssertEqual(_stage->focused().value_or(-1), 1);
  XCTAssertEqual(_recorder.changes, 1);
  [_view layoutIfNeeded];
  [self checkScreen:_secondScreen isAt:_stage->placement().frameOf(1)];
  [self checkScreen:_firstScreen isAt:_stage->placement().frameOf(0)];
}

- (void)testSaysNothingOfATapOnTheFocusedAlto {
  [_view tapAt:[self middleOf:_firstScreen]];
  XCTAssertEqual(_stage->focused().value_or(-1), 0);
  XCTAssertEqual(_recorder.changes, 0);
}

- (void)testGoesBackToTheOverviewWithTheFocusWhereItWas {
  [self tapEnlargeOf:1];
  [_view showOverview];
  XCTAssertTrue(_stage->stop() == RoomStop::OVERVIEW);
  XCTAssertEqual(_stage->focused().value_or(-1), 1);
  XCTAssertEqual(_recorder.changes, 1);
  [_view layoutIfNeeded];
  [self checkScreen:_secondScreen isAt:_stage->placement().frameOf(1)];
}

- (void)testGivesTheFocusToAnotherAltoInTheOverviewWhereItIsAndSaysSo {
  [_view tapAt:[self middleOf:_secondScreen]];
  [_view showOverview];
  [_view layoutIfNeeded];
  const CGRect place = _firstScreen.frame;
  [_view tapAt:[self middleOf:_firstScreen]];
  [_view layoutIfNeeded];
  XCTAssertTrue(CGRectEqualToRect(_firstScreen.frame, place));
  XCTAssertEqual(_stage->focused().value_or(-1), 0);
  XCTAssertEqual(_recorder.changes, 2);
}

- (void)testGoesBackToTheOverviewWithTheFocusWhereItWasWhenADrawingOfTheAltosIsChosen {
  [self tapEnlargeOf:1];
  [_view choosePortrait:AltoPortrait::WHOLE];
  XCTAssertTrue(_stage->stop() == RoomStop::OVERVIEW);
  XCTAssertEqual(_stage->focused().value_or(-1), 1);
  XCTAssertTrue(_view.portrait == AltoPortrait::WHOLE);
  XCTAssertEqual(_recorder.changes, 1);
}

- (void)testListensForTapsAndPinchesOnTheRoomButNotOnItsTitlesAndCards {
  XCTAssertEqual(_view.gestureRecognizers.count, (NSUInteger) 2);
  XCTAssertTrue([_view.gestureRecognizers[0] isKindOfClass:UITapGestureRecognizer.class]);
  XCTAssertTrue([_view.gestureRecognizers[1] isKindOfClass:UIPinchGestureRecognizer.class]);
  [self tapTheNameOf:0];
  XCTAssertTrue([self listensToATouchOn:_firstScreen]);
  XCTAssertFalse([self listensToATouchOn:_view.titleViews[1].nameButton]);
  XCTAssertFalse([self listensToATouchOn:_view.titleViews[1].speedView]);
  XCTAssertFalse([self listensToATouchOn:_firstCard.infoView]);
}

- (void)testLeavesTheTapsOnTheFocusedAltoToItsMouseAndTakesItsPinchesAndTheTapsOnTheOthers {
  [_view tapAt:[self middleOf:_secondScreen]];
  XCTAssertFalse([self listensToATouchOn:_secondScreen]);
  XCTAssertTrue([self listensToATouchOn:_firstScreen]);
  XCTAssertTrue([self does:_view.gestureRecognizers[1] listenToATouchOn:_secondScreen]);
}

- (void)testATapOnTheSpeedOfATitleOpensTheCardOfItsAlto {
  [_view.titleViews[1].speedView sendActionsForControlEvents:UIControlEventTouchUpInside];
  XCTAssertEqual(_view.openCard, _secondCard);
}

- (void)testAsksToPowerOnTheAltoWhoseScreenButtonIsTappedWithoutFocusingIt {
  [_secondScreen showPower:NO];
  XCTAssertEqualObjects(_secondScreen.powerOnButton.accessibilityLabel, @"Power on, 102 Alto II XM");
  XCTAssertFalse([self listensToATouchOn:_secondScreen.powerOnButton]);
  XCTAssertTrue([self listensToATouchOn:_secondScreen]);
  [_secondScreen.powerOnButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertEqualObjects(_recorder.power, @YES);
  XCTAssertEqual(_recorder.poweredMachine, 1);
  XCTAssertEqual(_recorder.changes, 0);
}

- (void)testAsksToPowerOffTheAltoOfTheCardWhosePowerButtonIsTapped {
  [self tapTheNameOf:1];
  [_secondCard.powerButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertEqualObjects(_recorder.power, @NO);
  XCTAssertEqual(_recorder.poweredMachine, 1);
  XCTAssertEqual(_view.openCard, _secondCard);
}

- (void)testHasAnOverviewOnlyWithSeveralAltos {
  XCTAssertTrue(_view.hasOverview);
}

- (BOOL)listensToATouchOn:(UIView*)touched {
  return [self does:_view.gestureRecognizers.firstObject listenToATouchOn:touched];
}

- (BOOL)does:(UIGestureRecognizer*)recognizer listenToATouchOn:(UIView*)touched {
  TouchOnAView* touch = [[TouchOnAView alloc] init];
  touch.touched = touched;
  return [recognizer.delegate gestureRecognizer:recognizer shouldReceiveTouch:touch];
}

- (void)tapTheNameOf:(NSUInteger)machine {
  [_view.titleViews[machine].nameButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  [_view layoutIfNeeded];
}

- (void)move:(SpreadFake*)fingers to:(CGFloat)scale {
  fingers.stateNow = UIGestureRecognizerStateBegan;
  fingers.scaleNow = 1;
  [_view roomPinched:fingers];
  fingers.stateNow = UIGestureRecognizerStateChanged;
  fingers.scaleNow = scale;
  [_view roomPinched:fingers];
  [_view layoutIfNeeded];
}

- (void)checkTitle:(int)machine {
  const CGRect title = PageGeometry::cgRectOf(_stage->placement().titleOf(machine));
  const CGRect shown = _view.titleViews[(NSUInteger) machine].frame;
  XCTAssertEqualWithAccuracy(CGRectGetWidth(shown), CGRectGetWidth(title), ROUNDING);
  XCTAssertEqualWithAccuracy(CGRectGetHeight(shown), CGRectGetHeight(title), ROUNDING);
  XCTAssertEqualWithAccuracy(CGRectGetMinX(shown), CGRectGetMinX(title), ROUNDING);
  XCTAssertEqualWithAccuracy(CGRectGetMinY(shown), CGRectGetMinY(title), ROUNDING);
}

- (CGPoint)middleOf:(UIView*)screen {
  return CGPointMake(CGRectGetMidX(screen.frame), CGRectGetMidY(screen.frame));
}

- (void)checkScreen:(AltoScreenView*)screen isAt:(const PageRect&)frame {
  const CGRect expected = PageGeometry::cgRectOf(frame);
  XCTAssertEqualWithAccuracy(CGRectGetMinX(screen.frame), CGRectGetMinX(expected), ROUNDING);
  XCTAssertEqualWithAccuracy(CGRectGetMinY(screen.frame), CGRectGetMinY(expected), ROUNDING);
  XCTAssertEqualWithAccuracy(CGRectGetWidth(screen.frame), CGRectGetWidth(expected), ROUNDING);
  XCTAssertEqualWithAccuracy(CGRectGetHeight(screen.frame), CGRectGetHeight(expected), ROUNDING);
}

- (void)testHidesTheTitlesAndMovesTheScreensToWhereTheyGoWithoutThem {
  const CGRect firstFrame  = _firstScreen.frame;
  const CGRect secondFrame = _secondScreen.frame;
  _view.showsTitles = NO;
  [_view layoutIfNeeded];
  for (AltoTitleView* title in _view.titleViews) {
    XCTAssertEqual(title.alpha, 0);
  }
  XCTAssertFalse(CGRectEqualToRect(_firstScreen.frame, firstFrame), @"%@", NSStringFromCGRect(_firstScreen.frame));
  XCTAssertFalse(CGRectEqualToRect(_secondScreen.frame, secondFrame), @"%@", NSStringFromCGRect(_secondScreen.frame));
  [self checkScreen:_firstScreen isAt:_stage->placement().frameOf(0)];
  [self checkScreen:_secondScreen isAt:_stage->placement().frameOf(1)];
}

- (void)testShowsTheTitlesAgainAndMovesTheScreensBack {
  const CGRect firstFrame = _firstScreen.frame;
  _view.showsTitles = NO;
  [_view layoutIfNeeded];
  _view.showsTitles = YES;
  [_view layoutIfNeeded];
  for (AltoTitleView* title in _view.titleViews) {
    XCTAssertEqual(title.alpha, 1);
  }
  XCTAssertTrue(CGRectEqualToRect(_firstScreen.frame, firstFrame), @"%@", NSStringFromCGRect(_firstScreen.frame));
}

- (void)testHidesTheTitlesAndTheButtonsEachByItsOwnChoice {
  _view.showsTitles = NO;
  [_view layoutIfNeeded];
  XCTAssertEqual(_view.titleViews.firstObject.alpha, 0);
  XCTAssertEqual(_view.panelButton.alpha, 1);
  _view.showsTitles     = YES;
  _view.showsRoomButton = NO;
  [_view layoutIfNeeded];
  XCTAssertEqual(_view.titleViews.firstObject.alpha, 1);
  XCTAssertEqual(_view.panelButton.alpha, 0);
  XCTAssertEqual(_firstScreen.powerOnButton.alpha, 0);
}

- (void)testPutsTheButtonOfThePanelWhereTheStageKeepsItsRoom {
  XCTAssertTrue(CGRectEqualToRect(_view.panelButton.frame, PageGeometry::cgRectOf(_stage->panelButton())), @"%@", NSStringFromCGRect(_view.panelButton.frame));
  XCTAssertEqual(_view.panelButton.alpha, 1);
  XCTAssertEqualObjects(_view.panelButton.accessibilityLabel, @"Open the panel");
}

- (void)testLeavesATouchOnTheButtonOfThePanelToTheButton {
  XCTAssertFalse([self listensToATouchOn:_view.panelButton]);
}

- (void)testTellsAScreenFromTheBackground {
  XCTAssertTrue([_view hasAScreenAt:CGPointMake(CGRectGetMidX(_firstScreen.frame), CGRectGetMidY(_firstScreen.frame))]);
  XCTAssertFalse([_view hasAScreenAt:CGPointMake(1, 1)]);
}

@end
