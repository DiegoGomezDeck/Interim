#import "CreditsViewController.h"
#import "LobbyBandView.h"
#import "LobbyCaptionView.h"
#import "LobbyCardCell.h"
#import "LobbyIconImages.h"
#import "LobbyPalette.h"
#import "LobbyToolsView.h"
#import "QuestionViewController.h"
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
static const char* const PAPER_ROOM             = "{\"name\": \"Paper room\", \"backgroundColor\": \"#f3ead2\", \"machines\": [{\"label\": \"One\", \"screenshot\": \"screenshots/games.png\", \"drive0\": \"disks/games.dsk\"}]}";
static const char* const GAMES_WITH_SOUND       = "{\"name\": \"Games\", \"topics\": [\"games\"], \"utilityPort\": \"loudspeaker\", \"drive0\": \"disks/games.dsk\"}";
static const char* const CLOCK                  = "{\"name\": \"Clock\", \"topics\": [\"demos\"], \"drive0\": null}";
static const char* const MISSING_PACK           = "{\"name\": \"Missing\", \"topics\": [\"demos\"], \"drive0\": \"disks/missing.dsk\"}";
static const char* const DRAWN                  = "{\"name\": \"Drawn\", \"snapshots\": [{\"label\": \"Drawn\", \"file\": \"snapshots/drawn.snapshot\"}], \"drive0\": null}";
static const char* const READY                  = "{\"name\": \"Ready\", \"topics\": [\"smalltalk\"], \"snapshots\": [{\"label\": \"Ready\", \"file\": \"snapshots/ready.snapshot\"}], \"machines\": [{\"label\": \"One\", \"printer\": \"dover\", \"drive0\": null}]}";
static const char* const NOWHERE                = "{\"name\": \"Nowhere\", \"machines\": [{\"label\": \"Nope\"}]}";
static const char* const MAZE                   = "{\"name\": \"Maze\", \"screenshot\": \"screenshots/maze.png\", \"machines\": [{\"label\": \"101\", \"screenshot\": \"screenshots/games.png\", \"drive0\": \"disks/games.dsk\"}]}";
static const char* const PARTIAL_BACKPORT       = "{\"name\": \"TeX\", \"topics\": [\"office\"], \"backport\": \"partial\", \"drive0\": \"disks/games.dsk\"}";
static const char* const TOLD                   = "{\"name\": \"Told\", \"topics\": [\"office\"], \"entry\": \"pygmalion\", \"drive0\": \"disks/games.dsk\"}";
static const char* const FEATURED_ROOM          = "{\"name\": \"Trek\", \"featured\": true, \"topics\": [\"games\"], \"machines\": [{\"label\": \"101\", \"drive0\": null}]}";
static const char* const WITH_PINBALL           = "{\"name\": \"Disk\", \"topics\": [\"games\"], \"commands\": [{\"label\": \"Pinball\", \"text\": \"pinball\"}], \"drive0\": null}";
static const NSInteger   ROOMS                  = 1;
static const NSInteger   RUNS                   = 2;
static const int         MANY                   = 40;
static const NSRange     COUNT_AND_TOPIC        = {0, 2};
static const double      SCROLL_STEP            = 0.02;
static const CGSize      IPAD                   = {834, 1210};
static const CGSize      IPAD_LANDSCAPE         = {1210, 834};
static const CGSize      IPHONE                 = {402, 874};
static const CGFloat     SCREENSHOT_WHITE       = 1;
static const CGFloat     ROOM_SCREENSHOT_WHITE  = 0;

@interface RunListDelegateSpy : NSObject <RunListDelegate>

@property(nonatomic, readonly) NSMutableArray<NSNumber*>* chosen;
@property(nonatomic, readonly) NSMutableArray<NSNumber*>* chosenRooms;
@property(nonatomic, readonly) NSMutableArray<NSString*>* entries;
@property(nonatomic, readonly) int                        helpRequests;
@property(nonatomic, readonly) int                        aboutInterimRequests;
@property(nonatomic, readonly) int                        aboutRequests;
@property(nonatomic, readonly) int                        openRequests;
@property(nonatomic, readonly) int                        appearances;

@end

@implementation RunListDelegateSpy

- (instancetype)init {
  self = [super init];
  if (self) {
    _chosen      = [NSMutableArray array];
    _chosenRooms = [NSMutableArray array];
    _entries     = [NSMutableArray array];
  }
  return self;
}

- (void)runList:(RunListViewController*)runList didChooseRunAt:(int)index {
  [_chosen addObject:@(index)];
}

- (void)runList:(RunListViewController*)runList didChooseRoomAt:(int)index {
  [_chosenRooms addObject:@(index)];
}

- (void)runList:(RunListViewController*)runList didAskToRead:(NSString*)entry {
  [_entries addObject:entry];
}

- (void)runListDidAskForHelp:(RunListViewController*)runList {
  _helpRequests++;
}

- (void)runListDidAskForAboutInterim:(RunListViewController*)runList {
  _aboutInterimRequests++;
}

- (void)runListDidAskForAbout:(RunListViewController*)runList {
  _aboutRequests++;
}

- (void)runListDidAskToOpenASnapshot:(RunListViewController*)runList {
  _openRequests++;
}

- (void)runListDidAppear:(RunListViewController*)runList {
  _appearances++;
}

@end

@interface RunListViewControllerTests : XCTestCase
@end

@implementation RunListViewControllerTests {
  RunFolderFake                  _folder;
  RunFolderFake                  _roomFolder;
  ResourceFilesFake              _files;
  std::string                    _root;
  std::string                    _restricted;
  std::unique_ptr<RunCatalogue>  _catalogue;
  std::unique_ptr<RoomCatalogue> _rooms;
  RunListDelegateSpy*            _delegate;
  RunListViewController*         _controller;
  UIWindow*                      _window;
}

- (void)setUp {
  _root       = std::string(NSTemporaryDirectory().fileSystemRepresentation) + "InterimTests-RunList";
  _restricted = _root + "/restricted";
  _folder.add("games.json", GAMES);
  _folder.add("st80-maststlk.json", SMALLTALK_80);
  _folder.add("broken.json", BROKEN);
  _files.add(_restricted + "/disks/games.dsk");
  _files.add(_restricted + "/disks/xmsmall.dsk");
  _delegate = [[RunListDelegateSpy alloc] init];
  [self listTheFolder];
}

- (void)tearDown {
  _window.hidden = YES;
}

- (void)listTheFolder {
  _catalogue  = std::make_unique<RunCatalogue>(&_folder);
  _rooms      = std::make_unique<RoomCatalogue>(&_roomFolder);
  _controller = [[RunListViewController alloc] initWithCatalogue:_catalogue.get() rooms:_rooms.get() folder:_root restricted:_restricted files:&_files delegate:_delegate];
  _window.hidden             = YES;
  _window                    = [[UIWindow alloc] initWithWindowScene:(UIWindowScene*) UIApplication.sharedApplication.connectedScenes.anyObject];
  _window.rootViewController = [[UINavigationController alloc] initWithRootViewController:_controller];
  _window.hidden             = NO;
  [self showAPageOf:IPAD];
}

- (void)showAPageOf:(CGSize)size {
  _window.frame = CGRectMake(0, 0, size.width, size.height);
  [_window layoutIfNeeded];
}

- (void)listTheFolderWithRooms {
  _roomFolder.add("music-games.json", MUSIC_AND_GAMES);
  _roomFolder.add("games-twice.json", GAMES_TWICE);
  _roomFolder.add("nowhere.json", NOWHERE);
  [self listTheFolder];
}

- (void)listTheFolderWithAFeaturedRun {
  _folder.add("xmsmall.json", SMALLTALK_76);
  [self listTheFolder];
}

- (NSInteger)cardsInSection:(NSInteger)section {
  return [_controller.collectionView numberOfItemsInSection:section];
}

- (NSIndexPath*)card:(NSInteger)card inSection:(NSInteger)section {
  return [NSIndexPath indexPathForItem:card inSection:section];
}

- (LobbyCardCell*)cardAt:(NSInteger)card inSection:(NSInteger)section {
  NSIndexPath* place = [self card:card inSection:section];
  [_controller.collectionView layoutIfNeeded];
  [_controller.collectionView scrollToItemAtIndexPath:place atScrollPosition:UICollectionViewScrollPositionCenteredVertically animated:NO];
  [_controller.collectionView layoutIfNeeded];
  return (LobbyCardCell*) [_controller.collectionView cellForItemAtIndexPath:place];
}

- (LobbyCardCell*)cardAt:(NSInteger)card {
  return [self cardAt:card inSection:RUNS];
}

- (LobbyCardCell*)roomAt:(NSInteger)room {
  return [self cardAt:room inSection:ROOMS];
}

- (CGRect)frameOfCard:(NSInteger)card {
  return [_controller.collectionView layoutAttributesForItemAtIndexPath:[self card:card inSection:RUNS]].frame;
}

- (void)chooseCard:(NSInteger)card inSection:(NSInteger)section {
  [_controller collectionView:_controller.collectionView didSelectItemAtIndexPath:[self card:card inSection:section]];
}

- (LobbyBandView*)bandOfKind:(NSString*)kind inSection:(NSInteger)section {
  NSIndexPath* place = [self card:0 inSection:section];
  [_controller.collectionView layoutIfNeeded];
  [_controller.collectionView scrollRectToVisible:[_controller.collectionView layoutAttributesForSupplementaryElementOfKind:kind atIndexPath:place].frame animated:NO];
  [_controller.collectionView layoutIfNeeded];
  return (LobbyBandView*) [_controller.collectionView supplementaryViewForElementKind:kind atIndexPath:place];
}

- (NSArray<UIView*>*)partsOverSection:(NSInteger)section {
  return [self bandOfKind:UICollectionElementKindSectionHeader inSection:section].parts;
}

- (NSArray<UIView*>*)partsUnderSection:(NSInteger)section {
  return [self bandOfKind:UICollectionElementKindSectionFooter inSection:section].parts;
}

- (NSString*)captionIn:(UIView*)part {
  return ((LobbyCaptionView*) part).label.text;
}

- (LobbyToolsView*)tools {
  for (UIView* view in _controller.collectionView.subviews) {
    if ([view isKindOfClass:LobbyToolsView.class]) {
      return (LobbyToolsView*) view;
    }
  }
  return nil;
}

- (NSArray<NSString*>*)filters {
  return [[self tools].filtersView.buttons valueForKeyPath:@"configuration.title"];
}

- (NSArray<NSString*>*)chosenFilters {
  return [[[self tools].filtersView.buttons filteredArrayUsingPredicate:[NSPredicate predicateWithFormat:@"selected == YES"]] valueForKeyPath:@"configuration.title"];
}

- (void)chooseFilter:(NSString*)title {
  [[self tools].filtersView.buttons[[[self filters] indexOfObject:title]] sendActionsForControlEvents:UIControlEventTouchUpInside];
}

- (void)search:(NSString*)text {
  UISearchTextField* field = [self tools].searchField;
  field.text = text;
  [field sendActionsForControlEvents:UIControlEventEditingChanged];
}

- (void)testListsTheRunsOnTheBeigeOfThePlasticOfTheAlto {
  XCTAssertEqualObjects(_controller.collectionView.backgroundColor, LobbyPalette.beige);
}

- (void)testPutsTheCardsSideBySideOnAnIPadAllTheOnesOfARowAsTall {
  const CGRect games     = [self frameOfCard:0];
  const CGRect smalltalk = [self frameOfCard:1];
  XCTAssertEqual(games.origin.x, 24);
  XCTAssertEqual(games.size.width, 248);
  XCTAssertEqual(smalltalk.origin.x, 24 + 248 + 21);
  XCTAssertEqual(smalltalk.origin.y, games.origin.y);
  XCTAssertEqual(smalltalk.size.height, games.size.height);
}

- (void)testPutsTheCardsOfAnIPhoneTwoARow {
  [self showAPageOf:IPHONE];
  const CGRect games     = [self frameOfCard:0];
  const CGRect smalltalk = [self frameOfCard:1];
  XCTAssertEqual(games.origin.x, 12);
  XCTAssertEqual(games.size.width, 184);
  XCTAssertEqual(smalltalk.origin.x, CGRectGetMaxX(games) + 10);
  XCTAssertEqual(smalltalk.origin.y, games.origin.y);
}

- (void)testPutsTheScreenshotOnTheWholeCardUnderAPanelWithTheTextsOnAnIPadAndOnAnIPhone {
  [self checkThatTheScreenshotFillsACardOf:CGSizeMake(248, 331) withItsNameUnderTheTopOfThePanelBy:14];
  [self showAPageOf:IPHONE];
  [self checkThatTheScreenshotFillsACardOf:CGSizeMake(184, 245) withItsNameUnderTheTopOfThePanelBy:9];
}

- (void)checkThatTheScreenshotFillsACardOf:(CGSize)size withItsNameUnderTheTopOfThePanelBy:(CGFloat)padding {
  LobbyCardCell* card = [self cardAt:0];
  XCTAssertTrue(CGRectEqualToRect(card.thumbnailView.frame, CGRectMake(0, 0, size.width, size.height)));
  XCTAssertEqual(CGRectGetMaxY(card.panelView.frame), size.height);
  XCTAssertEqual(card.panelView.frame.size.width, size.width);
  XCTAssertEqual(card.panelView.frame.origin.y, card.nameLabel.frame.origin.y - padding);
  XCTAssertEqual(CGRectGetMaxY(card.noScreenshotLabel.frame), card.panelView.frame.origin.y);
}

- (void)testGivesTheCardsTheProportionOfTheAltoScreenOnAnIPadUprightAndLyingAndOnAnIPhone {
  XCTAssertEqual([self frameOfCard:0].size.height, 331);
  [self showAPageOf:IPAD_LANDSCAPE];
  XCTAssertEqual([self frameOfCard:0].size.width, 275);
  XCTAssertEqual([self frameOfCard:0].size.height, 367);
  [self showAPageOf:IPHONE];
  XCTAssertEqual([self frameOfCard:0].size.height, 245);
}

- (void)testPutsTheNamesOfTheCardsOfARowAtTheSameHeight {
  LobbyCardCell* games     = [self cardAt:0];
  LobbyCardCell* smalltalk = [self cardAt:1];
  XCTAssertGreaterThan(smalltalk.noteLabel.frame.size.height, games.noteLabel.frame.size.height);
  XCTAssertEqual(games.nameLabel.frame.origin.y, smalltalk.nameLabel.frame.origin.y);
}

- (void)testLetsTheScreenshotShowThroughThePanelOfACardOnAnIPad {
  const CGFloat alpha = CGColorGetAlpha([self cardAt:0].panelView.backgroundColor.CGColor);
  XCTAssertEqualWithAccuracy(alpha, 0.70, 0.01);
}

- (void)testKeepsEveryPartOfACardInsideIt {
  _folder.add("a-missing.json", MISSING_PACK);
  [self listTheFolder];
  for (const CGSize page : { IPAD, IPHONE }) {
    [self showAPageOf:page];
    LobbyCardCell* card = [self cardAt:0];
    XCTAssertGreaterThan(card.nameLabel.frame.size.height, 0);
    XCTAssertGreaterThan(card.traitsView.frame.size.height, 0);
    XCTAssertGreaterThan(card.traitsView.frame.origin.y, CGRectGetMaxY(card.noteLabel.frame));
    XCTAssertLessThanOrEqual(CGRectGetMaxY(card.traitsView.frame), card.bounds.size.height);
  }
}

- (void)testShowsTheCardOfARunOnItsBackgroundColorWithItsTextsLegibleOnIt {
  _folder.add("a-green.json", GREEN);
  _folder.add("b-paper.json", PAPER);
  [self listTheFolder];
  LobbyCardCell* green = [self cardAt:0];
  LobbyCardCell* paper = [self cardAt:1];
  XCTAssertEqualObjects(green.contentView.backgroundColor, ([UIColor colorWithRed:0x24 / 255.0 green:0x48 / 255.0 blue:0x3e / 255.0 alpha:1]));
  XCTAssertEqualObjects(green.nameLabel.textColor, LobbyPalette.text);
  XCTAssertEqualObjects(paper.nameLabel.textColor, LobbyPalette.text);
  [self showAPageOf:IPHONE];
  XCTAssertEqualObjects([self cardAt:1].nameLabel.textColor, LobbyPalette.text);
}

- (void)testShowsTheCardOfARunWithNoBackgroundColorOnTheSurfaceOfTheWeb {
  XCTAssertEqualObjects([self cardAt:0].contentView.backgroundColor, LobbyPalette.surface);
  XCTAssertEqualObjects([self cardAt:0].nameLabel.textColor, LobbyPalette.text);
}

- (void)testKeepsItsTitleOnAnOpaqueBarOverTheBeige {
  UINavigationBarAppearance* bar = _controller.navigationItem.scrollEdgeAppearance;
  XCTAssertNotNil(bar.backgroundColor);
  XCTAssertEqual(CGColorGetAlpha(bar.backgroundColor.CGColor), 1);
}

- (void)testIsTitledTheLobby {
  XCTAssertEqualObjects(_controller.title, @"Interim Alto Lobby");
}

- (void)testShowsItsWholeTitleInTheBarOfAnIPadAndOfAnIPhone {
  for (const CGSize page : { IPAD, IPHONE }) {
    [self showAPageOf:page];
    [_controller.navigationController.navigationBar layoutIfNeeded];
    UILabel* title = (UILabel*) _controller.navigationItem.titleView;
    XCTAssertEqualObjects(title.text, @"Interim Alto Lobby");
    XCTAssertNotNil(title.window);
    XCTAssertGreaterThanOrEqual(title.bounds.size.width, title.intrinsicContentSize.width - 0.5);
  }
}

- (NSArray<UIAction*>*)menuActions {
  return (NSArray<UIAction*>*) _controller.navigationItem.rightBarButtonItem.menu.children;
}

- (void)testPutsTheButtonsOfItsBarInAMenuOnAnIPhone {
  [self showAPageOf:IPHONE];
  XCTAssertEqual(_controller.navigationItem.rightBarButtonItems.count, 1u);
  XCTAssertEqualObjects(_controller.navigationItem.rightBarButtonItem.accessibilityLabel, @"More");
  XCTAssertEqualObjects([[self menuActions] valueForKey:@"title"], (@[ @"Open a snapshot", @"Encyclopedia", @"Using Interim", @"Credits" ]));
}

- (void)testDoesWhatItsMenuSays {
  UINavigationController* navigation = _controller.navigationController;
  [self showAPageOf:IPHONE];
  [[self menuActions][0] performWithSender:nil target:nil];
  XCTAssertEqual(_delegate.openRequests, 1);
  [[self menuActions][1] performWithSender:nil target:nil];
  XCTAssertEqualObjects(_delegate.entries, @[ @"" ]);
  [[self menuActions][2] performWithSender:nil target:nil];
  XCTAssertEqual(_delegate.helpRequests, 1);
  [[self menuActions][3] performWithSender:nil target:nil];
  XCTAssertTrue([navigation.viewControllers.lastObject isKindOfClass:CreditsViewController.class]);
}

- (void)testShowsTheButtonsOfItsBarAgainWhenThePageGetsWide {
  [self showAPageOf:IPHONE];
  [self showAPageOf:IPAD];
  XCTAssertEqual(_controller.navigationItem.rightBarButtonItems.count, 4u);
}

- (void)testShowsTheButtonsOfItsBarWithNoGlassUnderTheirLightText {
  for (const CGSize page : { IPAD, IPHONE }) {
    [self showAPageOf:page];
    for (UIBarButtonItem* button in _controller.navigationItem.rightBarButtonItems) {
      XCTAssertEqualObjects(button.tintColor, LobbyPalette.text);
      if (@available(iOS 26.0, *)) {
        XCTAssertTrue(button.hidesSharedBackground);
      }
    }
  }
}

- (void)testAsksForTheTextAboutInterimFromTheAppIconBeforeItsTitle {
  UIBarButtonItem* item = _controller.navigationItem.leftBarButtonItem;
  XCTAssertEqual(item.image.size.width, 36);
  XCTAssertEqual(item.image.size.height, 36);
  XCTAssertEqual(item.image.renderingMode, UIImageRenderingModeAlwaysOriginal);
  XCTAssertEqualObjects(item.accessibilityLabel, @"About Interim");
  [UIApplication.sharedApplication sendAction:item.action to:item.target from:nil forEvent:nil];
  XCTAssertEqual(_delegate.aboutInterimRequests, 1);
  if (@available(iOS 26.0, *)) {
    XCTAssertTrue(item.hidesSharedBackground);
  }
}

- (void)testAsksToOpenASnapshotFromItsBarBesideTheEncyclopedia {
  UIBarButtonItem* open = _controller.navigationItem.rightBarButtonItems.lastObject;
  XCTAssertEqualObjects(open.accessibilityLabel, @"Open a snapshot");
  XCTAssertNotNil(open.image);
  [UIApplication.sharedApplication sendAction:open.action to:open.target from:nil forEvent:nil];
  XCTAssertEqual(_delegate.openRequests, 1);
}

- (void)testAsksForUsingInterimFromItsBarBesideTheCredits {
  UIBarButtonItem* help = _controller.navigationItem.rightBarButtonItems[1];
  XCTAssertEqual(_controller.navigationItem.rightBarButtonItems.count, 4u);
  XCTAssertEqualObjects(help.title, @"Using Interim");
  [UIApplication.sharedApplication sendAction:help.action to:help.target from:nil forEvent:nil];
  XCTAssertEqual(_delegate.helpRequests, 1);
}

- (void)testAsksForTheListOfTheEncyclopediaFromItsBarBesideUsingInterim {
  UIBarButtonItem* encyclopedia = _controller.navigationItem.rightBarButtonItems[2];
  XCTAssertEqualObjects(encyclopedia.title, @"Encyclopedia");
  [UIApplication.sharedApplication sendAction:encyclopedia.action to:encyclopedia.target from:nil forEvent:nil];
  XCTAssertEqualObjects(_delegate.entries, @[ @"" ]);
}

- (UIButton*)aboutButton {
  return [self tools].aboutButton;
}

- (void)testAsksForTheTextOnTheAltoFromTheTopOfTheList {
  XCTAssertEqualObjects([self aboutButton].configuration.title, @"A museum you can use");
  [[self aboutButton] sendActionsForControlEvents:UIControlEventTouchUpInside];
  XCTAssertEqual(_delegate.aboutRequests, 1);
}

- (void)testGivesTheTopOfTheListTheHeightOfItsTextsAtTheWidthOfThePage {
  for (const CGSize page : { IPAD, IPHONE }) {
    [self showAPageOf:page];
    UIButton* about = [self aboutButton];
    XCTAssertGreaterThan(about.frame.size.height, 44);
    XCTAssertLessThanOrEqual(about.frame.size.width, page.width - 24);
    XCTAssertLessThan(CGRectGetMaxY([about convertRect:about.bounds toView:_controller.collectionView]), CGRectGetMinY([self frameOfCard:0]));
  }
}

- (void)testPutsTheTextOnTheAltoAtTheLeftOfItsCardAndTheArrowAtTheRight {
  for (const CGSize page : { IPAD, IPHONE }) {
    [self showAPageOf:page];
    UIButton* about = [self aboutButton];
    [about layoutIfNeeded];
    XCTAssertLessThan(CGRectGetMinX([about.titleLabel convertRect:about.titleLabel.bounds toView:about]), 24);
    XCTAssertGreaterThan(CGRectGetMaxX([about.imageView convertRect:about.imageView.bounds toView:about]), about.bounds.size.width - 24);
  }
}

- (void)testShowsTheHintOfTheSearchFieldInAColorThatReadsOnIt {
  UISearchTextField* field = [self tools].searchField;
  XCTAssertEqualObjects(field.attributedPlaceholder.string, @"Search demos and their programs");
  XCTAssertEqualObjects([field.attributedPlaceholder attribute:NSForegroundColorAttributeName atIndex:0 effectiveRange:nil], LobbyPalette.muted);
}

- (void)testShowsTheCreditsFromItsBar {
  UINavigationController* navigation = _controller.navigationController;
  UIBarButtonItem*        credits    = _controller.navigationItem.rightBarButtonItem;
  XCTAssertEqualObjects(credits.title, @"Credits");
  [UIApplication.sharedApplication sendAction:credits.action to:credits.target from:nil forEvent:nil];
  XCTAssertTrue([navigation.viewControllers.lastObject isKindOfClass:CreditsViewController.class]);
}

- (void)testListsTheRunsOfTheCatalogueInItsOrder {
  XCTAssertEqual([self cardsInSection:RUNS], 2);
  XCTAssertEqualObjects([self cardAt:0].nameLabel.text, @"Games");
  XCTAssertEqualObjects([self cardAt:1].nameLabel.text, @"Smalltalk-80");
}

- (void)testShowsNoTechnicalDetailOnTheCardsToLeaveTheScreenshotInSight {
  _folder.add("a-games.json", GAMES_WITH_SOUND);
  [self listTheFolderWithRooms];
  XCTAssertEqualObjects([self cardAt:0].traitsView.texts, (@[ @"Games", @"Sound" ]));
  XCTAssertEqualObjects([self roomAt:1].traitsView.texts, @[ @"2 Altos" ]);
  XCTAssertEqualObjects([self cardAt:1].accessibilityLabel, @"Games, Alto games");
}

- (void)testShowsTheNumberOfAltosOfARoomInACircleAsItsIconsOnAnIPadAndOnAnIPhone {
  [self listTheFolderWithRooms];
  for (const CGSize page : { IPAD, IPHONE }) {
    [self showAPageOf:page];
    LobbyTraitsView* traits = [self roomAt:1].traitsView;
    [traits layoutIfNeeded];
    UILabel* count = (UILabel*) traits.subviews.firstObject;
    XCTAssertTrue([count isKindOfClass:UILabel.class]);
    XCTAssertEqualObjects(count.text, @"2");
    XCTAssertEqualObjects(count.accessibilityLabel, @"2 Altos");
    XCTAssertTrue(CGSizeEqualToSize(count.bounds.size, CGSizeMake(24, 24)));
    XCTAssertEqual(count.layer.cornerRadius, 12);
  }
}

- (void)listManyRoomsWithTopics {
  for (int room = 0; room < MANY; room++) {
    _roomFolder.add("room-" + std::to_string(room) + ".json", FEATURED_ROOM);
  }
  [self listTheFolder];
}

- (void)checkTheTraitsOfTheCardsInSight {
  XCTAssertGreaterThan(_controller.collectionView.visibleCells.count, 0u);
  for (LobbyCardCell* card in _controller.collectionView.visibleCells) {
    XCTAssertTrue([card.traitsView.texts containsObject:@"Games"]);
    for (UIView* trait in [card.traitsView.subviews subarrayWithRange:COUNT_AND_TOPIC]) {
      XCTAssertTrue(CGSizeEqualToSize(trait.bounds.size, CGSizeMake(24, 24)));
      XCTAssertTrue(CGRectContainsRect(card.bounds, [trait convertRect:trait.bounds toView:card]));
    }
  }
}

- (void)testDrawsTheTraitsOfEveryCardThatComesIntoSightWhileItScrolls {
  [self listManyRoomsWithTopics];
  UICollectionView* cards = _controller.collectionView;
  for (const CGSize page : { IPAD, IPHONE }) {
    [self showAPageOf:page];
    for (CGFloat top = 0; top < cards.contentSize.height - page.height; top += page.height / 8) {
      cards.contentOffset = CGPointMake(0, top);
      [self waitForTheNextLayout];
      [self checkTheTraitsOfTheCardsInSight];
    }
  }
}

- (void)waitForTheNextLayout {
  [NSRunLoop.currentRunLoop runUntilDate:[NSDate dateWithTimeIntervalSinceNow:SCROLL_STEP]];
  [_window layoutIfNeeded];
}

- (void)testDrawsTheTraitsOfTheCardsInSightWhenThePageTurnsAndTurnsBack {
  [self listManyRoomsWithTopics];
  for (const CGSize page : { IPAD, IPAD_LANDSCAPE, IPAD, IPHONE, IPAD }) {
    [self showAPageOf:page];
    [self roomAt:MANY / 2];
    [self checkTheTraitsOfTheCardsInSight];
  }
}

- (void)testKeepsTheTraitsOfTheCardsInSightAfterAnotherPageCoveredThem {
  [self listManyRoomsWithTopics];
  [self roomAt:MANY / 2];
  [_controller.navigationController pushViewController:[[UIViewController alloc] init] animated:NO];
  [self waitForTheNextLayout];
  [self showAPageOf:IPAD_LANDSCAPE];
  [_controller.navigationController popViewControllerAnimated:NO];
  [self waitForTheNextLayout];
  [self checkTheTraitsOfTheCardsInSight];
}

- (void)testLeavesTheDescriptionOutOfTheSmallCardsOfAnIPhone {
  XCTAssertFalse([self cardAt:0].descriptionLabel.hidden);
  [self showAPageOf:IPHONE];
  XCTAssertTrue([self cardAt:0].descriptionLabel.hidden);
  XCTAssertLessThan([self cardAt:0].nameLabel.font.pointSize, [UIFont preferredFontForTextStyle:UIFontTextStyleHeadline].pointSize);
}

- (void)testSpeaksACardAsOneButtonWithAllItsTextsAndTheDescriptionThatAnIPhoneDoesNotShow {
  for (const CGSize page : { IPAD, IPHONE }) {
    [self showAPageOf:page];
    XCTAssertTrue([self cardAt:0].isAccessibilityElement);
    XCTAssertEqualObjects([self cardAt:0].accessibilityLabel, @"Games, Alto games");
  }
}

- (NSArray<NSString*>*)iconsOf:(LobbyCardCell*)card {
  NSMutableArray<NSString*>* icons = [NSMutableArray array];
  for (UIView* trait in card.traitsView.subviews) {
    if ([trait isKindOfClass:UIImageView.class]) {
      XCTAssertNotNil(((UIImageView*) trait).image);
      [icons addObject:trait.accessibilityLabel];
    }
  }
  return icons;
}

- (void)testLabelsABackportFirstAndInTheAccentColor {
  _folder.add("a-tex.json", PARTIAL_BACKPORT);
  [self listTheFolder];
  LobbyTraitsView* traits = [self cardAt:0].traitsView;
  XCTAssertEqualObjects(traits.texts, (@[ @"Partial backport", @"Office" ]));
  XCTAssertEqualObjects(traits.subviews.firstObject.backgroundColor, LobbyPalette.accent);
}

- (void)testLeadsFromTheCardOfADemoToItsEntryOfTheEncyclopedia {
  _folder.add("a-told.json", TOLD);
  [self listTheFolder];
  LobbyCardCell* card = [self cardAt:0];
  XCTAssertEqualObjects(card.traitsView.texts, (@[ @"Its story", @"Office" ]));
  [card.traitsView.storyButton sendActionsForControlEvents:UIControlEventTouchUpInside];
  XCTAssertEqualObjects(_delegate.entries, @[ @"pygmalion" ]);
  XCTAssertEqual(_delegate.chosen.count, 0u);
}

- (void)testOffersTheStoryOfADemoToVoiceOverWhichHearsTheCardAsOneButton {
  _folder.add("a-told.json", TOLD);
  [self listTheFolder];
  UIAccessibilityCustomAction* story = [self cardAt:0].accessibilityCustomActions.firstObject;
  XCTAssertEqualObjects(story.name, @"Its story");
  XCTAssertTrue(story.actionHandler(story));
  XCTAssertEqualObjects(_delegate.entries, @[ @"pygmalion" ]);
  XCTAssertEqual([self cardAt:1].accessibilityCustomActions.count, 0u);
}

- (void)testDrawsWhatARunHasOnAnIPhone {
  _folder.add("a-games.json", GAMES_WITH_SOUND);
  [self listTheFolder];
  [self showAPageOf:IPHONE];
  XCTAssertEqualObjects([self iconsOf:[self cardAt:0]], (@[ @"Games", @"Sound" ]));
}

- (void)testDrawsThatARunIsADemo {
  _folder.add("a-clock.json", CLOCK);
  [self listTheFolder];
  XCTAssertEqualObjects([self iconsOf:[self cardAt:0]], @[ @"Demos" ]);
}

- (void)testDrawsThatARoomIsReadyToUseOnlyWhenTheAppHasItsSnapshot {
  _roomFolder.add("ready.json", READY);
  [self listTheFolder];
  XCTAssertEqualObjects([self iconsOf:[self roomAt:0]], (@[ @"Smalltalk", @"Printer" ]));
  _files.add(_restricted + "/snapshots/ready.snapshot");
  [self listTheFolder];
  XCTAssertEqualObjects([self iconsOf:[self roomAt:0]], (@[ @"Ready to use", @"Smalltalk", @"Printer" ]));
}

- (void)testDrawsThatARunIsReadyToUseOnlyWhenTheAppHasItsSnapshot {
  _folder.add("a-drawn.json", DRAWN);
  [self listTheFolder];
  XCTAssertEqualObjects([self iconsOf:[self cardAt:0]], @[]);
  _files.add(_restricted + "/snapshots/drawn.snapshot");
  [self listTheFolder];
  XCTAssertEqualObjects([self iconsOf:[self cardAt:0]], @[ @"Ready to use" ]);
}

- (void)testMarksARunWhosePacksTheAppLacksAsUnavailable {
  XCTAssertEqualObjects([self cardAt:0].noteLabel.text, @"");
  XCTAssertEqualObjects([self cardAt:1].noteLabel.text, @"Not in the app: ./fetch-resources.sh, then build again");
}

- (void)testExplainsWhichPackTheAppLacksWhenTheUserTapsAnUnavailableRun {
  [self chooseCard:1 inSection:RUNS];
  QuestionViewController* question = (QuestionViewController*) _controller.presentedViewController;
  XCTAssertTrue([question isKindOfClass:QuestionViewController.class]);
  XCTAssertEqualObjects(question.title, @"Smalltalk-80");
  XCTAssertEqualObjects(question.message, @"The app was built without maststlk.dsk.\n\nRun ./fetch-resources.sh and, when it ends, build the app again.");
  XCTAssertEqualObjects(_delegate.chosen, @[]);
}

- (void)saveScreenshot:(NSString*)name white:(CGFloat)white {
  [self saveScreenshot:name white:white size:CGSizeMake(60, 80)];
}

- (void)saveScreenshot:(NSString*)name white:(CGFloat)white size:(CGSize)size {
  [self saveScreenshot:name size:size drawnBy:^(UIGraphicsImageRendererContext* context) {
    [[UIColor colorWithWhite:white alpha:1] setFill];
    [context fillRect:CGRectMake(0, 0, size.width, size.height)];
  }];
}

- (void)saveScreenshot:(NSString*)name size:(CGSize)size drawnBy:(UIGraphicsImageDrawingActions)actions {
  NSString* folder = [NSString stringWithUTF8String:(_root + "/screenshots").c_str()];
  [NSFileManager.defaultManager createDirectoryAtPath:folder withIntermediateDirectories:YES attributes:nil error:nil];
  UIImage* screenshot = [[[UIGraphicsImageRenderer alloc] initWithSize:size] imageWithActions:actions];
  [UIImagePNGRepresentation(screenshot) writeToFile:[folder stringByAppendingPathComponent:name] atomically:YES];
  _files.add(_root + "/screenshots/" + name.UTF8String);
}

- (CGFloat)whiteOf:(UIImage*)image {
  uint8_t         level = 0;
  CGColorSpaceRef gray  = CGColorSpaceCreateDeviceGray();
  CGContextRef    point = CGBitmapContextCreate(&level, 1, 1, 8, 1, gray, (CGBitmapInfo) kCGImageAlphaNone);
  CGContextDrawImage(point, CGRectMake(0, 0, 1, 1), image.CGImage);
  CGContextRelease(point);
  CGColorSpaceRelease(gray);
  return level / 255.0;
}

- (void)testShowsNoScreenshotWhenTheAppLacksIt {
  XCTAssertNil([self cardAt:0].thumbnailView.image);
  XCTAssertFalse([self cardAt:0].noScreenshotLabel.hidden);
  XCTAssertEqualObjects([self cardAt:0].noScreenshotLabel.text, @"No screenshot");
}

- (void)testCoversThePlaceOfTheScreenshotOfARunWithItWhenTheAppHasIt {
  [self saveScreenshot:@"games.png" white:SCREENSHOT_WHITE];
  [self listTheFolder];
  LobbyCardCell* games = [self cardAt:0];
  XCTAssertEqualWithAccuracy(games.thumbnailView.image.size.width, games.thumbnailView.frame.size.width, 1);
  XCTAssertEqualWithAccuracy(games.thumbnailView.image.size.height, games.thumbnailView.frame.size.height, 1);
  XCTAssertEqualWithAccuracy([self whiteOf:games.thumbnailView.image], SCREENSHOT_WHITE, 0.05);
  XCTAssertTrue(games.noScreenshotLabel.hidden);
}

- (void)saveScreenshotHalfBlackHalfWhite:(NSString*)name {
  [self saveScreenshot:name size:CGSizeMake(606, 808) drawnBy:^(UIGraphicsImageRendererContext* context) {
    [UIColor.whiteColor setFill];
    [context fillRect:CGRectMake(0, 0, 606, 808)];
    [UIColor.blackColor setFill];
    [context fillRect:CGRectMake(0, 0, 303, 808)];
  }];
}

- (CGFloat)whiteOf:(UIImage*)image at:(CGPoint)point {
  const CGRect  pixel = CGRectMake(floor(point.x * image.scale), floor(point.y * image.scale), 1, 1);
  CGImageRef    piece = CGImageCreateWithImageInRect(image.CGImage, pixel);
  const CGFloat white = [self whiteOf:[UIImage imageWithCGImage:piece]];
  CGImageRelease(piece);
  return white;
}

- (void)testBlursTheScreenshotSoftlyUnderThePanelOnlyOnAnIPad {
  [self saveScreenshotHalfBlackHalfWhite:@"games.png"];
  [self listTheFolder];
  UIImage* upright = [self cardAt:0].thumbnailView.image;
  XCTAssertGreaterThan([self whiteOf:upright at:CGPointMake(125, 60)], 0.95);
  XCTAssertLessThan([self whiteOf:upright at:CGPointMake(125, 325)], 0.9);
  XCTAssertGreaterThan([self whiteOf:upright at:CGPointMake(133, 325)], 0.95);
  XCTAssertLessThan([self whiteOf:upright at:CGPointMake(115, 325)], 0.05);
  [self showAPageOf:IPHONE];
  XCTAssertLessThan([self whiteOf:[self cardAt:0].thumbnailView.image at:CGPointMake(80, 30)], 0.05);
  XCTAssertGreaterThan([self whiteOf:[self cardAt:0].thumbnailView.image at:CGPointMake(104, 30)], 0.95);
}

- (void)testShowsTheWholeWidthOfAWideScreenshotOnTheCardOfAnIPad {
  [self saveScreenshot:@"games.png" white:SCREENSHOT_WHITE size:CGSizeMake(120, 80)];
  [self listTheFolder];
  LobbyCardCell* games = [self cardAt:0];
  XCTAssertEqual(games.thumbnailView.image.size.width, 248);
  XCTAssertEqual(games.thumbnailView.image.size.height, 165);
  XCTAssertEqual(games.thumbnailView.contentMode, UIViewContentModeTop);
  XCTAssertEqualObjects(games.thumbnailView.backgroundColor, UIColor.clearColor);
}

- (void)testShowsOnARoomThatSaysNoScreenshotTheScreenshotOfItsFirstAlto {
  [self saveScreenshot:@"games.png" white:SCREENSHOT_WHITE];
  [self listTheFolderWithRooms];
  XCTAssertEqualWithAccuracy([self whiteOf:[self roomAt:0].thumbnailView.image], SCREENSHOT_WHITE, 0.05);
}

- (void)testShowsOnARoomThatSaysAScreenshotThatScreenshotInsteadOfItsFirstAlto {
  [self saveScreenshot:@"games.png" white:SCREENSHOT_WHITE];
  [self saveScreenshot:@"maze.png" white:ROOM_SCREENSHOT_WHITE];
  _roomFolder.add("maze.json", MAZE);
  [self listTheFolder];
  XCTAssertEqualWithAccuracy([self whiteOf:[self roomAt:0].thumbnailView.image], ROOM_SCREENSHOT_WHITE, 0.05);
}

- (void)testShowsNoScreenshotOnARoomWhoseScreenshotTheAppLacks {
  [self saveScreenshot:@"games.png" white:SCREENSHOT_WHITE];
  _roomFolder.add("maze.json", MAZE);
  [self listTheFolder];
  XCTAssertNil([self roomAt:0].thumbnailView.image);
}

- (void)testTheFilterEncyclopediaShowsOnlyTheDemosWithAnEntry {
  _folder.add("a-told.json", TOLD);
  [self listTheFolder];
  XCTAssertTrue([[self filters] containsObject:@"Encyclopedia"]);
  XCTAssertNotNil([LobbyIconImages imageOf:LobbyIcon::encyclopedia()]);
  [self chooseFilter:@"Encyclopedia"];
  XCTAssertEqual([self cardsInSection:RUNS], 1);
  XCTAssertEqualObjects([self cardAt:0].nameLabel.text, @"Told");
}

- (void)testStartsOnTheHighlightsTheRoomsAndRunsFeatured {
  _roomFolder.add("trek.json", FEATURED_ROOM);
  [self listTheFolderWithRooms];
  [self listTheFolderWithAFeaturedRun];
  XCTAssertEqualObjects([self filters], (@[ @"Highlights", @"All", @"Games" ]));
  XCTAssertEqualObjects([self chosenFilters], (@[ @"Highlights" ]));
  XCTAssertEqual([self cardsInSection:ROOMS], 1);
  XCTAssertEqual([self cardsInSection:RUNS], 1);
  XCTAssertEqualObjects([self roomAt:0].nameLabel.text, @"Trek");
  XCTAssertEqualObjects([self cardAt:0].nameLabel.text, @"Smalltalk-76");
}

- (void)testPassesTheCatalogueIndexOfAFeaturedRunChosen {
  [self listTheFolderWithAFeaturedRun];
  [self chooseCard:0 inSection:RUNS];
  XCTAssertEqualObjects(_delegate.chosen, @[ @2 ]);
}

- (void)testPassesTheCatalogueIndexOfAFeaturedRoomChosen {
  _roomFolder.add("trek.json", FEATURED_ROOM);
  _files.add(_restricted + "/disks/music.dsk");
  [self listTheFolderWithRooms];
  [self chooseCard:0 inSection:ROOMS];
  XCTAssertEqualObjects(_delegate.chosenRooms, @[ @2 ]);
}

- (void)testShowsTheCardsOfTheFilterTheUserChooses {
  [self listTheFolderWithAFeaturedRun];
  [self chooseFilter:@"All"];
  XCTAssertEqualObjects([self chosenFilters], (@[ @"All" ]));
  XCTAssertEqual([self cardsInSection:RUNS], 3);
  XCTAssertEqualObjects([self cardAt:0].nameLabel.text, @"Games");
  XCTAssertEqualObjects([self cardAt:2].nameLabel.text, @"Smalltalk-76");
  [self chooseFilter:@"Highlights"];
  XCTAssertEqual([self cardsInSection:RUNS], 1);
}

- (void)testFindsADemoByOneOfItsCommandsAndSaysWhich {
  _folder.add("disk.json", WITH_PINBALL);
  [self listTheFolderWithAFeaturedRun];
  [self search:@"pinball"];
  XCTAssertEqualObjects([self chosenFilters], (@[ @"All" ]));
  XCTAssertEqual([self cardsInSection:RUNS], 1);
  XCTAssertEqualObjects([self cardAt:0].nameLabel.text, @"Disk");
  XCTAssertEqualObjects([self cardAt:0].commandLabel.text, @"Command: Pinball");
}

- (void)listManyRuns {
  for (int index = 0; index < MANY; index++) {
    _folder.add("clock-" + std::to_string(index) + ".json", CLOCK);
  }
  [self listTheFolder];
}

- (void)scrollTo:(CGFloat)top {
  _controller.collectionView.contentOffset = CGPointMake(0, top);
  [_window layoutIfNeeded];
}

- (void)testKeepsTheKeyboardWhenTheSearchFieldScrollsOutAndTheCardsChange {
  [self listManyRuns];
  [_window makeKeyAndVisible];
  UISearchTextField* field = [self tools].searchField;
  XCTAssertTrue([field becomeFirstResponder]);
  for (NSString* text in @[ @"c", @"cl", @"zzz", @"", @"clock" ]) {
    [self scrollTo:MAX(0, _controller.collectionView.contentSize.height - IPAD.height)];
    [self search:text];
    [_window layoutIfNeeded];
    [self scrollTo:0];
    XCTAssertTrue(field.isFirstResponder);
    XCTAssertEqual([self tools].searchField, field);
  }
  [field resignFirstResponder];
}

- (void)testPutsTheRoomsUnderTheToolsWithNoneOfTheirSpaceTaken {
  [self listTheFolderWithRooms];
  for (const CGSize page : { IPAD, IPHONE }) {
    [self showAPageOf:page];
    LobbyBandView* title = [self bandOfKind:UICollectionElementKindSectionHeader inSection:ROOMS];
    XCTAssertGreaterThan([self tools].frame.size.height, 100);
    XCTAssertGreaterThanOrEqual(CGRectGetMinY(title.frame), CGRectGetMaxY([self tools].frame));
  }
}

- (void)testKeepsTheSearchFieldInItsPlaceWhileTheUserTypes {
  UISearchTextField* field = [self tools].searchField;
  UIView*            place = field.superview;
  [self search:@"g"];
  [self search:@"ga"];
  XCTAssertEqual([self tools].searchField, field);
  XCTAssertEqual(field.superview, place);
  XCTAssertNotNil(field.window);
}

- (void)testEmptiesTheSearchWhenTheUserGoesBackToTheHighlights {
  [self listTheFolderWithAFeaturedRun];
  [self search:@"games"];
  [self chooseFilter:@"Highlights"];
  XCTAssertEqualObjects([self tools].searchField.text, @"");
  XCTAssertEqualObjects([self cardAt:0].nameLabel.text, @"Smalltalk-76");
}

- (void)testSaysThatNoDemoHasTheTextSearched {
  [self search:@"zzz"];
  XCTAssertEqual([self cardsInSection:RUNS], 0);
  XCTAssertEqualObjects([self captionIn:[self partsOverSection:ROOMS].firstObject], @"No demo has that text.");
}

- (void)testWrapsTheFiltersOnAnIPadAndScrollsThemInOneRowOnAnIPhone {
  [self chooseFilter:@"All"];
  XCTAssertLessThanOrEqual([self tools].filtersView.contentSize.width, IPAD.width - 48);
  [self showAPageOf:IPHONE];
  for (UIButton* button in [self tools].filtersView.buttons) {
    XCTAssertEqual(button.frame.origin.y, [self tools].filtersView.buttons.firstObject.frame.origin.y);
  }
}

- (void)testMakesTheFiltersTallEnoughForAFinger {
  XCTAssertGreaterThanOrEqual([self tools].filtersView.buttons.firstObject.frame.size.height, 44);
}

- (void)testTellsWhyItLeavesOutTheRunsItCannotRead {
  XCTAssertEqualObjects([self captionIn:[self partsUnderSection:RUNS].lastObject], @"the run broken.json is not JSON (expected a string, true, false, null or a list at character 10)");
}

- (void)testShowsNoTitleOverTheRunsWhenTheAppHasNoRoom {
  XCTAssertEqual([self cardsInSection:ROOMS], 0);
  XCTAssertEqual([self partsOverSection:RUNS].count, 0u);
}

- (void)testListsTheRoomsInASectionBeforeTheRuns {
  [self listTheFolderWithRooms];
  XCTAssertEqual([self cardsInSection:ROOMS], 2);
  XCTAssertEqualObjects([self roomAt:0].nameLabel.text, @"Games twice");
  XCTAssertEqualObjects([self roomAt:1].nameLabel.text, @"Music and games");
  XCTAssertEqualObjects([self cardAt:0].nameLabel.text, @"Games");
}

- (void)testShowsTheCardOfARoomOnItsBackgroundColorAndKeepsThePlainCardOfOneWithNone {
  _roomFolder.add("a-paper.json", PAPER_ROOM);
  [self listTheFolderWithRooms];
  XCTAssertEqualObjects([self roomAt:0].contentView.backgroundColor, ([UIColor colorWithRed:0xf3 / 255.0 green:0xea / 255.0 blue:0xd2 / 255.0 alpha:1]));
  XCTAssertEqualObjects([self roomAt:1].contentView.backgroundColor, LobbyPalette.surface);
}

- (void)testShowsBesideTheTitleOfEachSectionAShortHelp {
  [self listTheFolderWithRooms];
  XCTAssertEqualObjects([self captionIn:[self partsOverSection:ROOMS].lastObject], @"Rooms  Spaces with several Altos connected over Ethernet");
  XCTAssertEqualObjects([self captionIn:[self partsOverSection:RUNS].lastObject], @"Runs  One Alto");
}

- (CGRect)frameOfTitleOverSection:(NSInteger)section {
  LobbyBandView* band = [self bandOfKind:UICollectionElementKindSectionHeader inSection:section];
  [band layoutIfNeeded];
  UIView* title = band.parts.firstObject;
  return [title convertRect:title.bounds toView:_controller.collectionView];
}

- (void)testPutsTheTitleOfEachSectionOnAStripWithTheSideMarginsOfTheCardsOnAnIPadAndItsTextInLineWithTheirs {
  [self listTheFolderWithRooms];
  for (const CGSize page : { IPAD, IPAD_LANDSCAPE }) {
    [self showAPageOf:page];
    for (const NSInteger section : { ROOMS, RUNS }) {
      const CGRect      strip = [self frameOfTitleOverSection:section];
      LobbyCaptionView* title = (LobbyCaptionView*) [self partsOverSection:section].firstObject;
      XCTAssertEqual(strip.origin.x, 24);
      XCTAssertEqual(strip.size.width, page.width - 48);
      XCTAssertGreaterThanOrEqual(strip.size.height, 40);
      XCTAssertEqual(title.layer.cornerRadius, 0);
      XCTAssertEqual(title.label.frame.origin.x, 16);
    }
  }
}

- (void)testPutsTheTitleOfEachSectionOnAnIPhoneOnTheStripOfAnIPadAsWideAsItsCards {
  [self listTheFolderWithRooms];
  [self showAPageOf:IPHONE];
  for (const NSInteger section : { ROOMS, RUNS }) {
    const CGRect      strip = [self frameOfTitleOverSection:section];
    LobbyCaptionView* title = (LobbyCaptionView*) [self partsOverSection:section].firstObject;
    XCTAssertEqual(strip.origin.x, 12);
    XCTAssertEqual(strip.size.width, IPHONE.width - 24);
    XCTAssertEqual(title.layer.cornerRadius, 0);
    XCTAssertEqual(title.label.frame.origin.x, 11);
  }
}

- (void)testSaysOnTheCardOfARoomThatAPackIsNotInTheApp {
  [self listTheFolderWithRooms];
  for (const CGSize page : { IPAD, IPHONE }) {
    [self showAPageOf:page];
    XCTAssertEqualObjects([self roomAt:1].noteLabel.text, @"Not in the app: ./fetch-resources.sh, then build again");
  }
}

- (void)testExplainsWhichPackTheAppLacksWhenTheUserTapsAnUnavailableRoom {
  [self listTheFolderWithRooms];
  [self chooseCard:1 inSection:ROOMS];
  QuestionViewController* question = (QuestionViewController*) _controller.presentedViewController;
  XCTAssertTrue([question isKindOfClass:QuestionViewController.class]);
  XCTAssertEqualObjects(question.title, @"Music and games");
  XCTAssertEqualObjects(question.message, @"The app was built without music.dsk.\n\nRun ./fetch-resources.sh and, when it ends, build the app again.");
  XCTAssertEqualObjects(_delegate.chosenRooms, @[]);
}

- (void)testLetsTheUserChooseAnAvailableRoom {
  [self listTheFolderWithRooms];
  [self chooseCard:0 inSection:ROOMS];
  XCTAssertEqualObjects(_delegate.chosenRooms, @[ @0 ]);
  XCTAssertEqualObjects(_delegate.chosen, @[]);
}

- (void)testPassesTheCatalogueIndexOfARunChosenUnderTheRooms {
  [self listTheFolderWithRooms];
  [self chooseCard:0 inSection:RUNS];
  XCTAssertEqualObjects(_delegate.chosen, @[ @0 ]);
}

- (void)testTellsWhyItLeavesOutTheRoomsItCannotRead {
  [self listTheFolderWithRooms];
  XCTAssertEqualObjects([self captionIn:[self partsUnderSection:ROOMS].lastObject],
                        @"machine 1 of the room nowhere.json has no drive0: it names the pack of drive 0, or null");
}

- (void)testTellsItsDelegateEachTimeItAppears {
  const int before = _delegate.appearances;
  [_controller viewDidAppear:NO];
  XCTAssertEqual(_delegate.appearances, before + 1);
}

@end
