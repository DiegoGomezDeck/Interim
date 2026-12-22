#import "StartChoiceViewController.h"

#import "InterimBundle.hpp"
#import "MillisClockFake.hpp"

#import <XCTest/XCTest.h>

#include "NamedSnapshot.hpp"
#include "Room.hpp"
#include "RoomJSON.hpp"
#include "files/LocalResourceFiles.hpp"
#include "files/PROMImageFiles.hpp"
#include "running/ConsoleSessionHost.hpp"
#include "running/RunSession.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <sstream>
#include <string>
#include <vector>

static const char* const ONE = "{\"name\": \"One\", \"drive0\": null, \"snapshots\": [{\"label\": \"Ready\", \"file\": \"ready.snapshot\", \"help\": \"Only `SetTime` is left\"}, {\"label\": \"Damaged\", \"file\": \"damaged.snapshot\"}]}";

@interface StartChoiceDelegateSpy : NSObject <StartChoiceDelegate>

@property(nonatomic, readonly) int       fromScratch;
@property(nonatomic, readonly) NSString* opened;
@property(nonatomic, readonly) size_t    altos;

@end

@implementation StartChoiceDelegateSpy

- (void)startChoiceDidChooseScratch:(StartChoiceViewController*)choice {
  _fromScratch++;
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
  StartChoiceDelegateSpy*    _delegate;
  StartChoiceViewController* _controller;
}

- (void)setUp {
  NSString* folder = [NSTemporaryDirectory() stringByAppendingPathComponent:@"InterimTests-StartChoice"];
  [NSFileManager.defaultManager createDirectoryAtPath:folder withIntermediateDirectories:YES attributes:nil error:nil];
  [self saveTheRoomAt:[folder stringByAppendingPathComponent:@"ready.snapshot"]];
  [@"Interim snapshot, but damaged" writeToFile:[folder stringByAppendingPathComponent:@"damaged.snapshot"] atomically:YES encoding:NSUTF8StringEncoding error:nil];
  _delegate   = [[StartChoiceDelegateSpy alloc] init];
  _controller = [[StartChoiceViewController alloc] initWithRoom:RoomJSON::read("one.json", ONE) restricted:folder.UTF8String files:&_files delegate:_delegate];
  [_controller loadViewIfNeeded];
}

- (void)saveTheRoomAt:(NSString*)path {
  const PROMImageFiles proms(InterimBundle::promFolder());
  std::ostringstream   out;
  MillisClockFake      clock;
  ConsoleSessionHost   host(&clock, out);
  const RunSession     session(RoomJSON::read("one.json", ONE).machine(0).run(), &proms, "", &host);
  RoomSnapshot(std::vector<MachineSnapshot>{ session.snapshot() }).writeTo(path.UTF8String);
}

- (NSIndexPath*)row:(NSInteger)row {
  return [NSIndexPath indexPathForRow:row inSection:0];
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
  XCTAssertEqual([_controller tableView:_controller.tableView numberOfRowsInSection:0], 3);
  XCTAssertEqualObjects([self contentOfRow:0].text, @"Start from scratch");
  XCTAssertEqualObjects([self contentOfRow:1].text, @"Ready");
  XCTAssertEqualObjects([self contentOfRow:1].secondaryAttributedText.string, @"Only SetTime is left");
  XCTAssertEqualObjects([self contentOfRow:2].text, @"Damaged");
}

- (void)testShowsTheCommandsOfTheHelpInTheFontOfCode {
  UIFont* command = [[self contentOfRow:1].secondaryAttributedText attribute:NSFontAttributeName atIndex:[@"Only " length] effectiveRange:nil];
  XCTAssertTrue(command.fontDescriptor.symbolicTraits & UIFontDescriptorTraitMonoSpace);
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

@end
