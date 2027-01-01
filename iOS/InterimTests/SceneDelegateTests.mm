#import "AltoCardView.h"
#import "AltoViewController.h"
#import "AppearanceView.h"
#import "CreditsViewController.h"
#import "DrivesView.h"
#import "EdgePanelsController.h"
#import "HelpPageViewController.h"
#import "HelpView.h"
#import "InterimBundle.hpp"
#import "KeptSetups_iOS.hpp"
#import "KeyboardPanelView.h"
#import "LobbyPalette.h"
#import "LoggedLines.h"
#import "PausedView.h"
#import "QuestionViewController.h"
#import "RightPanelView.h"
#import "RoomScreensView.h"
#import "RunListViewController.h"
#import "SaveSnapshotViewController.h"
#import "SceneDelegate.h"
#import "SetupView.h"
#import "SetupViewController.h"
#import "SoundEngineFake.h"
#import "StartChoiceViewController.h"
#import "TileButton.h"

#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>
#import <XCTest/XCTest.h>

#include "RunCatalogue.hpp"
#include "SetupSetting.hpp"
#include "SetupValues.hpp"
#include "fakes/MillisClockFake.hpp"
#include "files/PROMImageFiles.hpp"
#include "files/RunFolderFiles.hpp"
#include "help/SnapshotNotes.hpp"
#include "panels/Edge.hpp"
#include "room/RoomCatalogue.hpp"
#include "running/ConsoleSessionHost.hpp"
#include "running/RunSession.hpp"
#include "setup/KeptSetup.hpp"
#include "snapshots/OriginalPacks.hpp"
#include "snapshots/RoomFile.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <sstream>
#include <string>

static const std::string TWO_STATIONS = "two-stations.json";
static const std::string KEYTEST      = "keytest.json";
static const std::string XMSMALL      = "xmsmall.json";
static const std::string PYGMALION    = "pygmalion.json";
static const std::string MUSIC        = "music.json";
static const NSUInteger  PACK_BYTES   = 203 * 24 * 534;
static const int         NOT_THERE    = -1;
static const double      LIMIT        = 10;
static const double      TRY_SECONDS  = 0.01;
static NSString* const   SAVED_HERE   = @"Saved by SceneDelegateTests";
static NSString* const   YOURS        = @"Your snapshots";
static NSString* const   SUITE        = @"SceneDelegateTests";
static const std::string ELSEWHERE    = "rooms/elsewhere.json";

@interface SceneDelegateTests : XCTestCase
@end

@implementation SceneDelegateTests {
  UIWindowScene*   _scene;
  SoundEngineFake* _soundEngine;
  NSUserDefaults*  _defaults;
}

- (void)setUp {
  SoundEngineFake* soundEngine = [[SoundEngineFake alloc] init];
  _scene                       = (UIWindowScene*) UIApplication.sharedApplication.connectedScenes.anyObject;
  _soundEngine                 = soundEngine;
  ((SceneDelegate*) _scene.delegate).soundEngineMaker = ^{
    return (id<SoundEngine>) soundEngine;
  };
  _defaults = [[NSUserDefaults alloc] initWithSuiteName:SUITE];
  [_defaults removePersistentDomainForName:SUITE];
  ((SceneDelegate*) _scene.delegate).setupDefaults = _defaults;
  for (const std::string& demo : { "runs/" + XMSMALL, "runs/" + KEYTEST, "runs/" + PYGMALION, "runs/" + MUSIC, "rooms/" + TWO_STATIONS, ELSEWHERE }) {
    KeptSetups_iOS(_defaults).keep(demo, KeptSetup::none().with(SetupValues::ofInterim(), true));
  }
}

- (void)forgetEverySetup {
  [_defaults removePersistentDomainForName:SUITE];
}

- (void)tearDown {
  if ([[self shownController] isKindOfClass:AltoViewController.class]) {
    [(id<AltoViewControllerDelegate>) _scene.delegate altoViewControllerDidAskForLobby:[self alto]];
  }
  [_defaults removePersistentDomainForName:SUITE];
  ((SceneDelegate*) _scene.delegate).setupDefaults = NSUserDefaults.standardUserDefaults;
}

- (UIViewController*)shownController {
  return ((id<UIWindowSceneDelegate>) _scene.delegate).window.rootViewController;
}

- (AltoViewController*)alto {
  return (AltoViewController*) [self shownController];
}

- (void)dismissWhatIsPresented {
  UIViewController* shown  = [self shownController];
  NSDate*           giveUp = [NSDate dateWithTimeIntervalSinceNow:LIMIT];
  while (shown.presentedViewController != nil && giveUp.timeIntervalSinceNow > 0) {
    if (!shown.presentedViewController.isBeingPresented && !shown.presentedViewController.isBeingDismissed) {
      [shown dismissViewControllerAnimated:NO completion:nil];
    }
    [NSRunLoop.mainRunLoop runMode:NSDefaultRunLoopMode beforeDate:[NSDate dateWithTimeIntervalSinceNow:TRY_SECONDS]];
  }
  XCTAssertNil(shown.presentedViewController);
}

- (void)chooseTheRun:(const std::string&)file {
  const RunFolderFiles folder(InterimBundle::runFolder());
  const RunCatalogue   runs(&folder);
  int                  chosen = NOT_THERE;
  for (int index = 0; index < runs.size(); index++) {
    chosen = runs.run(index).file() == file ? index : chosen;
  }
  [(id<RunListDelegate>) _scene.delegate runList:nil didChooseRunAt:chosen];
}

- (void)openTheRun:(const std::string&)file {
  [self chooseTheRun:file];
  if (![[self shownController] isKindOfClass:AltoViewController.class]) {
    [(id<StartChoiceDelegate>) _scene.delegate startChoiceDidChooseScratch:nil];
  }
}

- (void)openTheRoom:(const std::string&)file {
  const RunFolderFiles folder(InterimBundle::roomFolder());
  const RoomCatalogue  rooms(&folder);
  int                  chosen = NOT_THERE;
  for (int index = 0; index < rooms.size(); index++) {
    chosen = rooms.file(index) == file ? index : chosen;
  }
  [(id<RunListDelegate>) _scene.delegate runList:nil didChooseRoomAt:chosen];
}

- (UIView*)viewOfClass:(Class)viewClass in:(UIView*)view {
  for (UIView* subview in view.subviews) {
    if ([subview isKindOfClass:viewClass]) {
      return subview;
    }
  }
  return nil;
}

- (RoomScreensView*)roomScreens {
  return (RoomScreensView*) [self viewOfClass:RoomScreensView.class in:[self alto].view];
}

- (UIButton*)typeButton {
  [[self alto].view layoutIfNeeded];
  return ((KeyboardPanelView*) [self viewOfClass:KeyboardPanelView.class in:[[self alto].panels panelAtEdge:Edge::BOTTOM]]).typeButton;
}

- (void)testOpensARunAsARoomOfOneAlto {
  [self openTheRun:XMSMALL];
  XCTAssertTrue([[self shownController] isKindOfClass:AltoViewController.class]);
  XCTAssertEqual([self roomScreens].titleViews.count, 1u);
  XCTAssertFalse([self roomScreens].hasOverview);
}

- (void)testPlaysARunWhoseAltoHasASoundDeviceOnTheEngineTheMakerGives {
  [self openTheRun:MUSIC];
  XCTAssertTrue(_soundEngine.render != nil);
}

- (void)testMakesASoundEngineForARunWhoseAltoHasNoSoundDeviceTooAsItsHardwareSounds {
  __block int makes = 0;
  ((SceneDelegate*) _scene.delegate).soundEngineMaker = ^{
    makes++;
    return (id<SoundEngine>) [[SoundEngineFake alloc] init];
  };
  [self openTheRun:XMSMALL];
  XCTAssertEqual(makes, 1);
}

- (DrivesView*)drivesOfTheFirstAlto {
  [[self roomScreens] openCardOfMachine:0];
  return [self roomScreens].openCard.drivesView;
}

- (NSURL*)fileNamed:(NSString*)name holding:(NSUInteger)bytes {
  NSURL* file = [NSURL fileURLWithPath:[NSTemporaryDirectory() stringByAppendingPathComponent:name]];
  [[NSMutableData dataWithLength:bytes] writeToURL:file atomically:YES];
  return file;
}

- (void)testChangesThePackOfARunningAltoForAFileAndGivesItBack {
  [self openTheRun:XMSMALL];
  DrivesView* const drives = [self drivesOfTheFirstAlto];
  [drives.delegate drives:drives didChoose:[self fileNamed:@"blank.dsk" holding:PACK_BYTES] forDrive:0];
  XCTAssertEqualObjects(drives.packLabels[0].text, @"blank.dsk (from Files)");
  XCTAssertEqualObjects([drives.delegate drives:drives packOfDrive:0], [NSMutableData dataWithLength:PACK_BYTES]);
  XCTAssertNil([self shownController].presentedViewController);
}

- (void)testKeepsThePackAndSaysWhyWhenTheFileIsNotOne {
  [self openTheRun:XMSMALL];
  DrivesView* const drives = [self drivesOfTheFirstAlto];
  [drives.delegate drives:drives didChoose:[self fileNamed:@"letter.dsk" holding:10] forDrive:0];
  XCTAssertEqualObjects(drives.packLabels[0].text, @"xmsmall.dsk");
  QuestionViewController* const said = (QuestionViewController*) [self shownController].presentedViewController;
  XCTAssertEqualObjects(said.titleLabel.text, @"Drive 0 keeps its pack");
  XCTAssertTrue([said.messageLabel.text containsString:@"letter.dsk holds 10 bytes"], @"%@", said.messageLabel.text);
  [self dismissWhatIsPresented];
}

- (void)testPausesTheRoomAndKeepsItPausedAfterAVisitToTheBackgroundUntilAskedToResume {
  [self openTheRoom:TWO_STATIONS];
  AltoViewController*            alto     = [self alto];
  id<AltoViewControllerDelegate> delegate = (id<AltoViewControllerDelegate>) _scene.delegate;
  [delegate altoViewControllerDidAskToPauseOrResume:alto];
  XCTAssertNotNil(alto.pausedView.superview);
  for (NSNotificationName name in @[ UIApplicationWillResignActiveNotification, UIApplicationDidEnterBackgroundNotification, UIApplicationWillEnterForegroundNotification, UIApplicationDidBecomeActiveNotification ]) {
    [NSNotificationCenter.defaultCenter postNotificationName:name object:UIApplication.sharedApplication];
  }
  XCTAssertNotNil(alto.pausedView.superview);
  [delegate altoViewControllerDidAskToPauseOrResume:alto];
  XCTAssertNil(alto.pausedView.superview);
}

- (void)testOpensARoomWithEveryAltoOfIt {
  [self openTheRoom:TWO_STATIONS];
  XCTAssertTrue([[self shownController] isKindOfClass:AltoViewController.class]);
  XCTAssertEqual([self roomScreens].titleViews.count, 2u);
  XCTAssertTrue([self roomScreens].hasOverview);
}

- (void)askForPower:(BOOL)on {
  [(id<RoomScreensViewDelegate>) _scene.delegate roomScreens:[self roomScreens] didAskForPower:on ofMachine:0];
}

- (void)testAsksBeforeItPowersAnAltoOffButNotToPowerItOn {
  [self openTheRoom:TWO_STATIONS];
  [self askForPower:YES];
  XCTAssertNil([self alto].presentedViewController);
  [self askForPower:NO];
  QuestionViewController* question = (QuestionViewController*) [self alto].presentedViewController;
  XCTAssertTrue([question isKindOfClass:QuestionViewController.class]);
  XCTAssertTrue([question.title hasPrefix:@"Power off "]);
  [self dismissWhatIsPresented];
}

- (void)testOpensTheHelpByItselfEachTimeARunOrARoomStarts {
  [self openTheRun:XMSMALL];
  XCTAssertTrue([[self alto].panels isOpenAtEdge:Edge::RIGHT]);
  [(id<AltoViewControllerDelegate>) _scene.delegate altoViewControllerDidAskForLobby:[self alto]];
  [self openTheRoom:TWO_STATIONS];
  XCTAssertTrue([[self alto].panels isOpenAtEdge:Edge::RIGHT]);
}

- (void)testKeepsTheScreensStillWhileTheHelpSlidesIn {
  [self openTheRoom:TWO_STATIONS];
  XCTAssertFalse(CGRectIsEmpty([self roomScreens].frame));
  XCTAssertEqual([self roomScreens].layer.animationKeys.count, 0u);
}

- (void)testOffersTypeForTheFocusedAltoOfARoomFromTheStart {
  [self openTheRoom:TWO_STATIONS];
  UIButton* type = [self typeButton];
  XCTAssertNotNil(type);
  XCTAssertFalse(type.hidden);
  [[self roomScreens] focusMachine:1];
  XCTAssertFalse(type.hidden);
}

- (void)testHeadsThePanelWithTheNameOfTheRoom {
  [self openTheRoom:TWO_STATIONS];
  RightPanelView* panel = (RightPanelView*) [self viewOfClass:RightPanelView.class in:[[self alto].panels panelAtEdge:Edge::RIGHT]];
  XCTAssertGreaterThan(panel.nameLabel.text.length, 0u);
}

- (void)testIgnoresATurnTheHelpOfTheRoomDoesNotHave {
  [self openTheRoom:TWO_STATIONS];
  [(id<HelpViewDelegate>) _scene.delegate helpView:nil didAskForTurn:99];
  XCTAssertNil([self roomScreens].openCard);
}

- (void)testShowsTheListAgainWhenTheUserAsksForTheRuns {
  [self openTheRun:XMSMALL];
  [(id<AltoViewControllerDelegate>) _scene.delegate altoViewControllerDidAskForLobby:[self alto]];
  UINavigationController* navigation = (UINavigationController*) [self shownController];
  XCTAssertTrue([navigation isKindOfClass:UINavigationController.class]);
  XCTAssertTrue([navigation.topViewController isKindOfClass:RunListViewController.class]);
}

- (BOOL)isSettledOn:(Class)pageClass {
  UINavigationController* navigation = (UINavigationController*) [self shownController];
  UIViewController*       page       = navigation.topViewController;
  return [page isKindOfClass:pageClass] && page.viewIfLoaded.window != nil && navigation.transitionCoordinator == nil;
}

- (void)waitForTheNavigationToSettleOn:(Class)pageClass {
  NSDate* const limit = [NSDate dateWithTimeIntervalSinceNow:LIMIT];
  while (![self isSettledOn:pageClass] && limit.timeIntervalSinceNow > 0) {
    [NSRunLoop.mainRunLoop runUntilDate:[NSDate dateWithTimeIntervalSinceNow:TRY_SECONDS]];
  }
  XCTAssertTrue([self isSettledOn:pageClass]);
}

- (void)testShowsTheGeneralHelpOverTheLobby {
  UINavigationController* navigation = (UINavigationController*) [self shownController];
  [self waitForTheNavigationToSettleOn:RunListViewController.class];
  [(id<RunListDelegate>) _scene.delegate runListDidAskForHelp:(RunListViewController*) navigation.topViewController];
  [self waitForTheNavigationToSettleOn:HelpPageViewController.class];
  [navigation popViewControllerAnimated:NO];
  [self waitForTheNavigationToSettleOn:RunListViewController.class];
}

- (void)testShowsTheTextOnTheAltoOverTheLobby {
  UINavigationController* navigation = (UINavigationController*) [self shownController];
  [self waitForTheNavigationToSettleOn:RunListViewController.class];
  [(id<RunListDelegate>) _scene.delegate runListDidAskForAbout:(RunListViewController*) navigation.topViewController];
  [self waitForTheNavigationToSettleOn:HelpPageViewController.class];
  XCTAssertEqualObjects(navigation.topViewController.title, @"The Xerox Alto");
  XCTAssertEqualObjects(navigation.topViewController.view.backgroundColor, LobbyPalette.beige);
  [navigation popViewControllerAnimated:NO];
  [self waitForTheNavigationToSettleOn:RunListViewController.class];
}

- (void)testShowsTheEncyclopediaAndItsEntriesOverTheLobby {
  UINavigationController*               navigation = (UINavigationController*) [self shownController];
  id<RunListDelegate, HelpViewDelegate> scene      = (id<RunListDelegate, HelpViewDelegate>) _scene.delegate;
  [self waitForTheNavigationToSettleOn:RunListViewController.class];
  [scene runList:(RunListViewController*) navigation.topViewController didAskToRead:@""];
  [self waitForTheNavigationToSettleOn:HelpPageViewController.class];
  XCTAssertEqualObjects(navigation.topViewController.title, @"Encyclopedia");
  XCTAssertEqualObjects(navigation.topViewController.view.backgroundColor, LobbyPalette.beige);
  [scene helpView:nil didAskToRead:@"pygmalion"];
  XCTAssertEqual(navigation.viewControllers.count, 3u);
  XCTAssertEqualObjects(navigation.topViewController.title, @"Encyclopedia");
  [navigation popToRootViewControllerAnimated:NO];
  [self waitForTheNavigationToSettleOn:RunListViewController.class];
}

- (UINavigationController*)encyclopediaOverTheRoom {
  [self openTheRun:XMSMALL];
  [(id<HelpViewDelegate>) _scene.delegate helpView:nil didAskToRead:@"pygmalion"];
  UINavigationController* encyclopedia = (UINavigationController*) [self alto].presentedViewController;
  XCTAssertTrue([encyclopedia isKindOfClass:UINavigationController.class]);
  return encyclopedia;
}

- (void)testReadsAnEntryOverTheWholeRoomWhichIsThereWhenItIsClosed {
  UINavigationController* encyclopedia = [self encyclopediaOverTheRoom];
  XCTAssertEqual(encyclopedia.modalPresentationStyle, UIModalPresentationFullScreen);
  XCTAssertTrue([encyclopedia.topViewController isKindOfClass:HelpPageViewController.class]);
  [(id<HelpViewDelegate>) _scene.delegate helpView:nil didAskToRead:@""];
  XCTAssertEqual(encyclopedia.viewControllers.count, 2u);
  UIBarButtonItem* close = encyclopedia.viewControllers.firstObject.navigationItem.leftBarButtonItem;
  [self waitForTheEncyclopediaToBeShown:encyclopedia];
  [UIApplication.sharedApplication sendAction:close.action to:close.target from:nil forEvent:nil];
  [self waitUntilNothingIsPresented];
  XCTAssertTrue([[self shownController] isKindOfClass:AltoViewController.class]);
}

- (UIButton*)storyButton {
  for (UIView* view in [[self alto].panels panelAtEdge:Edge::RIGHT].subviews) {
    if ([view isKindOfClass:RightPanelView.class]) {
      return ((RightPanelView*) view).storyButton;
    }
  }
  return nil;
}

- (void)testThePanelOfADemoWithAnEntryLeadsToItsStoryOverTheRoom {
  XCTSkipUnless([self hasThePack:@"pygmalion.dsk"], @"no pygmalion.dsk in the bundle");
  [self openTheRun:PYGMALION];
  XCTAssertFalse([self storyButton].hidden);
  [[self storyButton] sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  UINavigationController* encyclopedia = (UINavigationController*) [self alto].presentedViewController;
  XCTAssertTrue([encyclopedia isKindOfClass:UINavigationController.class]);
  XCTAssertEqualObjects(encyclopedia.topViewController.title, @"Encyclopedia");
  [self dismissWhatIsPresented];
}

- (void)testThePanelOfADemoWithNoEntryOffersNoStory {
  [self openTheRun:KEYTEST];
  XCTAssertNotNil([self storyButton]);
  XCTAssertTrue([self storyButton].hidden);
}

- (void)waitForTheEncyclopediaToBeShown:(UINavigationController*)encyclopedia {
  NSDate* const limit = [NSDate dateWithTimeIntervalSinceNow:LIMIT];
  while (encyclopedia.isBeingPresented && limit.timeIntervalSinceNow > 0) {
    [NSRunLoop.mainRunLoop runUntilDate:[NSDate dateWithTimeIntervalSinceNow:TRY_SECONDS]];
  }
  XCTAssertFalse(encyclopedia.isBeingPresented);
}

- (void)waitUntilNothingIsPresented {
  NSDate* const limit = [NSDate dateWithTimeIntervalSinceNow:LIMIT];
  while ([self shownController].presentedViewController != nil && limit.timeIntervalSinceNow > 0) {
    [NSRunLoop.mainRunLoop runUntilDate:[NSDate dateWithTimeIntervalSinceNow:TRY_SECONDS]];
  }
  XCTAssertNil([self shownController].presentedViewController);
}

- (void)testTheDoorsOfTheTextAboutInterimLeadToTheMuseumTheHelpAndTheCredits {
  UINavigationController*               navigation = (UINavigationController*) [self shownController];
  id<RunListDelegate, HelpViewDelegate> scene      = (id<RunListDelegate, HelpViewDelegate>) _scene.delegate;
  NSDictionary<NSString*, NSArray*>*    places     = @{
    @"museum.html" : @[ HelpPageViewController.class, @"The Xerox Alto" ],
    @"#lobbyHelp" : @[ HelpPageViewController.class, @"Using Interim" ],
    @"#credits" : @[ CreditsViewController.class, @"Credits" ]
  };
  [self waitForTheNavigationToSettleOn:RunListViewController.class];
  for (NSString* place in places) {
    [scene runListDidAskForAboutInterim:(RunListViewController*) navigation.topViewController];
    [self waitForTheNavigationToSettleOn:HelpPageViewController.class];
    XCTAssertEqualObjects(navigation.topViewController.title, @"About Interim");
    [scene helpView:nil didAskToEnter:place];
    [self waitForTheNavigationToSettleOn:places[place][0]];
    XCTAssertEqualObjects(navigation.topViewController.title, places[place][1]);
    [navigation popToRootViewControllerAnimated:NO];
    [self waitForTheNavigationToSettleOn:RunListViewController.class];
  }
}

- (BOOL)hasThePack:(NSString*)pack {
  NSString* restricted = [NSString stringWithUTF8String:InterimBundle::restrictedFolder().c_str()];
  return [NSFileManager.defaultManager fileExistsAtPath:[restricted stringByAppendingPathComponent:[@"disks/diablo/good" stringByAppendingPathComponent:pack]]];
}

- (void)testAsksBeforeLeavingARoomForTheDemo {
  XCTSkipUnless([self hasThePack:@"alto-boots.dsk44"], @"no alto-boots.dsk44 in the bundle");
  [self openTheRun:XMSMALL];
  [(id<HelpViewDelegate>) _scene.delegate helpView:nil didAskToOpen:@"runs/keytest.json"];
  XCTAssertTrue([[self alto].presentedViewController isKindOfClass:QuestionViewController.class]);
  [self dismissWhatIsPresented];
}

- (void)testClosesTheEncyclopediaBeforeItAsksToLeaveTheRoomForTheDemoOfAnEntry {
  XCTSkipUnless([self hasThePack:@"alto-boots.dsk44"], @"no alto-boots.dsk44 in the bundle");
  [self waitForTheEncyclopediaToBeShown:[self encyclopediaOverTheRoom]];
  [(id<HelpViewDelegate>) _scene.delegate helpView:nil didAskToOpen:@"runs/keytest.json"];
  [self waitForTheQuestionOverTheRoom];
}

- (void)waitForTheQuestionOverTheRoom {
  NSDate* const limit = [NSDate dateWithTimeIntervalSinceNow:LIMIT];
  while (![[self alto].presentedViewController isKindOfClass:QuestionViewController.class] && limit.timeIntervalSinceNow > 0) {
    [NSRunLoop.mainRunLoop runUntilDate:[NSDate dateWithTimeIntervalSinceNow:TRY_SECONDS]];
  }
  XCTAssertTrue([[self alto].presentedViewController isKindOfClass:QuestionViewController.class]);
  [self dismissWhatIsPresented];
}

- (void)testOpensTheDemoTheGeneralHelpAsksFor {
  XCTSkipUnless([self hasThePack:@"alto-boots.dsk44"], @"no alto-boots.dsk44 in the bundle");
  [(id<HelpViewDelegate>) _scene.delegate helpView:nil didAskToOpen:@"runs/keytest.json"];
  XCTAssertTrue([[self shownController] isKindOfClass:AltoViewController.class]);
  XCTAssertEqual([self roomScreens].titleViews.count, 1u);
}

- (NSURL*)writeASnapshot:(const RoomFile&)file {
  return [self writeASnapshot:file withoutTheDisksOf:""];
}

- (NSURL*)writeASnapshot:(const RoomFile&)file withoutTheDisksOf:(const std::string&)restricted {
  const PROMImageFiles proms(InterimBundle::promFolder());
  std::ostringstream   out;
  MillisClockFake      clock;
  ConsoleSessionHost   host(&clock, out);
  RunSession           session(file.room().machine(0).run(), &proms, restricted, &host);
  NSString* const      path = [NSTemporaryDirectory() stringByAppendingPathComponent:@"SceneDelegateTests.snapshot"];
  OriginalPacks(restricted).takenOutOf(RoomSnapshot({ session.snapshot() }).withRoomFile(file), file.room()).writeTo(path.fileSystemRepresentation);
  return [NSURL fileURLWithPath:path];
}

- (NSURL*)aSnapshotOfARoomTheAppDoesNotHave {
  return [self writeASnapshot:RoomFile("rooms/elsewhere.json", "{\"name\": \"Elsewhere\", \"machines\": [{\"label\": \"Alone\", \"drive0\": null}]}")];
}

- (void)pick:(NSURL*)file {
  UIDocumentPickerViewController* picker = [[UIDocumentPickerViewController alloc] initForOpeningContentTypes:@[ UTTypeItem ]];
  [(id<UIDocumentPickerDelegate>) _scene.delegate documentPicker:picker didPickDocumentsAtURLs:@[ file ]];
}

- (void)testOpensASnapshotFromAFileInTheRoomItCarriesThoughTheAppDoesNotHaveIt {
  [self pick:[self aSnapshotOfARoomTheAppDoesNotHave]];
  XCTAssertTrue([[self shownController] isKindOfClass:AltoViewController.class]);
  XCTAssertEqual([self roomScreens].titleViews.count, 1u);
}

- (void)testAsksBeforeLeavingARoomForASnapshotFromAFile {
  [self openTheRoom:TWO_STATIONS];
  [self pick:[self aSnapshotOfARoomTheAppDoesNotHave]];
  XCTAssertTrue([[self alto].presentedViewController isKindOfClass:QuestionViewController.class]);
  XCTAssertEqual([self roomScreens].titleViews.count, 2u);
  [self dismissWhatIsPresented];
}

- (void)testClosesTheEncyclopediaBeforeItAsksToLeaveTheRoomForASnapshotFromAFile {
  [self waitForTheEncyclopediaToBeShown:[self encyclopediaOverTheRoom]];
  [self pick:[self aSnapshotOfARoomTheAppDoesNotHave]];
  [self waitForTheQuestionOverTheRoom];
}

- (void)testSaysAndLogsWhyAFileThatIsNoSnapshotIsNotOpenedAndStaysInTheLobby {
  NSDate* const start = NSDate.date;
  NSURL* const file = [NSURL fileURLWithPath:[NSTemporaryDirectory() stringByAppendingPathComponent:@"SceneDelegateTests.txt"]];
  [@"no snapshot" writeToURL:file atomically:YES encoding:NSUTF8StringEncoding error:nil];
  [self pick:file];
  QuestionViewController* const question = (QuestionViewController*) [self shownController].presentedViewController;
  XCTAssertTrue([[self shownController] isKindOfClass:UINavigationController.class]);
  XCTAssertEqualObjects(question.title, @"Not opened");
  XCTAssertEqualObjects(question.message, @"this is not a snapshot of Interim");
  XCTAssertTrue([LoggedLines show:@"Interim: snapshot \"SceneDelegateTests\" refused: this is not a snapshot of Interim" since:start]);
  [self dismissWhatIsPresented];
}

- (void)testSaysWhichDiskASnapshotDoesNotCarryIsNotInTheApp {
  NSString* const folder = NSTemporaryDirectory();
  [[NSMutableData dataWithLength:PACK_BYTES] writeToFile:[folder stringByAppendingPathComponent:@"nowhere.dsk"] atomically:YES];
  [self pick:[self writeASnapshot:RoomFile("rooms/light.json", "{\"machines\": [{\"label\": \"Alone\", \"drive0\": \"nowhere.dsk\"}]}") withoutTheDisksOf:folder.fileSystemRepresentation]];
  QuestionViewController* const question = (QuestionViewController*) [self shownController].presentedViewController;
  XCTAssertEqualObjects(question.message, @"the disk nowhere.dsk is not here, and this snapshot does not carry it whole");
  [self dismissWhatIsPresented];
}

- (void)testDeclaresTheSnapshotsAsItsOwnFilesSoThatFilesAndAirDropOpenThemInIt {
  UTType* const type = [UTType typeWithFilenameExtension:@"snapshot"];
  XCTAssertEqualObjects(type.identifier, @"com.consultar.interim.snapshot");
}

- (NSInteger)rowsOfTheUserIn:(StartChoiceViewController*)choice {
  const NSInteger last = [choice numberOfSectionsInTableView:choice.tableView] - 1;
  return [[choice tableView:choice.tableView titleForHeaderInSection:last] isEqualToString:YOURS] ? [choice tableView:choice.tableView numberOfRowsInSection:last] : 0;
}

- (int)rowOfWhatIsSavedHereIn:(StartChoiceViewController*)choice {
  const NSInteger saved = [self rowsOfTheUserIn:choice];
  for (int row = 0; row < saved; row++) {
    if ([[choice fileOfSnapshotAt:row].lastPathComponent hasPrefix:SAVED_HERE]) {
      return row;
    }
  }
  return NOT_THERE;
}

- (void)testLogsTheRoomThatStartsFromScratch {
  NSDate* const start = NSDate.date;
  [self openTheRun:XMSMALL];
  XCTAssertTrue([LoggedLines show:@" starts, 1 Alto, from scratch" since:start]);
}

- (void)testAsksForANameWhenTheUserSaves {
  [self openTheRun:XMSMALL];
  [(id<AltoViewControllerDelegate>) _scene.delegate altoViewControllerDidAskToSave:[self alto]];
  UINavigationController* sheet = (UINavigationController*) [self alto].presentedViewController;
  XCTAssertTrue([sheet.topViewController isKindOfClass:SaveSnapshotViewController.class]);
  [(id<SaveSnapshotViewControllerDelegate>) _scene.delegate saveSnapshotDidCancel:nil];
  [self dismissWhatIsPresented];
}

- (StartChoiceViewController*)choiceAfterSavingWithDisks:(BOOL)disks withROMs:(BOOL)roms {
  [self openTheRun:XMSMALL];
  [(id<AltoViewControllerDelegate>) _scene.delegate altoViewControllerDidAskToSave:[self alto]];
  [(id<SaveSnapshotViewControllerDelegate>) _scene.delegate saveSnapshot:nil didChoose:SAVED_HERE withNotes:SnapshotNotes("One Alto", "Ada") withDisks:disks withROMs:roms];
  [self dismissWhatIsPresented];
  [(id<AltoViewControllerDelegate>) _scene.delegate altoViewControllerDidAskForLobby:[self alto]];
  [self chooseTheRun:XMSMALL];
  return (StartChoiceViewController*) ((UINavigationController*) [self shownController]).topViewController;
}

- (void)testSavesWithoutTheDisksNorTheROMsWhenTheUserSaysSo {
  StartChoiceViewController* choice = [self choiceAfterSavingWithDisks:NO withROMs:NO];
  XCTAssertTrue([choice isKindOfClass:StartChoiceViewController.class]);
  const int row = [self rowOfWhatIsSavedHereIn:choice];
  XCTAssertNotEqual(row, NOT_THERE);
  const RoomSnapshot saved([choice fileOfSnapshotAt:row].fileSystemRepresentation);
  const Room         room = saved.roomFile().room();
  XCTAssertFalse(saved.hasPROMs());
  XCTAssertEqual(saved.notes().text(), "One Alto\nBy Ada");
  XCTAssertEqual(OriginalPacks::neededBy(saved, room).size(), 1u);
  [self pick:[choice fileOfSnapshotAt:row]];
  XCTAssertTrue([[self shownController] isKindOfClass:AltoViewController.class]);
  [NSFileManager.defaultManager removeItemAtURL:[choice fileOfSnapshotAt:row] error:nil];
}

- (void)testOffersWhatTheUserSavedWithTheFileOfTheRunInsideTheNextTimeTheRunIsOpened {
  StartChoiceViewController* choice = [self choiceAfterSavingWithDisks:YES withROMs:YES];
  XCTAssertTrue([choice isKindOfClass:StartChoiceViewController.class]);
  const int row = [self rowOfWhatIsSavedHereIn:choice];
  XCTAssertNotEqual(row, NOT_THERE);
  const RoomFile     today("runs/" + XMSMALL, "{}");
  const RoomSnapshot saved([choice fileOfSnapshotAt:row].fileSystemRepresentation);
  XCTAssertEqual(saved.roomFileOr(today).json(), RoomFile("runs/" + XMSMALL, RunFolderFiles(InterimBundle::runFolder()).text(XMSMALL)).withSetup(SetupValues::ofInterim()).json());
  XCTAssertEqual(saved.notes().text(), "One Alto\nBy Ada");
  [choice deleteSnapshotAt:row];
  XCTAssertEqual([self rowOfWhatIsSavedHereIn:choice], NOT_THERE);
}

- (id<AltoViewControllerDelegate>)roomDelegate {
  return (id<AltoViewControllerDelegate>) _scene.delegate;
}

- (void)testShowsSetupBeforeARoomNeverStartedRunsAndKeepsItAtStart {
  [self forgetEverySetup];
  [self openTheRun:XMSMALL];
  XCTAssertTrue([self alto].isWaiting);
  XCTAssertTrue(KeptSetups_iOS(_defaults).of("runs/" + XMSMALL).isEmpty());
  [self alto].setupView.appearanceView.titleBarsSwitch.on = NO;
  [[self alto].setupView.goButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertFalse([self alto].isWaiting);
  XCTAssertFalse(KeptSetups_iOS(_defaults).of("runs/" + XMSMALL).values().isOn(SetupSetting::TITLE_BARS));
  XCTAssertTrue(KeptSetups_iOS(_defaults).of("runs/" + XMSMALL).skips());
  XCTAssertTrue(KeptSetups_iOS(_defaults).last().areThoseOf(KeptSetups_iOS(_defaults).of("runs/" + XMSMALL).values()));
}

- (void)testStartsAtOnceTheRoomThatSkipsSetupWithWhatIsKeptOfIt {
  KeptSetups_iOS(_defaults).keep("rooms/" + TWO_STATIONS, KeptSetup::none().with(SetupValues::ofInterim().withSwitch(SetupSetting::TITLE_BARS, false), true));
  [self openTheRoom:TWO_STATIONS];
  XCTAssertFalse([self alto].isWaiting);
  XCTAssertFalse([self roomScreens].showsTitles);
}

- (void)testGoesBackFromSetupAndKeepsNothingOfWhatWasTouched {
  [self forgetEverySetup];
  [self openTheRun:XMSMALL];
  [[self alto].setupView.backButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertTrue([[self shownController] isKindOfClass:UINavigationController.class]);
  XCTAssertTrue(KeptSetups_iOS(_defaults).of("runs/" + XMSMALL).isEmpty());
}

- (void)testKeepsAtOnceEachChangeWhileTheRoomRuns {
  [self openTheRun:XMSMALL];
  UISwitch* hardwareSound = [self alto].setupView.appearanceView.hardwareSoundSwitch;
  hardwareSound.on        = NO;
  [hardwareSound sendActionsForControlEvents:UIControlEventValueChanged];
  XCTAssertFalse(KeptSetups_iOS(_defaults).of("runs/" + XMSMALL).values().isOn(SetupSetting::HARDWARE_SOUND));
}

- (void)testAsksAboutWhatASnapshotFromAFileProposesAndYoursIsKeptWhereItIsNotTaken {
  const RoomFile file(ELSEWHERE, "{\"name\": \"Elsewhere\", \"setup\": {\"titleBars\": false}, \"machines\": [{\"label\": \"Alone\", \"drive0\": null}]}");
  NSURL* const   snapshot = [self writeASnapshot:file];
  [self pick:snapshot];
  XCTAssertTrue([self alto].isWaiting);
  XCTAssertEqualObjects([self alto].setupView.backButton.accessibilityLabel, @"Lobby");
  XCTAssertEqualObjects([self alto].setupView.startLabel.text, @"SceneDelegateTests");
  XCTAssertTrue([self alto].setupView.appearanceView.titleBarsSwitch.on);
  [[self roomDelegate] altoViewControllerDidAskToStart:[self alto]];
  [[self roomDelegate] altoViewControllerDidAskForLobby:[self alto]];
  [self pick:snapshot];
  XCTAssertFalse([self alto].isWaiting);
}

- (void)testSavesASnapshotWithTheSetupOfTheRoomThatRuns {
  KeptSetups_iOS(_defaults).keep("runs/" + XMSMALL, KeptSetup::none().with(SetupValues::ofInterim().withSwitch(SetupSetting::TITLE_BARS, false), true));
  StartChoiceViewController* choice = [self choiceAfterSavingWithDisks:NO withROMs:NO];
  const int                  row    = [self rowOfWhatIsSavedHereIn:choice];
  XCTAssertNotEqual(row, NOT_THERE);
  XCTAssertTrue(choice.offersSetup);
  XCTAssertFalse(RoomSnapshot([choice fileOfSnapshotAt:row].fileSystemRepresentation).roomFile().room().setup().isOn(SetupSetting::TITLE_BARS));
  [choice deleteSnapshotAt:row];
}

@end
