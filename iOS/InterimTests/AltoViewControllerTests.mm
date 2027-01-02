#import "AltoKeyboardView.h"
#import "AppearanceView.h"
#import "AltoCardView.h"
#import "AltoScreenFake.hpp"
#import "AltoScreenView.h"
#import "AltoTitleView.h"
#import "AltoViewController.h"
#import "AudioSinkSpy.hpp"
#import "EdgePanelView.h"
#import "EdgePanelsController.h"
#import "FocusableMachineSpy.hpp"
#import "HelpView.h"
#import "InputDevicesComparison.hpp"
#import "KeyPressFake.h"
#import "KeyboardPanelView.h"
#import "LookChoiceSwatches.h"
#import "KeysetView.h"
#import "MouseButtonsView.h"
#import "PanelPartView.h"
#import "PassingNotice.h"
#import "PausedView.h"
#import "PressedVeil.h"
#import "QuestionViewController.h"
#import "RightPanelView.h"
#import "RoomOfOneFake.hpp"
#import "RoomScreensView.h"
#import "SetupView.h"
#import "TestRuns.hpp"
#import "TileButton.h"
#import "VeiledRoomView.h"

#import <XCTest/XCTest.h>

#include "Background.hpp"
#include "Room.hpp"
#include "RoomMachine.hpp"
#include "Run.hpp"
#include "SetupSetting.hpp"
#include "SetupValues.hpp"
#include "display/FrameBuffer.hpp"
#include "input/InputDevices.hpp"
#include "input/MouseButton.hpp"
#include "input/PacedInput.hpp"
#include "panels/RoomButton.hpp"
#include "panels/Edge.hpp"
#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"
#include "room/RoomFocus.hpp"
#include "room/RoomInput.hpp"
#include "room/RoomStage.hpp"
#include "room/RoomWiring.hpp"
#include "screen/FrameBufferScreen.hpp"
#include "setup/KeptSetup.hpp"
#include "setup/RoomSetup.hpp"
#include "setup/SetupText.hpp"

#include <memory>
#include <vector>

static const CGRect  IPAD_11_PRO_PAGE = { { 0, 0 }, { 834, 1194 } };
static const CGRect  IPHONE_SE_PAGE   = { { 0, 0 }, { 375, 667 } };
static const CGPoint AT_RIGHT_EDGE    = { 830, 600 };
static const CGPoint LEFTWARDS        = { -100, 0 };
static const CGPoint AT_BOTTOM_EDGE   = { 417, 1190 };
static const CGPoint UPWARDS          = { 0, -100 };
static const CGPoint AT_LEFT_EDGE     = { 4, 600 };
static const CGPoint RIGHTWARDS       = { 100, 0 };

static NSString* const BACKGROUND_IMAGE = @"backgrounds/parc.png";
static const CGSize    BACKGROUND_SIZE  = { 20, 10 };

static Run runOnBackgroundImageThat(const std::string& fit) {
  return TestRuns::on(Background("#24483e", BACKGROUND_IMAGE.UTF8String, fit, "PARC, 2006"));
}

static std::string folderWithTheBackgroundImage() {
  NSString* folder = [NSTemporaryDirectory() stringByAppendingPathComponent:NSUUID.UUID.UUIDString];
  NSString* file   = [folder stringByAppendingPathComponent:BACKGROUND_IMAGE];
  [NSFileManager.defaultManager createDirectoryAtPath:file.stringByDeletingLastPathComponent withIntermediateDirectories:YES attributes:nil error:nil];
  UIGraphicsImageRenderer* renderer = [[UIGraphicsImageRenderer alloc] initWithSize:BACKGROUND_SIZE];
  [[renderer PNGDataWithActions:^(UIGraphicsImageRendererContext* context) { [context fillRect:CGRectMake(0, 0, BACKGROUND_SIZE.width, BACKGROUND_SIZE.height)]; }] writeToFile:file atomically:YES];
  return folder.fileSystemRepresentation;
}

@interface PresentationRecorder : AltoViewController
@property(nonatomic) UIViewController* presented;
@end

@implementation PresentationRecorder

- (void)presentViewController:(UIViewController*)controller animated:(BOOL)animated completion:(void (^)(void))completion {
  self.presented = controller;
}

- (UIViewController*)presentedViewController {
  return self.presented;
}

@end

@interface DeferredEdgesRecorder : AltoViewController
@property(nonatomic) int updates;
@end

@implementation DeferredEdgesRecorder

- (void)setNeedsUpdateOfScreenEdgesDeferringSystemGestures {
  [super setNeedsUpdateOfScreenEdgesDeferringSystemGestures];
  self.updates++;
}

@end

@interface LobbyRequestCounter : NSObject <AltoViewControllerDelegate>
@property(nonatomic) int requests;
@property(nonatomic) int saves;
@property(nonatomic) int pauses;
@property(nonatomic) int readings;
@property(nonatomic) int changes;
@property(nonatomic) int starts;
@property(nonatomic) int returns;
@end

@implementation LobbyRequestCounter

- (void)altoViewControllerDidAskForLobby:(AltoViewController*)controller {
  self.requests++;
}

- (void)altoViewControllerDidAskToSave:(AltoViewController*)controller {
  self.saves++;
}

- (void)altoViewControllerDidAskToPauseOrResume:(AltoViewController*)controller {
  self.pauses++;
}

- (void)altoViewControllerDidAskForTheStory:(AltoViewController*)controller {
  self.readings++;
}

- (void)altoViewControllerDidChangeSetup:(AltoViewController*)controller {
  self.changes++;
}

- (void)altoViewControllerDidAskToStart:(AltoViewController*)controller {
  self.starts++;
}

- (void)altoViewControllerDidAskToGoBack:(AltoViewController*)controller {
  self.returns++;
}

@end

@interface HoldFake : UILongPressGestureRecognizer
@end

@implementation HoldFake

- (UIGestureRecognizerState)state {
  return UIGestureRecognizerStateBegan;
}

@end

@interface AltoViewControllerTests : XCTestCase
@end

@implementation AltoViewControllerTests {
  AltoScreenFake                 _screen;
  InputDevices                   _devices;
  std::unique_ptr<PacedInput>    _paced;
  std::unique_ptr<RoomOfOneFake> _room;
  std::shared_ptr<RoomInput>     _input;
  AltoScreenView*                _screenView;
  AltoViewController*            _controller;
  NSSet<UIPress*>*               _pressesOfA;
  PresentationRecorder*          _recorder;
  LobbyRequestCounter*           _lobbyRequests;
  FocusableMachineSpy            _firstMachine;
  FocusableMachineSpy            _secondMachine;
  AudioSinkSpy                   _speaker;
  std::unique_ptr<RoomFocus>     _roomFocus;
  std::shared_ptr<RoomStage>     _stage;
  AltoScreenView*                _otherScreenView;
}

- (void)setUp {
  _paced         = std::make_unique<PacedInput>(&_devices);
  _room          = std::make_unique<RoomOfOneFake>(_paced.get());
  _input         = std::make_shared<RoomInput>(_room->focus(), _room->lock());
  _screenView    = [[AltoScreenView alloc] initWithScreen:&_screen];
  _controller    = [[AltoViewController alloc] initWithScreenView:_screenView input:_input];
  _pressesOfA    = [NSSet setWithObject:[[KeyPressFake alloc] initWithKeyCode:UIKeyboardHIDUsageKeyboardA]];
}

- (void)testPressesAndReleasesTheAltoKeysOfTheKeyboard {
  [_controller pressesBegan:_pressesOfA withEvent:nil];
  XCTAssertTrue(_paced->pacer()->isAnyKeyDown());
  [_controller pressesEnded:_pressesOfA withEvent:nil];
  XCTAssertFalse(_paced->pacer()->isAnyKeyDown());
}

- (void)testReleasesTheKeysWhosePressesTheSystemCancels {
  [_controller pressesBegan:_pressesOfA withEvent:nil];
  [_controller pressesCancelled:_pressesOfA withEvent:nil];
  XCTAssertFalse(_paced->pacer()->isAnyKeyDown());
}

- (void)testReleasesTheKeysHeldWhenTheAppStopsBeingActive {
  [_controller pressesBegan:_pressesOfA withEvent:nil];
  [self stopBeingActive];
  XCTAssertFalse(_paced->pacer()->isAnyKeyDown());
}

- (void)testReleasesTheKeysHeldWhenAQuestionOpens {
  [_controller pressesBegan:_pressesOfA withEvent:nil];
  [_controller askToLeaveAndThen:^{}];
  XCTAssertFalse(_paced->pacer()->isAnyKeyDown());
}

- (void)testTakesTheKeysAgainWhenTheAppStoppedBeingActiveWithCommandHeld {
  [_controller pressesBegan:[NSSet setWithObject:[[KeyPressFake alloc] initWithKeyCode:UIKeyboardHIDUsageKeyboardLeftGUI]] withEvent:nil];
  [self stopBeingActive];
  [_controller pressesBegan:_pressesOfA withEvent:nil];
  XCTAssertTrue(_paced->pacer()->isAnyKeyDown());
}

- (void)testCanBecomeFirstResponderToReceiveTheKeyboard {
  XCTAssertTrue(_controller.canBecomeFirstResponder);
}

- (void)testKeepsTheTapOfThreeFingersForTheAltoAndNotForTheEditingMenuOfTheSystem {
  XCTAssertEqual(_controller.editingInteractionConfiguration, UIEditingInteractionConfigurationNone);
}

- (void)testLeavesThePointerUnlockedSoItsPlaceAlwaysMovesTheAltoMouse {
  XCTAssertFalse(_controller.prefersPointerLocked);
}

- (void)testPressesYellowWithTheMiddleButtonAndBlueWithTheRightOne {
  InputDevices yellowDown;
  yellowDown.mouseButtonDown(MouseButton::YELLOW);
  [_controller mouseMiddleButtonPressed:YES];
  XCTAssertTrue(InputDevicesComparison::buttonsReadAlike(_devices, yellowDown));
  [_controller mouseMiddleButtonPressed:NO];
  [_controller mouseRightButtonPressed:YES];
  _paced->elapse((int) InputPacer::MOUSE_BUTTON_HOLD_CYCLES);
  _paced->elapse((int) InputPacer::MOUSE_BUTTON_HOLD_CYCLES);
  InputDevices blueDown;
  blueDown.mouseButtonDown(MouseButton::BLUE);
  XCTAssertTrue(InputDevicesComparison::buttonsReadAlike(_devices, blueDown));
}

- (void)testKeepsItsInputWhileNobodyElseDoesAndLetsItGoWhenItGoes {
  std::shared_ptr<RoomInput>     input  = std::make_shared<RoomInput>(_room->focus(), _room->lock());
  const std::weak_ptr<RoomInput> shared = input;
  @autoreleasepool {
    AltoViewController* controller = [[AltoViewController alloc] initWithScreenView:_screenView input:input];
    [controller loadViewIfNeeded];
    input.reset();
    XCTAssertFalse(shared.expired());
  }
  XCTAssertTrue(shared.expired());
}

- (void)testShowsPlainGrayAroundTheScreenOfARunThatSaysNoBackgroundSoNoDitherBlursItsEdges {
  [_controller showBackgroundOf:TestRuns::on(Background::none()) inFolder:"/nowhere"];
  XCTAssertEqualObjects(_controller.view.backgroundColor, ([UIColor colorWithRed:0x80 / 255.0 green:0x80 / 255.0 blue:0x80 / 255.0 alpha:1]));
}

- (UIImageView*)imageBehindTheScreen {
  UIView* furthest = _controller.view.subviews.firstObject;
  return [furthest isKindOfClass:UIImageView.class] ? (UIImageView*) furthest : nil;
}

- (void)testFillsThePageBehindTheScreenWithTheBackgroundImageOfItsRun {
  [_controller showBackgroundOf:runOnBackgroundImageThat("fill") inFolder:folderWithTheBackgroundImage()];
  [self layOutThePage];
  XCTAssertNotNil([self imageBehindTheScreen].image);
  XCTAssertEqual([self imageBehindTheScreen].contentMode, UIViewContentModeScaleAspectFill);
  XCTAssertTrue([self imageBehindTheScreen].clipsToBounds);
  XCTAssertTrue(CGRectEqualToRect([self imageBehindTheScreen].frame, IPAD_11_PRO_PAGE), @"%@", NSStringFromCGRect([self imageBehindTheScreen].frame));
}

- (void)testShowsTheBackgroundImageWholeWhenItsRunSaysFit {
  [_controller showBackgroundOf:runOnBackgroundImageThat("fit") inFolder:folderWithTheBackgroundImage()];
  XCTAssertEqual([self imageBehindTheScreen].contentMode, UIViewContentModeScaleAspectFit);
}

- (void)testRepeatsTheBackgroundImageOnThePageWhenItsRunSaysTile {
  [_controller showBackgroundOf:runOnBackgroundImageThat("tile") inFolder:folderWithTheBackgroundImage()];
  XCTAssertNil([self imageBehindTheScreen]);
  XCTAssertTrue(CGColorGetPattern(_controller.view.backgroundColor.CGColor) != NULL);
}

- (void)testMakesThePanelsStandOutOverTheBackgroundImageOfItsRunFilledOrTiled {
  for (const std::string& fit : { std::string("fill"), std::string("tile") }) {
    [self setUp];
    [_controller showBackgroundOf:runOnBackgroundImageThat(fit) inFolder:folderWithTheBackgroundImage()];
    XCTAssertFalse(((EdgePanelView*) [_controller.panels panelAtEdge:Edge::RIGHT]).rim.hidden);
  }
}

- (void)testLeavesThePanelsPlainOverABackgroundColor {
  [_controller showBackgroundOf:TestRuns::on(Background("#24483e")) inFolder:"/nowhere"];
  XCTAssertTrue(((EdgePanelView*) [_controller.panels panelAtEdge:Edge::RIGHT]).rim.hidden);
}

- (void)testShowsTheBackgroundColorAloneWhenTheImageOfItsRunIsMissing {
  for (const std::string& fit : { std::string("fill"), std::string("tile") }) {
    [_controller showBackgroundOf:runOnBackgroundImageThat(fit) inFolder:"/nowhere"];
    XCTAssertNil([self imageBehindTheScreen]);
    XCTAssertEqualObjects(_controller.view.backgroundColor, ([UIColor colorWithRed:0x24 / 255.0 green:0x48 / 255.0 blue:0x3e / 255.0 alpha:1]));
  }
}

- (void)testShowsTheBackgroundColorOfItsRunAroundTheScreen {
  [_controller showBackgroundOf:TestRuns::on(Background("#24483e")) inFolder:"/nowhere"];
  XCTAssertEqualObjects(_controller.view.backgroundColor, ([UIColor colorWithRed:0x24 / 255.0 green:0x48 / 255.0 blue:0x3e / 255.0 alpha:1]));
}

- (void)testShowsTheScreenOnTheWholePageWhileThePanelsAreClosed {
  [self layOutThePage];
  XCTAssertTrue(CGRectEqualToRect(_screenView.frame, IPAD_11_PRO_PAGE), @"%@", NSStringFromCGRect(_screenView.frame));
}

- (HelpView*)showTheDescription {
  HelpView* description = [[HelpView alloc] initWithPage:"<p>Description</p>" folder:"/"];
  [_controller showDescriptionView:description helpView:[[HelpView alloc] initWithPage:"<p>Help</p>" folder:"/"] usingInterimView:[[HelpView alloc] initWithPage:"<p>Using Interim</p>" folder:"/"]];
  return description;
}

- (void)testShowsTheDescriptionOfTheRunInThePanelOfTheRightEdge {
  [self layOutThePage];
  HelpView* description = [self showTheDescription];
  XCTAssertEqual([self rightPanelOf:_controller].descriptionPart.body, description);
}

- (void)testGivesTheRightPanelRoomToReadTheDescriptionOfTheRun {
  [self layOutThePage];
  HelpView* description = [self showTheDescription];
  [_controller.panels swipeFrom:AT_RIGHT_EDGE by:LEFTWARDS];
  [_controller.view layoutIfNeeded];
  XCTAssertEqual(CGRectGetWidth([self rightPanelOf:_controller].frame), 417 - 18);
  XCTAssertEqual(CGRectGetWidth(description.frame), CGRectGetWidth([self rightPanelOf:_controller].descriptionPart.frame));
}

- (void)testNarrowsTheRightPanelOnAnIPhoneAndLeavesTheScreenShowingBesideIt {
  [self layOutThePage:IPHONE_SE_PAGE];
  [_controller.panels openAtEdge:Edge::RIGHT];
  [_controller.view layoutIfNeeded];
  XCTAssertEqual(CGRectGetMinX([_controller.panels panelAtEdge:Edge::RIGHT].frame), 37.5);
  XCTAssertEqual(CGRectGetWidth([self rightPanelOf:_controller].frame), 337.5 - 18);
}

- (void)testOpensTheHelpInTheRightPanelWithTheDescriptionFoldedOnASmallPage {
  [self layOutThePage:IPHONE_SE_PAGE];
  [_controller openTheHelp];
  XCTAssertTrue([_controller.panels isOpenAtEdge:Edge::RIGHT]);
  XCTAssertTrue([self rightPanelOf:_controller].descriptionPart.folded);
  XCTAssertFalse([self rightPanelOf:_controller].helpPart.folded);
}

- (void)testOpensTheHelpInTheRightPanelUnderTheDescriptionOnAnIPad {
  [self layOutThePage];
  [_controller openTheHelp];
  XCTAssertTrue([_controller.panels isOpenAtEdge:Edge::RIGHT]);
  XCTAssertFalse([self rightPanelOf:_controller].descriptionPart.folded);
}

- (void)testOpensTheRightPanelAtTheHelpOfAThing {
  [self layOutThePage];
  [_controller openTheHelpOn:@"keyboard"];
  XCTAssertTrue([_controller.panels isOpenAtEdge:Edge::RIGHT]);
  XCTAssertFalse([self rightPanelOf:_controller].usingInterimPart.folded);
}

- (void)testHeadsTheRightPanelWithTheNameOfTheRoom {
  [self layOutThePage];
  [_controller nameTheRoom:@"Laurel and Ivy"];
  XCTAssertEqualObjects([self rightPanelOf:_controller].nameLabel.text, @"Laurel and Ivy");
}

- (void)testATurnClosesTheRightPanelWhereItCoversTheRoomAndLeavesItOpenWhereTheCardFitsBesideIt {
  [self layOutThePage:IPHONE_SE_PAGE];
  [_controller.panels openAtEdge:Edge::RIGHT];
  [_controller showTurn:1];
  XCTAssertFalse([_controller.panels isOpenAtEdge:Edge::RIGHT]);
  [self layOutThePage];
  [_controller.panels openAtEdge:Edge::RIGHT];
  [_controller showTurn:1];
  XCTAssertTrue([_controller.panels isOpenAtEdge:Edge::RIGHT]);
}

- (void)testFitsThePanelsToThePageWhenItChanges {
  [self layOutThePage:IPHONE_SE_PAGE];
  [self layOutThePage];
  [_controller.panels openAtEdge:Edge::BOTTOM];
  [_controller.view layoutIfNeeded];
  XCTAssertTrue(CGRectEqualToRect(_screenView.frame, CGRectMake(0, 0, 834, 924)), @"%@", NSStringFromCGRect(_screenView.frame));
}

- (void)testClosesEachPanelWithItsOwnButton {
  [self layOutThePage];
  [self check:[self rightPanelOf:_controller].closeButton closesThePanelAtEdge:Edge::RIGHT];
  [self check:[self keyboardPanel].closeButton closesThePanelAtEdge:Edge::BOTTOM];
  [self check:[self keyset].closeButton closesThePanelAtEdge:Edge::LEFT];
}

- (void)check:(UIButton*)closeButton closesThePanelAtEdge:(Edge)edge {
  [_controller.panels openAtEdge:edge];
  XCTAssertTrue([_controller.panels isOpenAtEdge:edge]);
  [closeButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertFalse([_controller.panels isOpenAtEdge:edge]);
}

- (void)testKeepsTheScreenOnTheWholePageUnderTheRightPanel {
  [self layOutThePage];
  [_controller.panels swipeFrom:AT_RIGHT_EDGE by:LEFTWARDS];
  [_controller.view layoutIfNeeded];
  XCTAssertTrue(CGRectEqualToRect(_screenView.frame, IPAD_11_PRO_PAGE), @"%@", NSStringFromCGRect(_screenView.frame));
}

- (void)testKeepsThePixelPerfectScreenWhereItIsUnderTheRightPanel {
  const FrameBuffer       frame;
  const FrameBufferScreen altoScreen(&frame);
  _screenView = [[AltoScreenView alloc] initWithScreen:&altoScreen];
  _controller = [[AltoViewController alloc] initWithScreenView:_screenView input:_input];
  [self layOutThePage];
  [_screenView showPixelPerfect];
  [_controller.panels swipeFrom:AT_RIGHT_EDGE by:LEFTWARDS];
  [_controller.view layoutIfNeeded];
  XCTAssertTrue(CGRectEqualToRect(_screenView.frame, IPAD_11_PRO_PAGE), @"%@", NSStringFromCGRect(_screenView.frame));
}

- (void)testShrinksTheScreenIntoThePageTheKeyboardLeavesFree {
  [self layOutThePage];
  [_controller.panels swipeFrom:AT_BOTTOM_EDGE by:UPWARDS];
  [_controller.view layoutIfNeeded];
  XCTAssertTrue(CGRectEqualToRect(_screenView.frame, CGRectMake(0, 0, 834, 924)), @"%@", NSStringFromCGRect(_screenView.frame));
}

- (void)testShrinksTheScreenIntoThePageTheNarrowerKeyboardOfAnIPhoneLeavesFree {
  [self layOutThePage:IPHONE_SE_PAGE];
  [_controller.panels openAtEdge:Edge::BOTTOM];
  [_controller.view layoutIfNeeded];
  XCTAssertTrue(CGRectEqualToRect(_screenView.frame, CGRectMake(0, 0, 375, 442)), @"%@", NSStringFromCGRect(_screenView.frame));
}

- (void)testPressesTheAltoKeysTouchedOnTheKeyboard {
  [self layOutThePage];
  [_controller.panels swipeFrom:AT_BOTTOM_EDGE by:UPWARDS];
  [_controller.view layoutIfNeeded];
  AltoKeyboardView* keyboard = [self keyboard];
  NSObject*         finger   = [[NSObject alloc] init];
  [keyboard touch:finger beganAt:CGPointMake(CGRectGetMidX(keyboard.bounds), CGRectGetMaxY(keyboard.bounds) - 20)];
  XCTAssertTrue(_paced->pacer()->isAnyKeyDown());
  [keyboard touchEnded:finger];
  XCTAssertFalse(_paced->pacer()->isAnyKeyDown());
}

- (void)testHoldsTheMouseButtonsTouchedInTheRowAboveTheKeyboard {
  [self layOutThePage];
  [_controller.panels swipeFrom:AT_BOTTOM_EDGE by:UPWARDS];
  [_controller.view layoutIfNeeded];
  MouseButtonsView* mouseButtons = (MouseButtonsView*) [self inKeyboardPanel:MouseButtonsView.class];
  NSObject*         finger       = [[NSObject alloc] init];
  InputDevices      redDown;
  redDown.mouseButtonDown(MouseButton::RED);
  [mouseButtons touch:finger beganAt:CGPointMake(10, CGRectGetMidY(mouseButtons.bounds))];
  XCTAssertTrue(InputDevicesComparison::buttonsReadAlike(_devices, redDown));
  [mouseButtons touchEnded:finger];
}

- (void)testShrinksTheScreenIntoThePageTheKeysetLeavesFree {
  [self layOutThePage];
  [_controller.panels swipeFrom:AT_LEFT_EDGE by:RIGHTWARDS];
  [_controller.view layoutIfNeeded];
  XCTAssertTrue(CGRectEqualToRect(_screenView.frame, CGRectMake(290, 0, 544, 1194)), @"%@", NSStringFromCGRect(_screenView.frame));
}

- (void)testShrinksTheScreenIntoThePageOverTheRowOfTheKeysetOfAnIPhone {
  [self layOutThePage:IPHONE_SE_PAGE];
  [_controller.panels openAtEdge:Edge::LEFT];
  [_controller.view layoutIfNeeded];
  XCTAssertTrue(CGRectEqualToRect(_screenView.frame, CGRectMake(0, 0, 375, 573)), @"%@", NSStringFromCGRect(_screenView.frame));
}

- (void)testPutsTheRowOfTheKeysetOfAnIPhoneOverItsKeyboard {
  [self layOutThePage:IPHONE_SE_PAGE];
  [_controller.panels openAtEdge:Edge::LEFT];
  [_controller.panels openAtEdge:Edge::BOTTOM];
  [_controller.view layoutIfNeeded];
  const CGRect keyset = [_controller.panels panelAtEdge:Edge::LEFT].frame;
  XCTAssertTrue(CGRectEqualToRect(keyset, CGRectMake(0, 348, 375, 94)), @"%@", NSStringFromCGRect(keyset));
}

- (void)testPressesTheKeysetKeysTouchedInTheKeyset {
  [self layOutThePage];
  [_controller.panels swipeFrom:AT_LEFT_EDGE by:RIGHTWARDS];
  [_controller.view layoutIfNeeded];
  KeysetView*  keyset = [self keyset];
  NSObject*    finger = [[NSObject alloc] init];
  InputDevices middleKeyDown;
  middleKeyDown.keysetKeyDown(KeysetKey::KEY_2);
  [keyset touch:finger beganAt:CGPointMake(CGRectGetMidX(keyset.bounds), CGRectGetMidY(keyset.bounds))];
  XCTAssertTrue(InputDevicesComparison::buttonsReadAlike(_devices, middleKeyDown));
  [keyset touchEnded:finger];
}

- (void)testDefersTheSystemGesturesOnlyAtTheBottomEdgeWhereTheKeyboardComesInFromWhenItsWindowFillsTheScreen {
  UIWindow* window = [self windowOfTheWholeScreen];
  [self showTheController:_controller in:window];
  XCTAssertEqual((NSUInteger) _controller.preferredScreenEdgesDeferringSystemGestures, (NSUInteger) UIRectEdgeBottom);
}

- (void)testLeavesTheEdgesOfASmallerWindowToTheSystemWhichResizesItFromThere {
  UIWindow* window = [self windowOfTheWholeScreen];
  window.frame     = CGRectInset(window.frame, 40, 40);
  [self showTheController:_controller in:window];
  XCTAssertEqual((NSUInteger) _controller.preferredScreenEdgesDeferringSystemGestures, (NSUInteger) UIRectEdgeNone);
}

- (void)testTellsTheSystemToAskForTheDeferredEdgesAgainWhenItsWindowIsResized {
  DeferredEdgesRecorder* recorder = [[DeferredEdgesRecorder alloc] initWithScreenView:_screenView input:_input];
  UIWindow*              window   = [self windowOfTheWholeScreen];
  [self showTheController:recorder in:window];
  recorder.updates = 0;
  window.frame     = CGRectInset(window.frame, 40, 40);
  [window layoutIfNeeded];
  XCTAssertGreaterThan(recorder.updates, 0);
}

- (UIWindow*)windowOfTheWholeScreen {
  UIWindowScene* scene  = (UIWindowScene*) UIApplication.sharedApplication.connectedScenes.anyObject;
  UIWindow*      window = [[UIWindow alloc] initWithWindowScene:scene];
  window.frame          = scene.screen.bounds;
  return window;
}

- (void)showTheController:(AltoViewController*)controller in:(UIWindow*)window {
  window.rootViewController = controller;
  window.hidden             = NO;
  [window layoutIfNeeded];
}

- (void)testTappingLobbyAsksBeforeSwitchingTheAltoOff {
  QuestionViewController* question = [self tapLobby];
  XCTAssertTrue([question isKindOfClass:QuestionViewController.class]);
  XCTAssertEqualObjects(question.title, @"Back to the Lobby?");
  XCTAssertEqualObjects([question.answers valueForKey:@"title"], (@[ @"Cancel", @"Back to the Lobby" ]));
}

- (void)testWarnsThatEveryAltoOfTheRoomIsSwitchedOff {
  XCTAssertEqualObjects([self tapLobby].message, @"The Alto is switched off, and whatever it had in memory is lost.");
  XCTAssertEqualObjects([self tapLobbyInARoom].message, @"The Altos are switched off, and whatever they had in memory is lost.");
}

- (void)testAsksTheSameBeforeLeavingForADemoAndLeavesOnceConfirmed {
  __block int left = 0;
  [self showTheRecorder];
  [_recorder askToLeaveAndThen:^{
    left++;
  }];
  QuestionViewController* question = (QuestionViewController*) _recorder.presented;
  XCTAssertEqualObjects(question.title, @"Back to the Lobby?");
  XCTAssertEqual(left, 0);
  [self choose:@"Back to the Lobby" in:question];
  XCTAssertEqual(left, 1);
  XCTAssertEqual(_lobbyRequests.requests, 0);
}

- (void)testAsksBeforeAnAltoIsPoweredOffAndPowersItOffOnceConfirmed {
  __block int poweredOff = 0;
  [self showTheRecorder];
  [_recorder askToPowerOff:"Alan" andThen:^{
    poweredOff++;
  }];
  QuestionViewController* question = (QuestionViewController*) _recorder.presented;
  XCTAssertEqualObjects(question.title, @"Power off Alan?");
  XCTAssertEqualObjects(question.message, @"Whatever it has in memory is lost. Its disks stay as they are.");
  XCTAssertEqualObjects([question.answers valueForKey:@"title"], (@[ @"Cancel", @"Power off" ]));
  [self choose:@"Cancel" in:question];
  XCTAssertEqual(poweredOff, 0);
  [self choose:@"Power off" in:question];
  XCTAssertEqual(poweredOff, 1);
}

- (void)testConfirmingTellsTheDelegateToGoBackToTheLobby {
  [self choose:@"Back to the Lobby" in:[self tapLobby]];
  XCTAssertEqual(_lobbyRequests.requests, 1);
}

- (void)testCancellingKeepsTheAltoRunning {
  [self choose:@"Cancel" in:[self tapLobby]];
  XCTAssertEqual(_lobbyRequests.requests, 0);
}

- (void)testTheSnapshotButtonAsksTheDelegateToSaveAtOnce {
  [self showTheRecorder];
  [[self rightPanelOf:_recorder].snapshotButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertEqual(_lobbyRequests.saves, 1);
  XCTAssertNil(_recorder.presented);
}

- (void)testThePauseButtonOfThePanelAndTheResumeButtonOverTheRoomAskTheDelegate {
  [self showTheRecorder];
  [[self rightPanelOf:_recorder].pauseButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertEqual(_lobbyRequests.pauses, 1);
  [_recorder.pausedView.resumeButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertEqual(_lobbyRequests.pauses, 2);
  XCTAssertNil(_recorder.presented);
}

- (void)testEachChangeOfSetupWhileTheRoomRunsTellsTheDelegateAndThatOfTheRoomButtonByTheKeyboardToo {
  [self showTheRecorder];
  [self turn:_recorder.setupView.appearanceView.hardwareSoundSwitch on:NO];
  XCTAssertEqual(_lobbyRequests.changes, 1);
  [self turn:_recorder.setupView.skipSwitch on:NO];
  XCTAssertEqual(_lobbyRequests.changes, 2);
  [_recorder hideTheRoomButtonOrBringItBack];
  XCTAssertEqual(_lobbyRequests.changes, 3);
}

- (void)waitForStart:(AltoViewController*)controller {
  const RoomSetup setup(KeptSetup::none(), SetupValues(), SetupValues().withSwitch(SetupSetting::TITLE_BARS, false));
  [controller showSetup:setup.values() skips:setup.skips() choosesAStart:YES];
  [controller waitForStartWith:setup text:SetupText::ofASnapshot() start:@"Ready" back:@"Back"];
  [controller.view layoutIfNeeded];
}

- (VeiledRoomView*)veilOf:(AltoViewController*)controller {
  for (UIView* view in controller.view.subviews) {
    if ([view isKindOfClass:VeiledRoomView.class]) {
      return (VeiledRoomView*) view;
    }
  }
  return nil;
}

- (void)testWaitsForStartWithSetupBesideTheVeiledRoomOnAnIPad {
  RoomScreensView* roomScreens = [self showARoom];
  [self waitForStart:_controller];
  const CGRect panel = [_controller.panels panelAtEdge:Edge::RIGHT].frame;
  XCTAssertTrue(_controller.isWaiting);
  XCTAssertTrue([_controller.panels isOpenAtEdge:Edge::RIGHT]);
  XCTAssertTrue([self rightPanelOf:_controller].showsSetup);
  XCTAssertFalse(roomScreens.showsTitles);
  XCTAssertEqual(CGRectGetWidth(panel), 417);
  XCTAssertLessThanOrEqual(CGRectGetMaxX(roomScreens.frame), CGRectGetMinX(panel));
  XCTAssertEqualObjects([self veilOf:_controller].noticeLabel.text, @"Nothing runs until START.");
  XCTAssertFalse([self veilOf:_controller].noticeLabel.hidden);
  XCTAssertTrue([[_controller.view hitTest:CGPointMake(200, 600) withEvent:nil] isDescendantOfView:[self veilOf:_controller]]);
}

- (void)testCoversThePageOfAnUprightIPhoneWithSetupOnlyUntilTheRoomStarts {
  [self showARoom];
  [self layOutThePage:IPHONE_SE_PAGE];
  [self waitForStart:_controller];
  XCTAssertLessThanOrEqual(CGRectGetMinX([_controller.panels panelAtEdge:Edge::RIGHT].frame), 0);
  [_controller start];
  [_controller openSetup];
  [_controller.view layoutIfNeeded];
  XCTAssertEqual(CGRectGetMinX([_controller.panels panelAtEdge:Edge::RIGHT].frame), 37.5);
}

- (void)testStartsWithStartOrReturnAndShowsThePanelAgain {
  [self showTheRecorder];
  [self waitForStart:_recorder];
  XCTAssertEqual(_recorder.keyCommands.count, 1u);
  XCTAssertEqualObjects(_recorder.keyCommands.firstObject.input, @"\r");
  XCTAssertEqual((NSInteger) _recorder.keyCommands.firstObject.modifierFlags, 0);
  [UIApplication.sharedApplication sendAction:_recorder.keyCommands.firstObject.action to:_recorder from:nil forEvent:nil];
  [_recorder.setupView.goButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertEqual(_lobbyRequests.starts, 2);
  [_recorder start];
  XCTAssertFalse(_recorder.isWaiting);
  XCTAssertNil([self veilOf:_recorder]);
  XCTAssertFalse([self rightPanelOf:_recorder].showsSetup);
  XCTAssertTrue([_recorder.panels isOpenAtEdge:Edge::RIGHT]);
  XCTAssertEqual(_recorder.keyCommands.count, 2u);
}

- (void)testGivesNothingToTheAltoAndKeepsNothingWhileItWaitsAndLeavesWithNoQuestion {
  __block int  left = 0;
  InputDevices untouched;
  [self showTheRecorder];
  [self waitForStart:_recorder];
  [_recorder pressesBegan:_pressesOfA withEvent:nil];
  [_recorder mouseLeftButtonPressed:YES];
  [_recorder mouseRightButtonPressed:YES];
  XCTAssertFalse(_paced->pacer()->isAnyKeyDown());
  XCTAssertTrue(InputDevicesComparison::buttonsReadAlike(_devices, untouched));
  [self turn:_recorder.setupView.appearanceView.roomButtonSwitch on:NO];
  XCTAssertEqual(_lobbyRequests.changes, 0);
  [_recorder.setupView.backButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertEqual(_lobbyRequests.returns, 1);
  [_recorder askToLeaveAndThen:^{
    left++;
  }];
  XCTAssertEqual(left, 1);
  XCTAssertNil(_recorder.presented);
}

- (void)testItsTileOpensSetupWhileTheRoomRunsAndDoneReturnsToThePanel {
  RoomScreensView* roomScreens = [self showARoom];
  const CGFloat    wide        = CGRectGetWidth(roomScreens.frame);
  [_controller.panels openAtEdge:Edge::RIGHT];
  [[self rightPanelOf:_controller].setupButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  [_controller.view layoutIfNeeded];
  XCTAssertTrue([self rightPanelOf:_controller].showsSetup);
  XCTAssertNil([self veilOf:_controller]);
  XCTAssertLessThan(CGRectGetWidth(roomScreens.frame), wide);
  [_controller.panels swipeFrom:CGPointMake(600, 600) by:RIGHTWARDS];
  XCTAssertTrue([_controller.panels isOpenAtEdge:Edge::RIGHT]);
  [_controller.setupView.goButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  [_controller.view layoutIfNeeded];
  XCTAssertFalse([self rightPanelOf:_controller].showsSetup);
  XCTAssertTrue([_controller.panels isOpenAtEdge:Edge::RIGHT]);
  XCTAssertEqual(CGRectGetWidth(roomScreens.frame), wide);
}

- (void)testTheHelpOfAThingTakesThePlaceOfSetup {
  [self showARoom];
  [_controller openSetup];
  [_controller openTheHelpOn:@"keyboard"];
  XCTAssertFalse([self rightPanelOf:_controller].showsSetup);
  XCTAssertFalse([self rightPanelOf:_controller].usingInterimPart.folded);
}

- (void)testSaysOverTheMiddleOfTheAltoThatTheRoomIsPausedUntilItGoesOn {
  [self showTheRecorder];
  XCTAssertNil(_recorder.pausedView.superview);
  [_recorder showPaused:YES];
  [_recorder.view layoutIfNeeded];
  XCTAssertEqual(_recorder.pausedView.superview, _recorder.view);
  XCTAssertEqualObjects(_recorder.pausedView.wordLabel.text, @"Paused");
  XCTAssertTrue(CGRectContainsRect(_recorder.view.bounds, _recorder.pausedView.frame));
  XCTAssertGreaterThanOrEqual(CGRectGetHeight(_recorder.pausedView.resumeButton.frame), 44);
  XCTAssertEqualObjects([self rightPanelOf:_recorder].pauseButton.tileTitle, @"Resume");
  [_recorder showPaused:NO];
  XCTAssertNil(_recorder.pausedView.superview);
  XCTAssertEqualObjects([self rightPanelOf:_recorder].pauseButton.tileTitle, @"Pause");
}

- (void)testKeepsTheSignOfAPausedRoomInThePartThatTheRightPanelLeavesAsItOpensAndCloses {
  [self showTheRecorder];
  [_recorder showPaused:YES];
  [_recorder.panels openAtEdge:Edge::RIGHT];
  const CGFloat edgeOfThePanel = CGRectGetMinX([_recorder.panels panelAtEdge:Edge::RIGHT].frame);
  XCTAssertFalse(_recorder.pausedView.hidden);
  XCTAssertEqualWithAccuracy(_recorder.pausedView.center.x, edgeOfThePanel / 2, 0.5);
  XCTAssertLessThanOrEqual(CGRectGetMaxX(_recorder.pausedView.frame), edgeOfThePanel);
  [_recorder.panels closeAtEdge:Edge::RIGHT];
  XCTAssertEqualWithAccuracy(_recorder.pausedView.center.x, CGRectGetMidX(_recorder.view.bounds), 0.5);
}

- (void)testHidesTheSignOfAPausedRoomWhileTheRightPanelOfAnIPhoneLeavesNoRoomForIt {
  [self showTheRecorder];
  _recorder.view.frame = CGRectMake(0, 0, 375, 667);
  [_recorder showPaused:YES];
  [_recorder.panels openAtEdge:Edge::RIGHT];
  XCTAssertTrue(_recorder.pausedView.hidden);
  [_recorder.panels closeAtEdge:Edge::RIGHT];
  XCTAssertFalse(_recorder.pausedView.hidden);
}

- (void)testTheResumeButtonOverTheRoomLooksPressedInWhiteAsItIsLightBlue {
  [self showTheRecorder];
  [_recorder showPaused:YES];
  UIButton* resume = _recorder.pausedView.resumeButton;
  [resume sendActionsForControlEvents:UIControlEventTouchDown];
  NSArray<UIView*>* veils = [resume.subviews filteredArrayUsingPredicate:[NSPredicate predicateWithFormat:@"class == %@", PressedVeil.class]];
  XCTAssertEqual(veils.count, 1u);
  XCTAssertEqualObjects(veils.firstObject.backgroundColor, PressedVeil.onLightBlue);
}

- (void)testTheStoryButtonOfADemoThatHasOneAsksTheDelegateForItWithNoQuestion {
  [self showTheRecorder];
  XCTAssertTrue([self rightPanelOf:_recorder].storyButton.hidden);
  [_recorder offerStory];
  XCTAssertFalse([self rightPanelOf:_recorder].storyButton.hidden);
  [[self rightPanelOf:_recorder].storyButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertEqual(_lobbyRequests.readings, 1);
  XCTAssertNil(_recorder.presented);
}

- (void)testLeavesTheKeysToWhatItPresents {
  [self showTheRecorder];
  _recorder.presented = [[UIViewController alloc] init];
  [_recorder pressesBegan:_pressesOfA withEvent:nil];
  XCTAssertFalse(_paced->pacer()->isAnyKeyDown());
  _recorder.presented = nil;
  [_recorder pressesBegan:_pressesOfA withEvent:nil];
  XCTAssertTrue(_paced->pacer()->isAnyKeyDown());
}

- (void)testShowsTheScreensOfARoomInPlaceOfTheScreenOnThePageFreeOfThePanels {
  RoomScreensView* roomScreens = [self roomScreens];
  [_controller showRoomScreens:roomScreens];
  [self layOutThePage];
  XCTAssertEqual(roomScreens.superview, _controller.view);
  XCTAssertNotEqual(_screenView.superview, _controller.view);
  XCTAssertTrue(CGRectEqualToRect(roomScreens.frame, IPAD_11_PRO_PAGE), @"%@", NSStringFromCGRect(roomScreens.frame));
  [_controller.panels openAtEdge:Edge::BOTTOM];
  [_controller.view layoutIfNeeded];
  XCTAssertTrue(CGRectEqualToRect(roomScreens.frame, CGRectMake(0, 0, 834, 924)), @"%@", NSStringFromCGRect(roomScreens.frame));
}

- (void)testShowsTheScreensOfARoomOnceThePageShowsTheScreen {
  [self layOutThePage];
  RoomScreensView* roomScreens = [self roomScreens];
  [_controller showRoomScreens:roomScreens];
  [_controller.view layoutIfNeeded];
  XCTAssertEqual(roomScreens.superview, _controller.view);
  XCTAssertEqual(_screenView.superview, roomScreens);
  XCTAssertEqual(_controller.view.subviews.firstObject, roomScreens);
  XCTAssertTrue(CGRectEqualToRect(roomScreens.frame, IPAD_11_PRO_PAGE), @"%@", NSStringFromCGRect(roomScreens.frame));
}

- (void)testShowsTheBackgroundImageBehindTheScreensOfARoom {
  [self layOutThePage];
  RoomScreensView* roomScreens = [self roomScreens];
  [_controller showRoomScreens:roomScreens];
  [_controller showBackgroundOf:runOnBackgroundImageThat("fill") inFolder:folderWithTheBackgroundImage()];
  XCTAssertNotNil([self imageBehindTheScreen].image);
  XCTAssertEqual(_controller.view.subviews[1], roomScreens);
}

- (void)testLeavesTheFingersOffEveryScreenOfARoomInTheOverview {
  [self layOutThePage];
  [_controller showRoomScreens:[self roomScreens]];
  XCTAssertEqual(_screenView.gestureRecognizers.count, 0u);
}

- (void)testOffersTheOverviewInTheRightPanelOfARoom {
  [self layOutThePage];
  XCTAssertTrue([self rightPanelOf:_controller].overviewButton.hidden);
  [_controller showRoomScreens:[self roomScreens]];
  XCTAssertFalse([self rightPanelOf:_controller].overviewButton.hidden);
}

- (void)testTheOverviewButtonTakesTheRoomBackToTheOverviewWithTheFocusWhereItWas {
  RoomScreensView* roomScreens = [self roomScreens];
  [self layOutThePage];
  [_controller showRoomScreens:roomScreens];
  _stage->enlarge(1);
  [[self rightPanelOf:_controller].overviewButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertTrue(_stage->stop() == RoomStop::OVERVIEW);
  XCTAssertEqual(_stage->focused().value_or(-1), 1);
}

- (void)testTheButtonOfTheRoomOpensTheRightPanel {
  RoomScreensView* roomScreens = [self showARoom];
  [roomScreens.panelButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertTrue([_controller.panels isOpenAtEdge:Edge::RIGHT]);
}

- (void)testTheRoundButtonStaysInItsPlaceOverTheOpenPanelAndClosesIt {
  RoomScreensView* roomScreens = [self showARoom];
  UIButton*        lit         = [self rightPanelOf:_controller].roundButton;
  [_controller.panels closeAtEdge:Edge::RIGHT];
  XCTAssertTrue(lit.hidden);
  [roomScreens.panelButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertFalse(lit.hidden);
  XCTAssertTrue(CGRectEqualToRect([_controller.view convertRect:lit.bounds fromView:lit], [_controller.view convertRect:roomScreens.panelButton.bounds fromView:roomScreens.panelButton]));
  [lit sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertFalse([_controller.panels isOpenAtEdge:Edge::RIGHT]);
  XCTAssertTrue(lit.hidden);
}

- (void)testThePanelHasNoRoundButtonWhileTheRoomHidesItsOwn {
  [self showARoom];
  RightPanelView* panel = [self rightPanelOf:_controller];
  [_controller.panels openAtEdge:Edge::RIGHT];
  [self turn:panel.setupView.appearanceView.roomButtonSwitch on:NO];
  XCTAssertTrue(panel.roundButton.hidden);
  [self turn:panel.setupView.appearanceView.roomButtonSwitch on:YES];
  XCTAssertFalse(panel.roundButton.hidden);
}

- (void)testTheTilesOpenAndCloseTheKeyboardAndTheKeyset {
  [self layOutThePage];
  RightPanelView* panel = [self rightPanelOf:_controller];
  [panel.keyboardButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  [panel.keysetButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertTrue([_controller.panels isOpenAtEdge:Edge::BOTTOM]);
  XCTAssertTrue([_controller.panels isOpenAtEdge:Edge::LEFT]);
  [panel.keyboardButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  [panel.keysetButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertFalse([_controller.panels isOpenAtEdge:Edge::BOTTOM]);
  XCTAssertFalse([_controller.panels isOpenAtEdge:Edge::LEFT]);
}

- (void)turn:(UISwitch*)control on:(BOOL)on {
  control.on = on;
  [control sendActionsForControlEvents:UIControlEventValueChanged];
  [_controller.view layoutIfNeeded];
}

- (void)testTheSwitchOfTheTitleBarsHidesOnlyTheTitles {
  RoomScreensView* roomScreens = [self showARoom];
  UISwitch*        titleBars   = [self rightPanelOf:_controller].setupView.appearanceView.titleBarsSwitch;
  XCTAssertTrue(titleBars.on);
  [self turn:titleBars on:NO];
  XCTAssertFalse(roomScreens.showsTitles);
  XCTAssertTrue(roomScreens.showsRoomButton);
  [self turn:titleBars on:YES];
  XCTAssertTrue(roomScreens.showsTitles);
}

- (void)testTheSwitchOfTheRoomButtonHidesItAndTheHomeIndicatorAndLeavesThePanelOpen {
  RoomScreensView* roomScreens = [self showARoom];
  UISwitch*        roomButton  = [self rightPanelOf:_controller].setupView.appearanceView.roomButtonSwitch;
  XCTAssertTrue(roomButton.on);
  [_controller.panels openAtEdge:Edge::RIGHT];
  [self turn:roomButton on:NO];
  XCTAssertFalse(roomScreens.showsRoomButton);
  XCTAssertTrue(roomScreens.showsTitles);
  XCTAssertTrue(_controller.prefersHomeIndicatorAutoHidden);
  XCTAssertTrue([_controller.panels isOpenAtEdge:Edge::RIGHT]);
}

- (void)testTheSwitchOfTheAppearanceShowsTheCableAndTheDevices {
  RoomScreensView* roomScreens = [self showAWiredRoom];
  UISwitch*        wiring      = [self rightPanelOf:_controller].setupView.appearanceView.wiringSwitch;
  XCTAssertTrue(roomScreens.showsWiring);
  XCTAssertTrue(wiring.on);
  wiring.on = NO;
  [wiring sendActionsForControlEvents:UIControlEventValueChanged];
  XCTAssertFalse(roomScreens.showsWiring);
}

- (void)testTheAltosOfTheAppearanceChooseHowEachAltoIsDrawn {
  RoomScreensView* roomScreens = [self showAWiredRoom];
  XCTAssertTrue(roomScreens.portrait == AltoPortrait::SCREEN);
  [[self rightPanelOf:_controller].setupView.appearanceView.altos chooseAt:2];
  XCTAssertTrue(roomScreens.portrait == AltoPortrait::WHOLE);
  XCTAssertFalse(_stage->drawing().empty());
}

- (void)testADrawingOfTheAltosChosenInTheAppearanceGoesToTheOverviewTheOneAlreadyChosenToo {
  LookChoiceSwatches* altos = [self rightPanelOf:_controller].setupView.appearanceView.altos;
  [self showAWiredRoom];
  _stage->enlarge(1);
  for (int time = 0; time < 2; time++) {
    [altos chooseAt:2];
    XCTAssertTrue(_stage->stop() == RoomStop::OVERVIEW);
    _stage->enlarge(1);
  }
  [altos chooseAt:0];
  XCTAssertTrue(_stage->stop() == RoomStop::FILL);
}

- (void)testTheSwitchOfTheAppearanceStaysAsChosenOnASmallPageToo {
  RoomScreensView* roomScreens = [self showAWiredRoom];
  UISwitch*        wiring      = [self rightPanelOf:_controller].setupView.appearanceView.wiringSwitch;
  [self layOutThePage:CGRectMake(0, 0, 280, 280)];
  XCTAssertTrue(wiring.on);
  wiring.on = NO;
  [wiring sendActionsForControlEvents:UIControlEventValueChanged];
  [self layOutThePage:CGRectMake(0, 0, 290, 290)];
  XCTAssertFalse(wiring.on);
  XCTAssertFalse(roomScreens.showsWiring);
}

- (void)testSaysHowToBringTheRoomButtonBackOnceThePanelIsClosed {
  [self showARoom];
  PassingNotice* notice = [self hint];
  [_controller.panels openAtEdge:Edge::RIGHT];
  [self turn:[self rightPanelOf:_controller].setupView.appearanceView.roomButtonSwitch on:NO];
  XCTAssertTrue(notice.hidden);
  XCTAssertFalse(_controller.hold.enabled);
  [_controller.panels closeAtEdge:Edge::RIGHT];
  [_controller.view layoutIfNeeded];
  XCTAssertFalse(notice.hidden);
  XCTAssertTrue(_controller.hold.enabled);
  XCTAssertEqualObjects(notice.text, @(RoomButton::howToBringBack().c_str()));
  [_controller hideTheRoomButtonOrBringItBack];
  [_controller.view layoutIfNeeded];
  XCTAssertTrue(notice.hidden);
}

- (void)hideTheRoomButton {
  [_controller hideTheRoomButtonOrBringItBack];
  [_controller.view layoutIfNeeded];
}

- (void)testTheMarginsOfTheRoomTakeTheHoldWithABackgroundChosenToo {
  RoomScreensView* roomScreens = [self showARoom];
  [[self rightPanelOf:_controller].setupView.appearanceView.background chooseAt:2];
  [[self rightPanelOf:_controller].setupView.appearanceView.background sendActionsForControlEvents:UIControlEventValueChanged];
  [_controller.panels closeAtEdge:Edge::RIGHT];
  roomScreens.frame = CGRectInset(_controller.view.bounds, 60, 60);
  XCTAssertEqual([_controller.view hitTest:CGPointMake(30, 300) withEvent:nil], _controller.view);
}

- (void)testHoldingStillBringsTheRoomButtonBack {
  RoomScreensView* roomScreens = [self showARoom];
  XCTAssertFalse(_controller.hold.enabled);
  [self hideTheRoomButton];
  XCTAssertTrue(_controller.hold.enabled);
  XCTAssertEqual(_controller.hold.minimumPressDuration, RoomButton::HOLD_SECONDS);
  HoldFake* hold = [[HoldFake alloc] init];
  [_controller heldStill:hold];
  [_controller.view layoutIfNeeded];
  XCTAssertTrue(roomScreens.showsRoomButton);
  XCTAssertTrue([self rightPanelOf:_controller].setupView.appearanceView.roomButtonSwitch.on);
  XCTAssertFalse(_controller.hold.enabled);
}

- (void)testWithTheRoomButtonHiddenTheMouseButtonHeldOnTheBackgroundDoesNotReachTheAlto {
  [self showARoom];
  [self hideTheRoomButton];
  InputDevices untouched;
  [_controller pointerIsAt:CGPointMake(1, 1)];
  [_controller mouseLeftButtonPressed:YES];
  XCTAssertTrue(InputDevicesComparison::buttonsReadAlike(_devices, untouched));
  [_controller pointerIsAt:CGPointMake(CGRectGetMidX(_screenView.frame), CGRectGetMidY(_screenView.frame))];
  [_controller mouseLeftButtonPressed:YES];
  XCTAssertFalse(InputDevicesComparison::buttonsReadAlike(_devices, untouched));
}

- (PassingNotice*)hint {
  for (UIView* view in _controller.view.subviews) {
    if ([view isKindOfClass:PassingNotice.class]) {
      return (PassingNotice*) view;
    }
  }
  return nil;
}

- (RoomScreensView*)showAWiredRoom {
  const std::vector<RoomMachine> machines({ RoomMachine("101", TestRuns::printing(), true), RoomMachine("102", TestRuns::printingOnHyType(), true) });
  RoomScreensView*               roomScreens = [self roomScreens];
  _stage->wire(RoomWiring::of(Room("Wired", "", "", "", false, {}, "", "", machines, {})));
  [_controller showRoomScreens:roomScreens];
  [self layOutThePage];
  return roomScreens;
}

- (RoomScreensView*)showARoom {
  RoomScreensView* roomScreens = [self roomScreens];
  [self layOutThePage];
  [_controller showRoomScreens:roomScreens];
  [_controller.view layoutIfNeeded];
  return roomScreens;
}

- (void)testPaintsTheChosenBackgroundOverTheImageOfTheRoomAndGivesItBack {
  RoomScreensView* roomScreens = [self roomScreens];
  [self layOutThePage];
  [_controller showRoomScreens:roomScreens];
  [_controller showBackgroundOf:runOnBackgroundImageThat("fill") inFolder:folderWithTheBackgroundImage()];
  LookChoiceSwatches* background = [self rightPanelOf:_controller].setupView.appearanceView.background;
  [background chooseAt:2];
  NSArray<UIView*>* shown = _controller.view.subviews;
  XCTAssertEqualObjects(shown[1].backgroundColor, ([UIColor colorWithRed:0x80 / 255.0 green:0x80 / 255.0 blue:0x80 / 255.0 alpha:1]));
  XCTAssertTrue(CGRectEqualToRect(shown[1].frame, IPAD_11_PRO_PAGE), @"%@", NSStringFromCGRect(shown[1].frame));
  XCTAssertEqual(shown[2], roomScreens);
  XCTAssertEqualObjects(roomScreens.aloneColor, UIColor.clearColor);
  [background chooseAt:0];
  XCTAssertNotNil([self imageBehindTheScreen].image);
  XCTAssertEqual(_controller.view.subviews[1], roomScreens);
  XCTAssertEqualObjects(roomScreens.aloneColor, ([UIColor colorWithRed:0x24 / 255.0 green:0x48 / 255.0 blue:0x3e / 255.0 alpha:1]));
}

- (void)testShowsAnAltoAloneOnGrayInARoomThatSaysNoBackground {
  RoomScreensView* roomScreens = [self roomScreens];
  [_controller showRoomScreens:roomScreens];
  [_controller showBackgroundOf:TestRuns::on(Background::none()) inFolder:"/nowhere"];
  XCTAssertEqualObjects(roomScreens.aloneColor, ([UIColor colorWithRed:0x80 / 255.0 green:0x80 / 255.0 blue:0x80 / 255.0 alpha:1]));
}

- (void)testPutsTheChosenBorderAroundTheScreensOfTheRoom {
  RoomScreensView* roomScreens = [self roomScreens];
  [self layOutThePage];
  [_controller showRoomScreens:roomScreens];
  LookChoiceSwatches* border = [self rightPanelOf:_controller].setupView.appearanceView.border;
  XCTAssertEqualObjects(roomScreens.borderColor, UIColor.blackColor);
  [border chooseAt:2];
  XCTAssertEqualObjects(roomScreens.borderColor, UIColor.whiteColor);
  [border chooseAt:0];
  XCTAssertNil(roomScreens.borderColor);
}

- (void)testOffersNoOverviewForARoomOfOne {
  [self layOutThePage];
  _roomFocus = std::make_unique<RoomFocus>(std::vector<FocusableMachine*>{ &_firstMachine }, &_speaker);
  _stage     = std::make_shared<RoomStage>(_roomFocus.get(), 1, PageSize(606, 808));
  [_controller showRoomScreens:[[RoomScreensView alloc] initWithScreenViews:@[_screenView] titles:@[[[AltoTitleView alloc] initWithLabel:@"One"]] cards:@[[self card]] stage:_stage]];
  XCTAssertTrue([self rightPanelOf:_controller].overviewButton.hidden);
}

- (void)testPutsTheFingersOnTheScreenOfTheAltoFocused {
  [self layOutThePage];
  [_controller showRoomScreens:[self roomScreens]];
  [_controller followScreenView:_otherScreenView];
  XCTAssertEqual(_otherScreenView.gestureRecognizers.count, 4u);
}

- (void)testTakesTheFingersOffEveryScreenBackInTheOverview {
  [self layOutThePage];
  [_controller showRoomScreens:[self roomScreens]];
  [_controller followScreenView:_otherScreenView];
  [_controller followScreenView:nil];
  XCTAssertEqual(_otherScreenView.gestureRecognizers.count, 0u);
}

- (void)stopBeingActive {
  [NSNotificationCenter.defaultCenter postNotificationName:UIApplicationWillResignActiveNotification object:nil];
}

- (RoomScreensView*)roomScreens {
  _roomFocus       = std::make_unique<RoomFocus>(std::vector<FocusableMachine*>{ &_firstMachine, &_secondMachine }, &_speaker);
  _stage           = std::make_shared<RoomStage>(_roomFocus.get(), 2, PageSize(606, 808));
  _otherScreenView = [[AltoScreenView alloc] initWithScreen:&_screen];
  return [[RoomScreensView alloc] initWithScreenViews:@[_screenView, _otherScreenView] titles:@[[[AltoTitleView alloc] initWithLabel:@"One"], [[AltoTitleView alloc] initWithLabel:@"Two"]] cards:@[[self card], [self card]] stage:_stage];
}

- (AltoCardView*)card {
  return [[AltoCardView alloc] initWithLabel:@"One" run:TestRuns::blank() alone:NO];
}

- (void)showTheRecorder {
  _recorder            = [[PresentationRecorder alloc] initWithScreenView:_screenView input:_input];
  _lobbyRequests       = [[LobbyRequestCounter alloc] init];
  _recorder.delegate   = _lobbyRequests;
  _recorder.view.frame = IPAD_11_PRO_PAGE;
  [_recorder.view layoutIfNeeded];
}

- (QuestionViewController*)tapLobby {
  [self showTheRecorder];
  return [self questionOfTheLobbyButton];
}

- (QuestionViewController*)tapLobbyInARoom {
  [self showTheRecorder];
  [_recorder showRoomScreens:[self roomScreens]];
  return [self questionOfTheLobbyButton];
}

- (QuestionViewController*)questionOfTheLobbyButton {
  [[self rightPanelOf:_recorder].lobbyButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  return (QuestionViewController*) _recorder.presented;
}

- (void)choose:(NSString*)title in:(QuestionViewController*)question {
  for (QuestionAnswer* answer in question.answers) {
    if ([answer.title isEqualToString:title]) {
      answer.chosen();
    }
  }
}

- (RightPanelView*)rightPanelOf:(AltoViewController*)controller {
  for (UIView* view in [controller.panels panelAtEdge:Edge::RIGHT].subviews) {
    if ([view isKindOfClass:RightPanelView.class]) {
      return (RightPanelView*) view;
    }
  }
  return nil;
}

- (KeyboardPanelView*)keyboardPanel {
  for (UIView* view in [_controller.panels panelAtEdge:Edge::BOTTOM].subviews) {
    if ([view isKindOfClass:KeyboardPanelView.class]) {
      return (KeyboardPanelView*) view;
    }
  }
  return nil;
}

- (UIView*)inKeyboardPanel:(Class)viewClass {
  for (UIView* view in [self keyboardPanel].subviews) {
    if ([view isKindOfClass:viewClass]) {
      return view;
    }
  }
  return nil;
}

- (AltoKeyboardView*)keyboard {
  return (AltoKeyboardView*) [self inKeyboardPanel:AltoKeyboardView.class];
}

- (KeysetView*)keyset {
  for (UIView* view in [_controller.panels panelAtEdge:Edge::LEFT].subviews) {
    if ([view isKindOfClass:KeysetView.class]) {
      return (KeysetView*) view;
    }
  }
  return nil;
}

- (void)layOutThePage {
  [self layOutThePage:IPAD_11_PRO_PAGE];
}

- (void)layOutThePage:(CGRect)page {
  _controller.view.frame = page;
  [_controller.view layoutIfNeeded];
}

@end
