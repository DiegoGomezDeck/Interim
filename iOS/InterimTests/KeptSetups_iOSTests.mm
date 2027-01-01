#import "KeptSetups_iOS.hpp"

#import <XCTest/XCTest.h>

#include "SetupSetting.hpp"

static NSString* const SUITE = @"KeptSetups_iOSTests";

@interface KeptSetups_iOSTests : XCTestCase
@end

@implementation KeptSetups_iOSTests {
  NSUserDefaults* _defaults;
}

- (void)setUp {
  _defaults = [[NSUserDefaults alloc] initWithSuiteName:SUITE];
  [_defaults removePersistentDomainForName:SUITE];
}

- (void)tearDown {
  [_defaults removePersistentDomainForName:SUITE];
}

- (void)testHasNothingOfARoomNeverStarted {
  XCTAssertTrue(KeptSetups_iOS(_defaults).of("runs/one.json").isEmpty());
  XCTAssertTrue(KeptSetups_iOS(_defaults).last().isEmpty());
}

- (void)testKeepsTheSetupOfEachRoomAndTheValuesOfTheLastOne {
  const KeptSetups_iOS setups(_defaults);
  const SetupValues    silent = SetupValues::ofInterim().withSwitch(SetupSetting::HARDWARE_SOUND, false);
  setups.keep("runs/one.json", KeptSetup::none().with(silent, false));
  setups.keep("runs/two.json", KeptSetup::none().with(SetupValues::ofInterim(), true));
  XCTAssertTrue(setups.of("runs/one.json").values().areThoseOf(silent));
  XCTAssertFalse(setups.of("runs/one.json").skips());
  XCTAssertTrue(setups.of("runs/two.json").skips());
  XCTAssertTrue(setups.last().areThoseOf(SetupValues::ofInterim()));
}

- (void)testHasNothingInATextThatIsDamaged {
  [_defaults setObject:@"{" forKey:@"interim.setup.runs/one.json"];
  [_defaults setObject:@"{" forKey:@"interim.setup.last"];
  XCTAssertTrue(KeptSetups_iOS(_defaults).of("runs/one.json").isEmpty());
  XCTAssertTrue(KeptSetups_iOS(_defaults).last().isEmpty());
}

@end
