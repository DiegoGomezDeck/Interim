#import "StartChoiceViewController.h"

#import "InterimBundle.hpp"
#import "LobbyPalette.h"
#import "MillisClockFake.hpp"

#import <XCTest/XCTest.h>

#include "NamedSnapshot.hpp"
#include "Room.hpp"
#include "RoomJSON.hpp"
#include "files/LocalResourceFiles.hpp"
#include "files/InstalledPROMs.hpp"
#include "files/PROMImageFiles.hpp"
#include "help/SnapshotNotes.hpp"
#include "running/ConsoleSessionHost.hpp"
#include "running/RunSession.hpp"
#include "snapshots/RoomFile.hpp"
#include "snapshots/RoomSnapshot.hpp"
#include "snapshots/UserSnapshots.hpp"

#include <sstream>
#include <string>
#include <vector>

static const int            SOME_SCANLINES  = 100000;
static const NSTimeInterval READING_SECONDS = 10;
static const NSTimeInterval POLL_SECONDS    = 0.02;
static NSString* const      ONE_SCREEN      = @"\uFFFC ";

static const char* const ONE = "{\"name\": \"One\", \"drive0\": null, \"snapshots\": [{\"label\": \"Ready\", \"file\": \"ready.snapshot\", \"help\": \"Only `SetTime` is left\"}, {\"label\": \"Damaged\", \"file\": \"damaged.snapshot\"}]}";

@interface StartChoiceDelegateSpy : NSObject <StartChoiceDelegate>

@property(nonatomic, readonly) int       fromScratch;
@property(nonatomic, readonly) NSString* opened;
@property(nonatomic, readonly) size_t    altos;
@property(nonatomic, readonly) int       setups;

@end

@implementation StartChoiceDelegateSpy

- (void)startChoiceDidChooseScratch:(StartChoiceViewController*)choice {
  _fromScratch++;
}

- (void)startChoiceDidAskForSetup:(StartChoiceViewController*)choice {
  _setups++;
}

- (void)startChoice:(StartChoiceViewController*)choice didOpen:(const RoomSnapshot&)opened of:(const NamedSnapshot&)snapshot {
  _opened = [NSString stringWithUTF8String:snapshot.label().c_str()];
  _altos  = opened.machinesFor(RoomJSON::read("one.json", ONE)).size();
}

@end

@interface StartChoiceViewControllerTests : XCTestCase
@end

@implementation StartChoiceViewControllerTests {
  LocalResourceFiles         _files;
  NSString*                  _folder;
  StartChoiceDelegateSpy*    _delegate;
  StartChoiceViewController* _controller;
}

- (void)setUp {
  NSString* folder = [NSTemporaryDirectory() stringByAppendingPathComponent:@"InterimTests-StartChoice"];
  _folder          = folder;
  [NSFileManager.defaultManager removeItemAtPath:folder error:nil];
  [NSFileManager.defaultManager createDirectoryAtPath:folder withIntermediateDirectories:YES attributes:nil error:nil];
  [self saveTheRoomAt:[folder stringByAppendingPathComponent:@"ready.snapshot"]];
  [@"Interim snapshot, but damaged" writeToFile:[folder stringByAppendingPathComponent:@"damaged.snapshot"] atomically:YES encoding:NSUTF8StringEncoding error:nil];
  _delegate   = [[StartChoiceDelegateSpy alloc] init];
  [self ask];
}

- (void)ask {
  _controller = [[StartChoiceViewController alloc] initWithRoom:RoomJSON::read("one.json", ONE) restricted:_folder.UTF8String proms:InstalledPROMs(_folder.UTF8String, _folder.UTF8String) user:[self user] files:&_files delegate:_delegate];
  [_controller loadViewIfNeeded];
}

- (UserSnapshots)user {
  return UserSnapshots(_folder.UTF8String, "runs/one.json");
}

- (void)saveAsTheUser:(const std::vector<std::string>&)labels {
  for (const std::string& label : labels) {
    [self user].save(label, RoomSnapshot([_folder stringByAppendingPathComponent:@"ready.snapshot"].UTF8String));
  }
  [self ask];
}

- (NSIndexPath*)userRow:(NSInteger)row {
  return [NSIndexPath indexPathForRow:row inSection:2];
}

- (void)saveTheRoomAt:(NSString*)path {
  const PROMImageFiles proms(InterimBundle::promFolder());
  std::ostringstream   out;
  MillisClockFake      clock;
  ConsoleSessionHost   host(&clock, out);
  RunSession           session(RoomJSON::read("one.json", ONE).machine(0).run(), &proms, "", &host);
  session.session()->machine()->run(SOME_SCANLINES);
  RoomSnapshot(std::vector<MachineSnapshot>{ session.snapshot() }).writeTo(path.UTF8String);
}

- (NSIndexPath*)row:(NSInteger)row {
  return row == 0 ? [NSIndexPath indexPathForRow:0 inSection:0] : [NSIndexPath indexPathForRow:row - 1 inSection:1];
}

- (UITableViewCell*)cellOfRow:(NSInteger)row {
  return [_controller tableView:_controller.tableView cellForRowAtIndexPath:[self row:row]];
}

- (UIListContentConfiguration*)contentOfRow:(NSInteger)row {
  return (UIListContentConfiguration*) [self cellOfRow:row].contentConfiguration;
}

- (void)choose:(NSInteger)row {
  [_controller tableView:_controller.tableView didSelectRowAtIndexPath:[self row:row]];
}

- (void)testAsksWhereToStartTheRoomItIsTitledAfter {
  XCTAssertEqualObjects(_controller.title, @"One");
  XCTAssertEqualObjects([_controller tableView:_controller.tableView titleForHeaderInSection:0], @"Choose where to start");
}

- (void)testOffersToStartFromScratchAndThenFromEachSnapshotWithItsHelp {
  XCTAssertEqual([_controller tableView:_controller.tableView numberOfRowsInSection:0], 1);
  XCTAssertEqual([_controller tableView:_controller.tableView numberOfRowsInSection:1], 2);
  XCTAssertEqualObjects([_controller tableView:_controller.tableView titleForHeaderInSection:1], @"Or start from a snapshot");
  XCTAssertEqualObjects([self contentOfRow:0].text, @"Start from scratch");
  XCTAssertEqualObjects([self contentOfRow:1].text, @"Ready");
  XCTAssertEqualObjects([self contentOfRow:1].secondaryAttributedText.string, [@"Only SetTime is left\n" stringByAppendingString:ONE_SCREEN]);
  XCTAssertEqualObjects([self contentOfRow:2].text, @"Damaged");
}

- (void)testReadsOnTheDarkCardsOfTheLobby {
  UIListContentConfiguration* const scratch = [self contentOfRow:0];
  XCTAssertTrue([_controller isKindOfClass:LobbyTableViewController.class]);
  XCTAssertEqualObjects(scratch.textProperties.color, LobbyPalette.accent);
  XCTAssertEqualObjects(scratch.secondaryTextProperties.color, LobbyPalette.secondaryText);
  XCTAssertEqualObjects([self contentOfRow:1].textProperties.color, LobbyPalette.text);
  XCTAssertEqualObjects([self contentOfRow:1].secondaryTextProperties.color, LobbyPalette.secondaryText);
}

- (void)testSetsStartingFromScratchApartWithAnIconAColorOfItsOwnAndWhatItMeans {
  UIListContentConfiguration* const scratch = [self contentOfRow:0];
  XCTAssertNotNil(scratch.image);
  XCTAssertEqualObjects(scratch.secondaryText, @"Every Alto starts from its disks, and you type the commands of the help.");
  XCTAssertNotEqualObjects(scratch.textProperties.color, [self contentOfRow:1].textProperties.color);
}

- (void)testShowsTheSnapshotsOfTheUserRightUnderScratchInARoomThatNamesNone {
  [self saveAsTheUser:{ "First" }];
  _controller = [[StartChoiceViewController alloc] initWithRoom:RoomJSON::read("one.json", "{\"name\": \"One\", \"drive0\": null}") restricted:_folder.UTF8String proms:InstalledPROMs(_folder.UTF8String, _folder.UTF8String) user:[self user] files:&_files delegate:_delegate];
  [_controller loadViewIfNeeded];
  XCTAssertEqual([_controller numberOfSectionsInTableView:_controller.tableView], 2);
  XCTAssertEqualObjects([_controller tableView:_controller.tableView titleForHeaderInSection:1], @"Your snapshots");
  [_controller tableView:_controller.tableView didSelectRowAtIndexPath:[NSIndexPath indexPathForRow:0 inSection:1]];
  XCTAssertEqualObjects(_delegate.opened, @"First");
}

- (void)testShowsTheCommandsOfTheHelpInTheFontOfCode {
  UIFont* command = [[self contentOfRow:1].secondaryAttributedText attribute:NSFontAttributeName atIndex:[@"Only " length] effectiveRange:nil];
  XCTAssertTrue(command.fontDescriptor.symbolicTraits & UIFontDescriptorTraitMonoSpace);
}

- (UIImage*)screenOfRow:(NSInteger)row {
  NSAttributedString* details = [self contentOfRow:row].secondaryAttributedText;
  return ((NSTextAttachment*) [details attribute:NSAttachmentAttributeName atIndex:details.length - ONE_SCREEN.length effectiveRange:nil]).image;
}

- (void)testShowsTheScreenOfTheAltoOfASnapshotOnceItIsReadInThePlaceKeptForIt {
  UIImage* blank  = [self screenOfRow:1];
  NSDate*  giveUp = [NSDate dateWithTimeIntervalSinceNow:READING_SECONDS];
  while ([UIImagePNGRepresentation([self screenOfRow:1]) isEqual:UIImagePNGRepresentation(blank)] && giveUp.timeIntervalSinceNow > 0) {
    [NSRunLoop.mainRunLoop runMode:NSDefaultRunLoopMode beforeDate:[NSDate dateWithTimeIntervalSinceNow:POLL_SECONDS]];
  }
  XCTAssertTrue(CGSizeEqualToSize([self screenOfRow:1].size, blank.size));
  XCTAssertNotEqualObjects(UIImagePNGRepresentation([self screenOfRow:1]), UIImagePNGRepresentation(blank));
  XCTAssertEqualObjects(UIImagePNGRepresentation([self screenOfRow:2]), UIImagePNGRepresentation(blank));
}

- (void)testShowsTheScreenOfEveryAltoOfASnapshotThatCarriesARoomOfMoreAltosThanTodays {
  NSString* const    path = [_folder stringByAppendingPathComponent:@"ready.snapshot"];
  const RoomSnapshot one(path.UTF8String);
  const RoomFile     two("rooms/two.json", "{\"machines\": [{\"label\": \"Here\", \"drive0\": null}, {\"label\": \"There\", \"drive0\": null}]}");
  const std::vector<MachineSnapshot>& alto = one.machinesFor(RoomJSON::read("one.json", ONE));
  RoomSnapshot({ alto[0], alto[0] }).withRoomFile(two).writeTo(path.UTF8String);
  [self ask];
  [self waitForTheDetailsOfRow:1 toBe:[@"Only SetTime is left\n" stringByAppendingFormat:@"%@%@", ONE_SCREEN, ONE_SCREEN]];
}

- (void)waitForTheDetailsOfRow:(NSInteger)row toBe:(NSString*)expected {
  NSDate* const giveUp = [NSDate dateWithTimeIntervalSinceNow:READING_SECONDS];
  while (![[self contentOfRow:row].secondaryAttributedText.string isEqualToString:expected] && giveUp.timeIntervalSinceNow > 0) {
    [NSRunLoop.mainRunLoop runMode:NSDefaultRunLoopMode beforeDate:[NSDate dateWithTimeIntervalSinceNow:POLL_SECONDS]];
  }
  XCTAssertEqualObjects([self contentOfRow:row].secondaryAttributedText.string, expected);
}

- (void)testShowsTheNotesOfWhoeverSavedASnapshotUnderItsHelpOnceItIsRead {
  NSString* const path = [_folder stringByAppendingPathComponent:@"ready.snapshot"];
  RoomSnapshot(path.UTF8String).withNotes(SnapshotNotes("One Alto\nat rest", "Ada")).writeTo(path.UTF8String);
  [self ask];
  [self waitForTheDetailsOfRow:1 toBe:[@"Only SetTime is left\nOne Alto\nat rest\nBy Ada\n" stringByAppendingString:ONE_SCREEN]];
}

- (void)testStartsFromScratch {
  [self choose:0];
  XCTAssertEqual(_delegate.fromScratch, 1);
  XCTAssertNil(_delegate.opened);
}

- (void)testOpensTheSnapshotChosen {
  [self choose:1];
  XCTAssertEqualObjects(_delegate.opened, @"Ready");
  XCTAssertEqual(_delegate.altos, 1u);
  XCTAssertEqual(_delegate.fromScratch, 0);
}

- (void)testDisablesASnapshotThatDoesNotOpenAndSaysWhyUnderIt {
  [self choose:2];
  XCTAssertNil(_delegate.opened);
  XCTAssertEqualObjects([self contentOfRow:2].secondaryAttributedText.string, @"Not opened: the snapshot is damaged");
  XCTAssertEqual([self cellOfRow:2].selectionStyle, UITableViewCellSelectionStyleNone);
  XCTAssertEqual([self cellOfRow:1].selectionStyle, UITableViewCellSelectionStyleDefault);
}

- (void)testStillStartsFromScratchAfterASnapshotThatDidNotOpen {
  [self choose:2];
  [self choose:2];
  [self choose:0];
  XCTAssertEqual(_delegate.fromScratch, 1);
}

- (void)testShowsNoSnapshotsOfTheUserUntilOneIsSaved {
  XCTAssertEqual([_controller numberOfSectionsInTableView:_controller.tableView], 2);
}

- (void)testOffersTheSnapshotsOfTheUserUnderThoseOfTheRoom {
  [self saveAsTheUser:{ "First", "Second" }];
  UITableViewCell* second = [_controller tableView:_controller.tableView cellForRowAtIndexPath:[self userRow:1]];
  XCTAssertEqual([_controller numberOfSectionsInTableView:_controller.tableView], 3);
  XCTAssertEqualObjects([_controller tableView:_controller.tableView titleForHeaderInSection:2], @"Your snapshots");
  XCTAssertEqual([_controller tableView:_controller.tableView numberOfRowsInSection:2], 2);
  XCTAssertEqualObjects(((UIListContentConfiguration*) second.contentConfiguration).text, @"Second");
}

- (void)testOpensTheSnapshotOfTheUserChosen {
  [self saveAsTheUser:{ "First", "Second" }];
  [_controller tableView:_controller.tableView didSelectRowAtIndexPath:[self userRow:0]];
  XCTAssertEqualObjects(_delegate.opened, @"First");
  XCTAssertEqual(_delegate.fromScratch, 0);
}

- (void)testOffersToExportOrDeleteOnlyTheSnapshotsOfTheUserInTheMenuOfEach {
  [self saveAsTheUser:{ "First" }];
  UITableViewCell* const own  = [_controller tableView:_controller.tableView cellForRowAtIndexPath:[self userRow:0]];
  UIButton* const        more = (UIButton*) own.accessoryView;
  XCTAssertTrue([more isKindOfClass:UIButton.class]);
  XCTAssertTrue(more.showsMenuAsPrimaryAction);
  XCTAssertEqualObjects(more.accessibilityLabel, @"Export or delete First");
  XCTAssertEqualObjects([more.menu.children valueForKey:@"title"], (@[ @"Export", @"Delete" ]));
  XCTAssertTrue(((UIAction*) more.menu.children.lastObject).attributes & UIMenuElementAttributesDestructive);
  XCTAssertNil([self cellOfRow:0].accessoryView);
  XCTAssertNil([self cellOfRow:1].accessoryView);
}

- (void)testOffersSetupOnlyWhereTheRoomSkipsIt {
  XCTAssertNil(_controller.navigationItem.rightBarButtonItem);
  _controller.offersSetup = YES;
  UIBarButtonItem* setup = _controller.navigationItem.rightBarButtonItem;
  XCTAssertEqualObjects(setup.title, @"Setup");
  [UIApplication.sharedApplication sendAction:setup.action to:setup.target from:nil forEvent:nil];
  XCTAssertEqual(_delegate.setups, 1);
  _controller.offersSetup = NO;
  XCTAssertNil(_controller.navigationItem.rightBarButtonItem);
}

- (void)testDeletesASnapshotOfTheUserAndKeepsTheOthers {
  [self saveAsTheUser:{ "First", "Second" }];
  [_controller deleteSnapshotAt:0];
  XCTAssertEqual([_controller tableView:_controller.tableView numberOfRowsInSection:2], 1);
  XCTAssertEqual([self user].all().size(), 1u);
  XCTAssertEqual([self user].all().at(0).label(), "Second");
  [_controller deleteSnapshotAt:0];
  XCTAssertEqual([_controller numberOfSectionsInTableView:_controller.tableView], 2);
}

- (void)testExportsTheFileOfTheSnapshotUnderItsName {
  [self saveAsTheUser:{ "First" }];
  NSURL* file = [_controller fileOfSnapshotAt:0];
  XCTAssertEqualObjects(file.lastPathComponent, @"First.snapshot");
  XCTAssertTrue([NSFileManager.defaultManager fileExistsAtPath:file.path]);
}

@end
