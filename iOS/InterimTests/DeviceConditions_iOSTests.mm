#import "DeviceConditions_iOS.hpp"

#import <XCTest/XCTest.h>

#include <memory>

@interface DeviceFake : NSObject
@property(nonatomic) NSProcessInfoThermalState          thermalState;
@property(nonatomic, getter=isLowPowerModeEnabled) BOOL lowPowerModeEnabled;
@end

@implementation DeviceFake
@end

@interface NotificationCenterSpy : NSNotificationCenter
@property(nonatomic, copy) void (^onRegistration)(void);
@end

@implementation NotificationCenterSpy

- (id<NSObject>)addObserverForName:(NSNotificationName)name object:(id)object queue:(NSOperationQueue*)queue usingBlock:(void (^)(NSNotification*))block {
  if (_onRegistration) {
    _onRegistration();
  }
  return [super addObserverForName:name object:object queue:queue usingBlock:block];
}

@end

@interface DeviceConditions_iOSTests : XCTestCase
@end

@implementation DeviceConditions_iOSTests {
  DeviceFake*                           _device;
  NotificationCenterSpy*                _notifications;
  NSMutableArray<NSArray<NSNumber*>*>*  _seen;
  std::unique_ptr<DeviceConditions_iOS> _conditions;
}

- (void)setUp {
  _device        = [[DeviceFake alloc] init];
  _notifications = [[NotificationCenterSpy alloc] init];
  _seen          = [[NSMutableArray alloc] init];
}

- (void)watch {
  NSMutableArray<NSArray<NSNumber*>*>* seen = _seen;
  _conditions = std::make_unique<DeviceConditions_iOS>((NSProcessInfo*) (id) _device, _notifications, ^(NSProcessInfoThermalState thermalState, bool lowPowerMode) {
    [seen addObject:@[ @(thermalState), @(lowPowerMode) ]];
  });
}

- (void)testTellsTheConditionsAtTheStart {
  _device.thermalState        = NSProcessInfoThermalStateFair;
  _device.lowPowerModeEnabled = YES;
  [self watch];
  XCTAssertEqualObjects(_seen, (@[ @[ @(NSProcessInfoThermalStateFair), @(true) ] ]));
}

- (void)testReadsTheThermalStateBeforeItRegistersOrIOSDoesNotNotifyItsChanges {
  NSMutableArray* seen                = _seen;
  NSMutableArray* seenAtRegistrations = [[NSMutableArray alloc] init];
  _notifications.onRegistration = ^{
    [seenAtRegistrations addObject:@(seen.count)];
  };
  [self watch];
  XCTAssertEqualObjects(seenAtRegistrations, (@[ @1, @1 ]));
}

- (void)testTellsTheConditionsWhenTheThermalStateChanges {
  [self watch];
  _device.thermalState = NSProcessInfoThermalStateSerious;
  [_notifications postNotificationName:NSProcessInfoThermalStateDidChangeNotification object:nil];
  XCTAssertEqualObjects(_seen, (@[ @[ @(NSProcessInfoThermalStateNominal), @(false) ], @[ @(NSProcessInfoThermalStateSerious), @(false) ] ]));
}

- (void)testTellsTheConditionsWhenTheLowPowerModeChanges {
  [self watch];
  _device.lowPowerModeEnabled = YES;
  [_notifications postNotificationName:NSProcessInfoPowerStateDidChangeNotification object:nil];
  XCTAssertEqualObjects(_seen, (@[ @[ @(NSProcessInfoThermalStateNominal), @(false) ], @[ @(NSProcessInfoThermalStateNominal), @(true) ] ]));
}

- (void)testTellsNothingOnceItIsGone {
  [self watch];
  _conditions.reset();
  [_notifications postNotificationName:NSProcessInfoThermalStateDidChangeNotification object:nil];
  [_notifications postNotificationName:NSProcessInfoPowerStateDidChangeNotification object:nil];
  XCTAssertEqual(_seen.count, 1u);
}

@end
