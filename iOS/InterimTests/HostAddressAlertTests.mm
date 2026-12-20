#import "HostAddressAlert.h"

#import <XCTest/XCTest.h>

static NSString* const START = @"Start";

@interface HostAddressAlertListenerSpy : NSObject <HostAddressAlertListener>

@property(nonatomic, readonly) NSMutableArray<NSNumber*>* chosen;

@end

@implementation HostAddressAlertListenerSpy

- (instancetype)init {
  self = [super init];
  if (self) {
    _chosen = [NSMutableArray array];
  }
  return self;
}

- (void)hostAddressAlert:(HostAddressAlert*)alert didChoose:(int)hostAddress {
  [_chosen addObject:@(hostAddress)];
}

@end

@interface HostAddressAlertTests : XCTestCase
@end

@implementation HostAddressAlertTests {
  HostAddressAlertListenerSpy* _listener;
  HostAddressAlert*            _alert;
}

- (void)setUp {
  _listener = [[HostAddressAlertListenerSpy alloc] init];
  _alert    = [[HostAddressAlert alloc] initWithProposal:"101" listener:_listener];
}

- (UITextField*)field {
  return _alert.controller.textFields.firstObject;
}

- (UIAlertAction*)start {
  for (UIAlertAction* action in _alert.controller.actions) {
    if ([action.title isEqualToString:START]) {
      return action;
    }
  }
  return nil;
}

- (void)type:(NSString*)text {
  [self field].text = text;
  [_alert textDidChange];
}

- (void)testAsksForTheStationNumberInOneFieldWithTheProposalOnANumberPad {
  XCTAssertEqual(_alert.controller.preferredStyle, UIAlertControllerStyleAlert);
  XCTAssertEqual(_alert.controller.textFields.count, 1u);
  XCTAssertEqualObjects([self field].text, @"101");
  XCTAssertEqual([self field].keyboardType, UIKeyboardTypeNumberPad);
  XCTAssertTrue([self start].enabled);
  XCTAssertEqualObjects(_alert.controller.preferredAction, [self start]);
}

- (void)testRefusesToStartOnAnAddressTheBackplaneCannotWireWithTheWordsOfARunFile {
  [self type:@"400"];
  XCTAssertFalse([self start].enabled);
  XCTAssertEqualObjects(_alert.controller.message, @"\"400\": it is the Alto's Ethernet host address in octal, \"1\" to \"375\"");
}

- (void)testStartsAgainOnceTheAddressIsOneTheBackplaneCanWire {
  NSString* asked = _alert.controller.message;
  [self type:@"0"];
  [self type:@"102"];
  XCTAssertTrue([self start].enabled);
  XCTAssertEqualObjects(_alert.controller.message, asked);
}

- (void)testChoosingGivesTheListenerTheOctalAddressTyped {
  [self type:@"102"];
  [_alert choose];
  XCTAssertEqualObjects(_listener.chosen, (@[@(0102)]));
}

@end
