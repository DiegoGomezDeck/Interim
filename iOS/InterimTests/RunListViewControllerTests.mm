#import "ResourceFilesFake.hpp"
#import "RunFolderFake.hpp"
#import "RunListViewController.h"

#import <XCTest/XCTest.h>

#include "RunCatalogue.hpp"

#include <memory>
#include <string>

static const char* const GAMES                  = "{\"name\": \"Games\", \"description\": \"Alto games\", \"screenshot\": \"screenshots/games.png\", \"drive0\": \"disks/games.dsk\"}";
static const char* const SMALLTALK_80           = "{\"name\": \"Smalltalk-80\", \"controlRAM\": \"3K\", \"drive0\": \"disks/maststlk.dsk\"}";
static const char* const BROKEN                 = "{\"name\": ";
static const char* const SMALLTALK_76           = "{\"name\": \"Smalltalk-76\", \"featured\": true, \"drive0\": \"disks/xmsmall.dsk\"}";
static const CGSize      THUMBNAIL_SIZE         = {160, 120};
static const CGSize      COMPACT_THUMBNAIL_SIZE = {96, 72};
static const CGSize      SCREENSHOT             = {4, 3};

@interface RunListDelegateSpy : NSObject <RunListDelegate>

@property(nonatomic, readonly) NSMutableArray<NSNumber*>* chosen;

@end

@implementation RunListDelegateSpy

- (instancetype)init {
  self = [super init];
  if (self) {
    _chosen = [NSMutableArray array];
  }
  return self;
}

- (void)runList:(RunListViewController*)runList didChooseRunAt:(int)index {
  [_chosen addObject:@(index)];
}

@end

@interface RunListViewControllerTests : XCTestCase
@end

@implementation RunListViewControllerTests {
  RunFolderFake                 _folder;
  ResourceFilesFake             _files;
  std::string                   _restricted;
  std::unique_ptr<RunCatalogue> _catalogue;
  RunListDelegateSpy*           _delegate;
  RunListViewController*        _controller;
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
  _controller = [[RunListViewController alloc] initWithCatalogue:_catalogue.get() restricted:_restricted files:&_files delegate:_delegate];
  [_controller loadViewIfNeeded];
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

- (void)testKeepsItsTitleOnAnOpaqueBarOverTheDesktop {
  UINavigationBarAppearance* bar = _controller.navigationItem.scrollEdgeAppearance;
  XCTAssertNotNil(bar.backgroundColor);
  XCTAssertEqual(CGColorGetAlpha(bar.backgroundColor.CGColor), 1);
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

- (void)testListsTheRunsOfTheCatalogueInItsOrder {
  XCTAssertEqual([_controller tableView:_controller.tableView numberOfRowsInSection:0], 2);
  XCTAssertEqualObjects([self contentOfRow:0].text, @"Games");
  XCTAssertEqualObjects([self contentOfRow:1].text, @"Smalltalk-80");
}

- (void)testDescribesARunAndDetailsItsAltoControlRAMAndPacks {
  XCTAssertEqualObjects([self contentOfRow:0].secondaryText, @"Alto games\nAlto II XM · 1K control RAM · drive 0: games.dsk");
}

- (void)testMarksARunWhosePacksTheAppLacksAsUnavailable {
  XCTAssertTrue([[self contentOfRow:1].secondaryText hasSuffix:@"\nNot in the app: ./fetch-resources.sh, then build again"]);
  XCTAssertNil([_controller tableView:_controller.tableView willSelectRowAtIndexPath:[NSIndexPath indexPathForRow:1 inSection:0]]);
}

- (void)testLetsTheUserChooseAnAvailableRun {
  NSIndexPath* games = [NSIndexPath indexPathForRow:0 inSection:0];
  XCTAssertEqualObjects([_controller tableView:_controller.tableView willSelectRowAtIndexPath:games], games);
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

- (void)testShowsTheScreenshotOfARunWhenTheAppHasIt {
  NSString* folder = [NSString stringWithUTF8String:(_restricted + "/screenshots").c_str()];
  [NSFileManager.defaultManager createDirectoryAtPath:folder withIntermediateDirectories:YES attributes:nil error:nil];
  UIGraphicsImageRendererFormat* format = [UIGraphicsImageRendererFormat preferredFormat];
  format.scale                          = 1;
  UIImage* screenshot = [[[UIGraphicsImageRenderer alloc] initWithSize:SCREENSHOT format:format] imageWithActions:^(UIGraphicsImageRendererContext* context) {
    [UIColor.whiteColor setFill];
    [context fillRect:CGRectMake(0, 0, SCREENSHOT.width, SCREENSHOT.height)];
  }];
  [UIImagePNGRepresentation(screenshot) writeToFile:[folder stringByAppendingPathComponent:@"games.png"] atomically:YES];
  _files.add(_restricted + "/screenshots/games.png");
  XCTAssertTrue(CGSizeEqualToSize([self contentOfRow:0].image.size, SCREENSHOT));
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
  XCTAssertEqualObjects([_controller tableView:_controller.tableView willSelectRowAtIndexPath:[self row:1]], [self row:1]);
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

@end
