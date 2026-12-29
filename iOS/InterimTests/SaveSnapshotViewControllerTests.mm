#import "LobbyPalette.h"
#import "SaveSnapshotViewController.h"

#import <XCTest/XCTest.h>

@interface SaveSnapshotDelegateSpy : NSObject <SaveSnapshotViewControllerDelegate>

@property(nonatomic, readonly) NSString* chosen;
@property(nonatomic, readonly) NSString* notes;
@property(nonatomic, readonly) BOOL      disks;
@property(nonatomic, readonly) BOOL      roms;
@property(nonatomic, readonly) int       cancelled;

@end

@implementation SaveSnapshotDelegateSpy

- (void)saveSnapshot:(SaveSnapshotViewController*)controller didChoose:(NSString*)label withNotes:(const SnapshotNotes&)notes withDisks:(BOOL)disks withROMs:(BOOL)roms {
  _chosen = label;
  _notes  = [NSString stringWithUTF8String:notes.text().c_str()];
  _disks  = disks;
  _roms   = roms;
}

- (void)saveSnapshotDidCancel:(SaveSnapshotViewController*)controller {
  _cancelled++;
}

@end

@interface SaveSnapshotViewControllerTests : XCTestCase
@end

@implementation SaveSnapshotViewControllerTests {
  SaveSnapshotDelegateSpy*    _delegate;
  SaveSnapshotViewController* _controller;
}

- (void)setUp {
  _delegate   = [[SaveSnapshotDelegateSpy alloc] init];
  _controller = [[SaveSnapshotViewController alloc] initWithProposal:@"2026-12-23 12.05" delegate:_delegate];
  [_controller loadViewIfNeeded];
}

- (NSString*)footerOf:(NSInteger)section {
  return [_controller tableView:_controller.tableView titleForFooterInSection:section];
}

- (void)testAsksForTheNameOfTheSnapshotWithTheProposal {
  XCTAssertEqualObjects(_controller.title, @"Save a snapshot");
  XCTAssertEqualObjects(_controller.nameField.text, @"2026-12-23 12.05");
}

- (void)testReadsOnTheDarkCardsOfTheLobby {
  XCTAssertTrue([_controller isKindOfClass:LobbyTableViewController.class]);
  XCTAssertEqualObjects(_controller.nameField.textColor, LobbyPalette.text);
  XCTAssertEqualObjects(_controller.authorField.textColor, LobbyPalette.text);
  XCTAssertEqualObjects(_controller.descriptionView.textColor, LobbyPalette.text);
}

- (void)testNamesTheTileThatOpenedIt {
  XCTAssertTrue([[self footerOf:0] containsString:@"when you tapped Snapshot"]);
}

- (void)testAsksWhetherTheDisksAndTheROMsGoInAndSaysWhatItMeans {
  XCTAssertEqual([_controller numberOfSectionsInTableView:_controller.tableView], 5);
  XCTAssertTrue([[self footerOf:3] containsString:@"only what changed in each disk"]);
  XCTAssertTrue([[self footerOf:4] containsString:@"opens only where Interim has them"]);
}

- (void)testAsksForADescriptionAndAnAuthorAndSaysThatTheyAreOptional {
  XCTAssertEqualObjects([_controller tableView:_controller.tableView titleForHeaderInSection:1], @"Description");
  XCTAssertEqualObjects([_controller tableView:_controller.tableView titleForHeaderInSection:2], @"Author");
  XCTAssertNil([_controller tableView:_controller.tableView titleForHeaderInSection:0]);
  XCTAssertTrue([[self footerOf:2] containsString:@"if you want to say it"]);
}

- (void)testTellsTheDescriptionAndTheAuthorTyped {
  _controller.descriptionView.text = @"One Alto\nat rest";
  _controller.authorField.text     = @"Ada";
  [_controller choose];
  XCTAssertEqualObjects(_delegate.notes, @"One Alto\nat rest\nBy Ada");
}

- (void)testTellsNoNotesWhenNothingWasTyped {
  [_controller choose];
  XCTAssertEqualObjects(_delegate.notes, @"");
}

- (void)testSavesTheDisksAndTheROMsUnlessTheUserSaysNot {
  [_controller choose];
  XCTAssertTrue(_delegate.disks);
  XCTAssertTrue(_delegate.roms);
}

- (void)testTellsTheNameTypedAndWhatGoesIn {
  _controller.nameField.text = @"Gateway ready";
  _controller.disksSwitch.on = NO;
  [_controller choose];
  XCTAssertEqualObjects(_delegate.chosen, @"Gateway ready");
  XCTAssertFalse(_delegate.disks);
  XCTAssertTrue(_delegate.roms);
}

- (void)testTellsThatItWasCancelled {
  [_controller cancel];
  XCTAssertNil(_delegate.chosen);
  XCTAssertEqual(_delegate.cancelled, 1);
}

- (void)testProposesTheNameOfTheRoomOrRunThenTheDateAndTimeAsAFileNameCanHaveThem {
  NSDateComponents* parts = [[NSDateComponents alloc] init];
  parts.year   = 2026;
  parts.month  = 12;
  parts.day    = 23;
  parts.hour   = 9;
  parts.minute = 5;
  NSCalendar* calendar = [NSCalendar calendarWithIdentifier:NSCalendarIdentifierGregorian];
  NSDate* date = [calendar dateFromComponents:parts];
  XCTAssertEqualObjects([SaveSnapshotViewController proposalOf:@"rooms/network-mail.json" at:date], @"network-mail-2026-12-23 09.05");
  XCTAssertEqualObjects([SaveSnapshotViewController proposalOf:@"runs/xmsmall.json" at:date], @"xmsmall-2026-12-23 09.05");
}

@end
