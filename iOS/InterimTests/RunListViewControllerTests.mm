#import "CreditsViewController.h"
#import "ResourceFilesFake.hpp"
#import "RunFolderFake.hpp"
#import "RunListViewController.h"

#import <XCTest/XCTest.h>

#include "RunCatalogue.hpp"
#include "room/RoomCatalogue.hpp"

#include <memory>
#include <string>

static const char* const GAMES                  = "{\"name\": \"Games\", \"description\": \"Alto games\", \"screenshot\": \"screenshots/games.png\", \"drive0\": \"disks/games.dsk\"}";
static const char* const SMALLTALK_80           = "{\"name\": \"Smalltalk-80\", \"controlRAM\": \"3K\", \"drive0\": \"disks/maststlk.dsk\"}";
static const char* const BROKEN                 = "{\"name\": ";
static const char* const SMALLTALK_76           = "{\"name\": \"Smalltalk-76\", \"featured\": true, \"drive0\": \"disks/xmsmall.dsk\"}";
static const char* const MUSIC_AND_GAMES        = "{\"name\": \"Music and games\", \"description\": \"Side by side\", \"machines\": [{\"label\": \"Alto I\", \"system\": \"Alto I\", \"drive0\": \"disks/music.dsk\"}, {\"label\": \"Alto II\", \"screenshot\": \"screenshots/games.png\", \"drive0\": \"disks/games.dsk\"}]}";
static const char* const GAMES_TWICE            = "{\"name\": \"Games twice\", \"machines\": [{\"label\": \"One\", \"screenshot\": \"screenshots/games.png\", \"drive0\": \"disks/games.dsk\"}, {\"label\": \"Two\", \"screenshot\": \"screenshots/games.png\", \"drive0\": \"disks/games.dsk\"}]}";
static const char* const GREEN                  = "{\"name\": \"Green\", \"backgroundColor\": \"#24483e\", \"drive0\": null}";
static const char* const PAPER                  = "{\"name\": \"Paper\", \"backgroundColor\": \"#f3ead2\", \"drive0\": null}";
static const char* const IVY                    = "{\"name\": \"Ivy\", \"drive0\": null, \"trident0\": \"disks/trident/ivy.dsk300\"}";
static const char* const PAPER_ROOM             = "{\"name\": \"Paper room\", \"backgroundColor\": \"#f3ead2\", \"machines\": [{\"label\": \"One\", \"screenshot\": \"screenshots/games.png\", \"drive0\": \"disks/games.dsk\"}]}";
static const char* const GAMES_WITH_SOUND       = "{\"name\": \"Games\", \"topics\": [\"games\"], \"utilityPort\": \"loudspeaker\", \"drive0\": \"disks/games.dsk\"}";
static const char* const CLOCK                  = "{\"name\": \"Clock\", \"topics\": [\"demos\"], \"drive0\": null}";
static const char* const READY                  = "{\"name\": \"Ready\", \"topics\": [\"smalltalk\"], \"snapshots\": [{\"label\": \"Ready\", \"file\": \"snapshots/ready.snapshot\"}], \"machines\": [{\"label\": \"One\", \"printer\": \"dover\", \"drive0\": null}]}";
static const char* const NOWHERE                = "{\"name\": \"Nowhere\", \"machines\": [{\"label\": \"Nope\"}]}";
static const char* const MAZE                   = "{\"name\": \"Maze\", \"screenshot\": \"screenshots/maze.png\", \"machines\": [{\"label\": \"101\", \"screenshot\": \"screenshots/games.png\", \"drive0\": \"disks/games.dsk\"}]}";
static const CGSize      THUMBNAIL_SIZE         = {160, 120};
static const CGSize      COMPACT_THUMBNAIL_SIZE = {96, 72};
static const CGSize      SCREENSHOT             = {4, 3};
static const CGSize      ROOM_SCREENSHOT        = {8, 6};

@interface RunListDelegateSpy : NSObject <RunListDelegate>

@property(nonatomic, readonly) NSMutableArray<NSNumber*>* chosen;
@property(nonatomic, readonly) NSMutableArray<NSNumber*>* chosenRooms;
@property(nonatomic, readonly) int                        helpRequests;
@property(nonatomic, readonly) int                        aboutRequests;

@end

@implementation RunListDelegateSpy

- (instancetype)init {
  self = [super init];
  if (self) {
    _chosen      = [NSMutableArray array];
    _chosenRooms = [NSMutableArray array];
  }
  return self;
}

- (void)runList:(RunListViewController*)runList didChooseRunAt:(int)index {
  [_chosen addObject:@(index)];
}

- (void)runList:(RunListViewController*)runList didChooseRoomAt:(int)index {
  [_chosenRooms addObject:@(index)];
}

- (void)runListDidAskForHelp:(RunListViewController*)runList {
  _helpRequests++;
}

- (void)runListDidAskForAbout:(RunListViewController*)runList {
  _aboutRequests++;
}

@end

@interface RunListViewControllerTests : XCTestCase
@end

@implementation RunListViewControllerTests {
  RunFolderFake                  _folder;
  RunFolderFake                  _roomFolder;
  ResourceFilesFake              _files;
  std::string                    _restricted;
  std::unique_ptr<RunCatalogue>  _catalogue;
  std::unique_ptr<RoomCatalogue> _rooms;
  RunListDelegateSpy*            _delegate;
  RunListViewController*         _controller;
}

- (void)setUp {
  _restricted = std::string(NSTemporaryDirectory().fileSystemRepresentation) + "InterimTests-RunList";
  _folder.add("games.json", GAMES);
  _folder.add("st80-maststlk.json", SMALLTALK_80);
  _folder.add("broken.json", BROKEN);
  _files.add(_restricted + "/disks/games.dsk");
  _files.add(_restricted + "/disks/xmsmall.dsk");
  _delegate = [[RunListDelegateSpy alloc] init];
  [self listTheFolder];
}

- (void)listTheFolder {
  _catalogue  = std::make_unique<RunCatalogue>(&_folder);
  _rooms      = std::make_unique<RoomCatalogue>(&_roomFolder);
  _controller = [[RunListViewController alloc] initWithCatalogue:_catalogue.get() rooms:_rooms.get() restricted:_restricted files:&_files delegate:_delegate];
  [_controller loadViewIfNeeded];
}

- (void)listTheFolderWithRooms {
  _roomFolder.add("music-games.json", MUSIC_AND_GAMES);
  _roomFolder.add("games-twice.json", GAMES_TWICE);
  _roomFolder.add("nowhere.json", NOWHERE);
  [self listTheFolder];
}

- (UIListContentConfiguration*)contentOfRow:(NSInteger)row inSection:(NSInteger)section {
  UITableViewCell* cell = [_controller tableView:_controller.tableView cellForRowAtIndexPath:[NSIndexPath indexPathForRow:row inSection:section]];
  return (UIListContentConfiguration*) cell.contentConfiguration;
}

- (void)listTheFolderWithAFeaturedRun {
  _folder.add("xmsmall.json", SMALLTALK_76);
  [self listTheFolder];
}

- (UIWindow*)windowShowingTheList {
  UIWindowScene* scene  = (UIWindowScene*) UIApplication.sharedApplication.connectedScenes.anyObject;
  UIWindow*      window = [[UIWindow alloc] initWithWindowScene:scene];
  window.rootViewController = [[UINavigationController alloc] initWithRootViewController:_controller];
  window.hidden             = NO;
  [window layoutIfNeeded];
  return window;
}

- (NSInteger)rows {
  return [_controller tableView:_controller.tableView numberOfRowsInSection:0];
}

- (NSIndexPath*)row:(NSInteger)row {
  return [NSIndexPath indexPathForRow:row inSection:0];
}

- (UIListContentConfiguration*)contentOfRow:(NSInteger)row {
  UITableViewCell* cell = [_controller tableView:_controller.tableView cellForRowAtIndexPath:[NSIndexPath indexPathForRow:row inSection:0]];
  return (UIListContentConfiguration*) cell.contentConfiguration;
}

- (void)testListsTheRunsOnTheSmalltalkDesktop {
  UIWindow* window = [self windowShowingTheList];
  XCTAssertTrue(CGColorGetPattern(_controller.tableView.backgroundColor.CGColor) != NULL);
  window.hidden = YES;
}

- (void)testShowsTheRowOfARunOnItsBackgroundColorWithItsTextsLegibleOnIt {
  _folder.add("a-green.json", GREEN);
  _folder.add("b-paper.json", PAPER);
  [self listTheFolder];
  UITableViewCell* green = [_controller tableView:_controller.tableView cellForRowAtIndexPath:[self row:0]];
  UITableViewCell* paper = [_controller tableView:_controller.tableView cellForRowAtIndexPath:[self row:1]];
  XCTAssertEqualObjects(green.backgroundConfiguration.backgroundColor, ([UIColor colorWithRed:0x24 / 255.0 green:0x48 / 255.0 blue:0x3e / 255.0 alpha:1]));
  XCTAssertEqual(green.overrideUserInterfaceStyle, UIUserInterfaceStyleDark);
  XCTAssertEqual(paper.overrideUserInterfaceStyle, UIUserInterfaceStyleLight);
}

- (void)testKeepsThePlainRowOfARunWithNoBackgroundColor {
  UITableViewCell* games = [_controller tableView:_controller.tableView cellForRowAtIndexPath:[self row:0]];
  XCTAssertEqualObjects(games.backgroundConfiguration.backgroundColor, UIBackgroundConfiguration.listGroupedCellConfiguration.backgroundColor);
  XCTAssertEqual(games.overrideUserInterfaceStyle, UIUserInterfaceStyleUnspecified);
}

- (void)testKeepsItsTitleOnAnOpaqueBarOverTheDesktop {
  UINavigationBarAppearance* bar = _controller.navigationItem.scrollEdgeAppearance;
  XCTAssertNotNil(bar.backgroundColor);
  XCTAssertEqual(CGColorGetAlpha(bar.backgroundColor.CGColor), 1);
}

- (void)testIsTitledTheLobby {
  XCTAssertEqualObjects(_controller.title, @"Interim Alto Lobby");
}

- (void)testShowsTheAppIconBeforeItsTitle {
  UIBarButtonItem* item = _controller.navigationItem.leftBarButtonItem;
  UIImageView*     icon = (UIImageView*) item.customView;
  XCTAssertTrue([icon isKindOfClass:UIImageView.class]);
  XCTAssertEqual(icon.image.size.width, 36);
  XCTAssertEqual(icon.image.size.height, 36);
  if (@available(iOS 26.0, *)) {
    XCTAssertTrue(item.hidesSharedBackground);
  }
}

- (void)testAsksForTheGeneralHelpFromItsBarBesideTheCredits {
  UIBarButtonItem* help = _controller.navigationItem.rightBarButtonItems.lastObject;
  XCTAssertEqual(_controller.navigationItem.rightBarButtonItems.count, 2u);
  XCTAssertEqualObjects(help.title, @"Help");
  [UIApplication.sharedApplication sendAction:help.action to:help.target from:nil forEvent:nil];
  XCTAssertEqual(_delegate.helpRequests, 1);
}

- (UIButton*)aboutButton {
  return (UIButton*) _controller.tableView.tableHeaderView.subviews.firstObject;
}

- (void)testAsksForTheTextOnTheAltoFromTheTopOfTheList {
  XCTAssertEqualObjects([self aboutButton].configuration.title, @"A museum you can use");
  [[self aboutButton] sendActionsForControlEvents:UIControlEventTouchUpInside];
  XCTAssertEqual(_delegate.aboutRequests, 1);
}

- (void)testGivesTheTopOfTheListTheHeightOfItsTextsAtTheWidthOfThePage {
  UIWindow*    window = [self windowShowingTheList];
  UIView*      header = _controller.tableView.tableHeaderView;
  const CGSize wanted = [header systemLayoutSizeFittingSize:CGSizeMake(_controller.tableView.bounds.size.width, 0) withHorizontalFittingPriority:UILayoutPriorityRequired verticalFittingPriority:UILayoutPriorityFittingSizeLevel];
  XCTAssertGreaterThan(header.frame.size.height, 44);
  XCTAssertEqualWithAccuracy(header.frame.size.height, wanted.height, 0.5);
  window.hidden = YES;
}

- (void)testShowsTheCreditsFromItsBar {
  UINavigationController* navigation = [[UINavigationController alloc] initWithRootViewController:_controller];
  UIBarButtonItem*        credits    = _controller.navigationItem.rightBarButtonItem;
  XCTAssertEqualObjects(credits.title, @"Credits");
  [UIApplication.sharedApplication sendAction:credits.action to:credits.target from:nil forEvent:nil];
  XCTAssertTrue([navigation.viewControllers.lastObject isKindOfClass:CreditsViewController.class]);
}

- (void)testListsTheRunsOfTheCatalogueInItsOrder {
  XCTAssertEqual([_controller tableView:_controller.tableView numberOfRowsInSection:0], 2);
  XCTAssertEqualObjects([self contentOfRow:0].text, @"Games");
  XCTAssertEqualObjects([self contentOfRow:1].text, @"Smalltalk-80");
}

- (void)testDescribesARunAndDetailsItsAltoControlRAMAndPacks {
  XCTAssertEqualObjects([self contentOfRow:0].secondaryText, @"Alto games\nAlto II XM · 1K control RAM · drive 0: games.dsk");
}

- (NSArray<NSString*>*)iconsOf:(UIListContentConfiguration*)content {
  NSMutableArray<NSString*>* icons = [NSMutableArray array];
  NSAttributedString*        text  = content.secondaryAttributedText;
  [text enumerateAttribute:NSAttachmentAttributeName inRange:NSMakeRange(0, text.length) options:0 usingBlock:^(NSTextAttachment* icon, NSRange range, BOOL* stop) {
    if (icon != nil) {
      XCTAssertNotNil(icon.image);
      [icons addObject:icon.accessibilityLabel];
    }
  }];
  return icons;
}

- (void)testDrawsWhatARunHasBeforeItsDetails {
  _folder.add("a-games.json", GAMES_WITH_SOUND);
  [self listTheFolder];
  XCTAssertEqualObjects([self iconsOf:[self contentOfRow:0]], (@[ @"Games", @"Sound" ]));
  XCTAssertTrue([[self contentOfRow:0].secondaryAttributedText.string hasSuffix:@"Alto II XM · 1K control RAM · drive 0: games.dsk"]);
}

- (void)testDrawsThatARunIsADemo {
  _folder.add("a-clock.json", CLOCK);
  [self listTheFolder];
  XCTAssertEqualObjects([self iconsOf:[self contentOfRow:0]], @[ @"Demos" ]);
}

- (void)testDrawsNoIconOnARunThatSaysNothingOfItself {
  XCTAssertEqualObjects([self iconsOf:[self contentOfRow:0]], @[]);
}

- (void)testDrawsThatARoomIsReadyToUseOnlyWhenTheAppHasItsSnapshot {
  _roomFolder.add("ready.json", READY);
  [self listTheFolder];
  XCTAssertEqualObjects([self iconsOf:[self contentOfRow:0 inSection:0]], (@[ @"Smalltalk", @"Printer" ]));
  _files.add(_restricted + "/snapshots/ready.snapshot");
  XCTAssertEqualObjects([self iconsOf:[self contentOfRow:0 inSection:0]], (@[ @"Ready to use", @"Smalltalk", @"Printer" ]));
}

- (void)testMarksARunWhosePacksTheAppLacksAsUnavailable {
  XCTAssertTrue([[self contentOfRow:1].secondaryText hasSuffix:@"\nNot in the app: ./fetch-resources.sh, then build again"]);
}

- (void)testSendsWhoLacksThePackOfIvyToTheScriptThatBuildsIt {
  _folder.add("a-ivy.json", IVY);
  [self listTheFolder];
  XCTAssertTrue([[self contentOfRow:0].secondaryText hasSuffix:@"\nNot in the app: ./build-ivy-pack.sh, then build again"]);
}

- (void)testExplainsWhichPackTheAppLacksWhenTheUserTapsAnUnavailableRun {
  UIWindow* window = [self windowShowingTheList];
  [_controller tableView:_controller.tableView didSelectRowAtIndexPath:[self row:1]];
  UIAlertController* alert = (UIAlertController*) _controller.presentedViewController;
  XCTAssertTrue([alert isKindOfClass:UIAlertController.class]);
  XCTAssertEqualObjects(alert.title, @"Smalltalk-80");
  XCTAssertEqualObjects(alert.message, @"The app was built without maststlk.dsk.\n\nRun ./fetch-resources.sh and, when it ends, build the app again.");
  XCTAssertEqualObjects(_delegate.chosen, @[]);
  window.hidden = YES;
}

- (void)testLetsTheUserChooseAnAvailableRun {
  NSIndexPath* games = [NSIndexPath indexPathForRow:0 inSection:0];
  [_controller tableView:_controller.tableView didSelectRowAtIndexPath:games];
  XCTAssertEqualObjects(_delegate.chosen, @[ @0 ]);
}

- (void)testShowsTheNoScreenshotPlaceholderWhenTheAppLacksTheScreenshot {
  XCTAssertTrue(CGSizeEqualToSize([self contentOfRow:0].image.size, THUMBNAIL_SIZE));
  XCTAssertTrue(CGSizeEqualToSize([self contentOfRow:1].image.size, THUMBNAIL_SIZE));
}

- (void)testShowsTheThumbnailsSmallerInTheCompactWidthOfAnIPhone {
  _controller.traitOverrides.horizontalSizeClass = UIUserInterfaceSizeClassCompact;
  [_controller updateTraitsIfNeeded];
  XCTAssertTrue(CGSizeEqualToSize([self contentOfRow:0].imageProperties.maximumSize, COMPACT_THUMBNAIL_SIZE));
  XCTAssertTrue(CGSizeEqualToSize([self contentOfRow:0].imageProperties.reservedLayoutSize, COMPACT_THUMBNAIL_SIZE));
}

- (void)testShowsTheThumbnailsWholeInTheRegularWidthOfAnIPad {
  _controller.traitOverrides.horizontalSizeClass = UIUserInterfaceSizeClassRegular;
  [_controller updateTraitsIfNeeded];
  XCTAssertTrue(CGSizeEqualToSize([self contentOfRow:0].imageProperties.maximumSize, THUMBNAIL_SIZE));
  XCTAssertTrue(CGSizeEqualToSize([self contentOfRow:0].imageProperties.reservedLayoutSize, THUMBNAIL_SIZE));
}

- (void)saveScreenshot:(NSString*)name ofSize:(CGSize)size {
  NSString* folder = [NSString stringWithUTF8String:(_restricted + "/screenshots").c_str()];
  [NSFileManager.defaultManager createDirectoryAtPath:folder withIntermediateDirectories:YES attributes:nil error:nil];
  UIGraphicsImageRendererFormat* format = [UIGraphicsImageRendererFormat preferredFormat];
  format.scale                          = 1;
  UIImage* screenshot = [[[UIGraphicsImageRenderer alloc] initWithSize:size format:format] imageWithActions:^(UIGraphicsImageRendererContext* context) {
    [UIColor.whiteColor setFill];
    [context fillRect:CGRectMake(0, 0, size.width, size.height)];
  }];
  [UIImagePNGRepresentation(screenshot) writeToFile:[folder stringByAppendingPathComponent:name] atomically:YES];
  _files.add(_restricted + "/screenshots/" + name.UTF8String);
}

- (void)testShowsTheScreenshotOfARunWhenTheAppHasIt {
  [self saveScreenshot:@"games.png" ofSize:SCREENSHOT];
  XCTAssertTrue(CGSizeEqualToSize([self contentOfRow:0].image.size, SCREENSHOT));
}

- (void)testShowsOnARoomThatSaysNoScreenshotTheScreenshotOfItsFirstAlto {
  [self saveScreenshot:@"games.png" ofSize:SCREENSHOT];
  [self listTheFolderWithRooms];
  XCTAssertTrue(CGSizeEqualToSize([self contentOfRow:0 inSection:0].image.size, SCREENSHOT));
}

- (void)testShowsOnARoomThatSaysAScreenshotThatScreenshotInsteadOfItsFirstAlto {
  [self saveScreenshot:@"games.png" ofSize:SCREENSHOT];
  [self saveScreenshot:@"maze.png" ofSize:ROOM_SCREENSHOT];
  _roomFolder.add("maze.json", MAZE);
  [self listTheFolder];
  XCTAssertTrue(CGSizeEqualToSize([self contentOfRow:0 inSection:0].image.size, ROOM_SCREENSHOT));
}

- (void)testShowsTheNoScreenshotPlaceholderOnARoomWhoseScreenshotTheAppLacks {
  [self saveScreenshot:@"games.png" ofSize:SCREENSHOT];
  _roomFolder.add("maze.json", MAZE);
  [self listTheFolder];
  XCTAssertTrue(CGSizeEqualToSize([self contentOfRow:0 inSection:0].image.size, THUMBNAIL_SIZE));
}

- (void)testListsEveryRunWithNoRowToShowAllWhenNoRunIsFeatured {
  XCTAssertEqual([self rows], 2);
}

- (void)testListsOnlyTheFeaturedRunsThenARowToShowAllTheRuns {
  [self listTheFolderWithAFeaturedRun];
  XCTAssertEqual([self rows], 2);
  XCTAssertEqualObjects([self contentOfRow:0].text, @"Smalltalk-76");
  XCTAssertEqualObjects([self contentOfRow:1].text, @"Show all runs (3)");
}

- (void)testPassesTheCatalogueIndexOfAFeaturedRunChosen {
  [self listTheFolderWithAFeaturedRun];
  [_controller tableView:_controller.tableView didSelectRowAtIndexPath:[self row:0]];
  XCTAssertEqualObjects(_delegate.chosen, @[ @2 ]);
}

- (void)testShowsAllTheRunsWhenTheUserChoosesShowAllRuns {
  [self listTheFolderWithAFeaturedRun];
  [_controller tableView:_controller.tableView didSelectRowAtIndexPath:[self row:1]];
  XCTAssertEqual([self rows], 4);
  XCTAssertEqualObjects([self contentOfRow:0].text, @"Games");
  XCTAssertEqualObjects([self contentOfRow:2].text, @"Smalltalk-76");
  XCTAssertEqualObjects([self contentOfRow:3].text, @"Show featured runs");
  XCTAssertEqualObjects(_delegate.chosen, @[]);
}

- (void)testShowsTheFeaturedRunsAgainWhenTheUserChoosesShowFeaturedRuns {
  [self listTheFolderWithAFeaturedRun];
  [_controller tableView:_controller.tableView didSelectRowAtIndexPath:[self row:1]];
  [_controller tableView:_controller.tableView didSelectRowAtIndexPath:[self row:3]];
  XCTAssertEqual([self rows], 2);
  XCTAssertEqualObjects([self contentOfRow:1].text, @"Show all runs (3)");
}

- (void)testTellsWhyItLeavesOutTheRunsItCannotRead {
  XCTAssertEqualObjects([_controller tableView:_controller.tableView titleForFooterInSection:0],
                        @"the run broken.json is not JSON (expected a string, true, false, null or a list at character 10)");
}

- (void)testListsNoRoomSectionWhenTheAppHasNoRoom {
  XCTAssertEqual([_controller numberOfSectionsInTableView:_controller.tableView], 1);
  XCTAssertNil([_controller tableView:_controller.tableView titleForHeaderInSection:0]);
}

- (void)testListsTheRoomsInASectionBeforeTheRuns {
  [self listTheFolderWithRooms];
  XCTAssertEqual([_controller numberOfSectionsInTableView:_controller.tableView], 2);
  XCTAssertEqualObjects([_controller tableView:_controller.tableView titleForHeaderInSection:0], @"Rooms");
  XCTAssertEqualObjects([_controller tableView:_controller.tableView titleForHeaderInSection:1], @"Runs");
  XCTAssertEqual([_controller tableView:_controller.tableView numberOfRowsInSection:0], 2);
  XCTAssertEqualObjects([self contentOfRow:0 inSection:0].text, @"Games twice");
  XCTAssertEqualObjects([self contentOfRow:1 inSection:0].text, @"Music and games");
  XCTAssertEqualObjects([self contentOfRow:0 inSection:1].text, @"Games");
}

- (void)testShowsTheRowOfARoomOnItsBackgroundColorAndKeepsThePlainRowOfOneWithNone {
  _roomFolder.add("a-paper.json", PAPER_ROOM);
  [self listTheFolderWithRooms];
  UITableViewCell* paper = [_controller tableView:_controller.tableView cellForRowAtIndexPath:[NSIndexPath indexPathForRow:0 inSection:0]];
  UITableViewCell* plain = [_controller tableView:_controller.tableView cellForRowAtIndexPath:[NSIndexPath indexPathForRow:1 inSection:0]];
  XCTAssertEqualObjects(paper.backgroundConfiguration.backgroundColor, ([UIColor colorWithRed:0xf3 / 255.0 green:0xea / 255.0 blue:0xd2 / 255.0 alpha:1]));
  XCTAssertEqual(paper.overrideUserInterfaceStyle, UIUserInterfaceStyleLight);
  XCTAssertEqualObjects(plain.backgroundConfiguration.backgroundColor, UIBackgroundConfiguration.listGroupedCellConfiguration.backgroundColor);
  XCTAssertEqual(plain.overrideUserInterfaceStyle, UIUserInterfaceStyleUnspecified);
}

- (UIListContentConfiguration*)headerOfSection:(NSInteger)section {
  UITableViewHeaderFooterView* header = (UITableViewHeaderFooterView*) [_controller tableView:_controller.tableView viewForHeaderInSection:section];
  return (UIListContentConfiguration*) header.contentConfiguration;
}

- (void)testShowsBesideTheTitleOfEachSectionAShortHelp {
  [self listTheFolderWithRooms];
  XCTAssertEqualObjects([self headerOfSection:0].text, @"Rooms");
  XCTAssertEqualObjects([self headerOfSection:0].secondaryText, @"Spaces with several Altos connected over Ethernet");
  XCTAssertTrue([self headerOfSection:0].prefersSideBySideTextAndSecondaryText);
  XCTAssertEqualObjects([self headerOfSection:1].text, @"Runs");
  XCTAssertEqualObjects([self headerOfSection:1].secondaryText, @"One Alto");
  XCTAssertTrue([self headerOfSection:1].prefersSideBySideTextAndSecondaryText);
}

- (void)testShowsNoSectionHeaderWhenTheAppHasNoRoom {
  XCTAssertNil([_controller tableView:_controller.tableView viewForHeaderInSection:0]);
}

- (void)testDescribesARoomAndDetailsItsAltos {
  [self listTheFolderWithRooms];
  XCTAssertEqualObjects([self contentOfRow:1 inSection:0].secondaryText, @"Side by side\n2 Altos · Alto I · Alto II\nNot in the app: ./fetch-resources.sh, then build again");
  XCTAssertEqualObjects([self contentOfRow:0 inSection:0].secondaryText, @"2 Altos · One · Two");
}

- (void)testExplainsWhichPackTheAppLacksWhenTheUserTapsAnUnavailableRoom {
  [self listTheFolderWithRooms];
  UIWindow* window = [self windowShowingTheList];
  [_controller tableView:_controller.tableView didSelectRowAtIndexPath:[self row:1]];
  UIAlertController* alert = (UIAlertController*) _controller.presentedViewController;
  XCTAssertTrue([alert isKindOfClass:UIAlertController.class]);
  XCTAssertEqualObjects(alert.title, @"Music and games");
  XCTAssertEqualObjects(alert.message, @"The app was built without music.dsk.\n\nRun ./fetch-resources.sh and, when it ends, build the app again.");
  XCTAssertEqualObjects(_delegate.chosenRooms, @[]);
  window.hidden = YES;
}

- (void)testLetsTheUserChooseAnAvailableRoom {
  [self listTheFolderWithRooms];
  [_controller tableView:_controller.tableView didSelectRowAtIndexPath:[self row:0]];
  XCTAssertEqualObjects(_delegate.chosenRooms, @[ @0 ]);
  XCTAssertEqualObjects(_delegate.chosen, @[]);
}

- (void)testPassesTheCatalogueIndexOfARunChosenUnderTheRooms {
  [self listTheFolderWithRooms];
  [_controller tableView:_controller.tableView didSelectRowAtIndexPath:[NSIndexPath indexPathForRow:0 inSection:1]];
  XCTAssertEqualObjects(_delegate.chosen, @[ @0 ]);
}

- (void)testTellsWhyItLeavesOutTheRoomsItCannotRead {
  [self listTheFolderWithRooms];
  XCTAssertEqualObjects([_controller tableView:_controller.tableView titleForFooterInSection:0],
                        @"machine 1 of the room nowhere.json has no drive0: it names the pack of drive 0, or null");
}

@end
