#import "ResourceFilesFake.hpp"
#import "RunFolderFake.hpp"
#import "RunListViewController.h"

#import <XCTest/XCTest.h>

#include "RunCatalogue.hpp"

#include <memory>
#include <string>

static const char* const GAMES          = "{\"name\": \"Games\", \"description\": \"Alto games\", \"screenshot\": \"screenshots/games.png\", \"drive0\": \"disks/games.dsk\"}";
static const char* const SMALLTALK_80   = "{\"name\": \"Smalltalk-80\", \"controlRAM\": \"3K\", \"drive0\": \"disks/maststlk.dsk\"}";
static const char* const BROKEN         = "{\"name\": ";
static const CGSize      THUMBNAIL_SIZE = {160, 120};
static const CGSize      SCREENSHOT     = {4, 3};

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
  _restricted = std::string(NSTemporaryDirectory().fileSystemRepresentation) + "AltoAlanTests-RunList";
  _folder.add("games.json", GAMES);
  _folder.add("st80-maststlk.json", SMALLTALK_80);
  _folder.add("broken.json", BROKEN);
  _files.add(_restricted + "/disks/games.dsk");
  _catalogue  = std::make_unique<RunCatalogue>(&_folder);
  _delegate   = [[RunListDelegateSpy alloc] init];
  _controller = [[RunListViewController alloc] initWithCatalogue:_catalogue.get() restricted:_restricted files:&_files delegate:_delegate];
  [_controller loadViewIfNeeded];
}

- (UIListContentConfiguration*)contentOfRow:(NSInteger)row {
  UITableViewCell* cell = [_controller tableView:_controller.tableView cellForRowAtIndexPath:[NSIndexPath indexPathForRow:row inSection:0]];
  return (UIListContentConfiguration*) cell.contentConfiguration;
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

- (void)testTellsWhyItLeavesOutTheRunsItCannotRead {
  XCTAssertEqualObjects([_controller tableView:_controller.tableView titleForFooterInSection:0],
                        @"the run broken.json is not JSON (expected a string, true, false or null at character 10)");
}

@end
