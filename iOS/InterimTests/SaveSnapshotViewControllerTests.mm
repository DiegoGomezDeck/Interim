#import "SaveSnapshotViewController.h"

#import <XCTest/XCTest.h>

@interface SaveSnapshotDelegateSpy : NSObject <SaveSnapshotViewControllerDelegate>

@property(nonatomic, readonly) NSString* chosen;
@property(nonatomic, readonly) BOOL      disks;
@property(nonatomic, readonly) BOOL      roms;
@property(nonatomic, readonly) int       cancelled;

@end

@implementation SaveSnapshotDelegateSpy

- (void)saveSnapshot:(SaveSnapshotViewController*)controller didChoose:(NSString*)label withDisks:(BOOL)disks withROMs:(BOOL)roms {
  _chosen = label;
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

- (void)testAsksWhetherTheDisksAndTheROMsGoInAndSaysWhatItMeans {
  XCTAssertEqual([_controller numberOfSectionsInTableView:_controller.tableView], 3);
  XCTAssertTrue([[self footerOf:1] containsString:@"only what changed in each disk"]);
  XCTAssertTrue([[self footerOf:2] containsString:@"opens only where Interim has them"]);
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
