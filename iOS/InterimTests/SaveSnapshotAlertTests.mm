#import "SaveSnapshotAlert.h"

#import <XCTest/XCTest.h>

@interface SaveSnapshotAlertListenerSpy : NSObject <SaveSnapshotAlertListener>

@property(nonatomic, readonly) NSString* chosen;
@property(nonatomic, readonly) int       cancelled;

@end

@implementation SaveSnapshotAlertListenerSpy

- (void)saveSnapshotAlert:(SaveSnapshotAlert*)alert didChoose:(NSString*)label {
  _chosen = label;
}

- (void)saveSnapshotAlertDidCancel:(SaveSnapshotAlert*)alert {
  _cancelled++;
}

@end

@interface SaveSnapshotAlertTests : XCTestCase
@end

@implementation SaveSnapshotAlertTests {
  SaveSnapshotAlertListenerSpy* _listener;
  SaveSnapshotAlert*            _alert;
}

- (void)setUp {
  _listener = [[SaveSnapshotAlertListenerSpy alloc] init];
  _alert    = [[SaveSnapshotAlert alloc] initWithProposal:@"2026-12-23 12.05" listener:_listener];
}

- (UITextField*)field {
  return _alert.controller.textFields.firstObject;
}

- (void)testAsksForTheNameOfTheSnapshotWithTheProposal {
  XCTAssertEqualObjects(_alert.controller.title, @"Save a snapshot");
  XCTAssertEqual(_alert.controller.textFields.count, 1u);
  XCTAssertEqualObjects([self field].text, @"2026-12-23 12.05");
}

- (void)testOffersToSaveWithReturnAndToCancel {
  XCTAssertEqualObjects(_alert.controller.preferredAction.title, @"Save");
  XCTAssertEqualObjects(_alert.controller.actions.firstObject.title, @"Cancel");
  XCTAssertEqual(_alert.controller.actions.firstObject.style, UIAlertActionStyleCancel);
}

- (void)testTellsTheNameTyped {
  [self field].text = @"Gateway ready";
  [_alert choose];
  XCTAssertEqualObjects(_listener.chosen, @"Gateway ready");
}

- (void)testTellsThatItWasCancelled {
  [_alert cancel];
  XCTAssertNil(_listener.chosen);
  XCTAssertEqual(_listener.cancelled, 1);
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
  XCTAssertEqualObjects([SaveSnapshotAlert proposalOf:@"rooms/network-mail.json" at:date], @"network-mail-2026-12-23 09.05");
  XCTAssertEqualObjects([SaveSnapshotAlert proposalOf:@"runs/xmsmall.json" at:date], @"xmsmall-2026-12-23 09.05");
}

@end
