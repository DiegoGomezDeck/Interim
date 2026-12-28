#import "DeviceConditionsText_iOS.hpp"

#import <XCTest/XCTest.h>

@interface DeviceConditionsText_iOSTests : XCTestCase
@end

@implementation DeviceConditionsText_iOSTests

- (void)testTellsTheThermalStateAndTheLowPowerModeOfTheDevice {
  XCTAssertEqualObjects(@(DeviceConditionsText_iOS::of(NSProcessInfoThermalStateNominal, false).c_str()), @"the device's thermal state is nominal, Low Power Mode is off");
  XCTAssertEqualObjects(@(DeviceConditionsText_iOS::of(NSProcessInfoThermalStateFair, false).c_str()), @"the device's thermal state is fair, Low Power Mode is off");
  XCTAssertEqualObjects(@(DeviceConditionsText_iOS::of(NSProcessInfoThermalStateSerious, true).c_str()), @"the device's thermal state is serious, Low Power Mode is on");
  XCTAssertEqualObjects(@(DeviceConditionsText_iOS::of(NSProcessInfoThermalStateCritical, true).c_str()), @"the device's thermal state is critical, Low Power Mode is on");
}

@end
