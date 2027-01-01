#import "AppearanceView.h"
#import "SetupView.h"
#import "SetupViewController.h"

#import <XCTest/XCTest.h>

#include "SetupSetting.hpp"
#include "SetupValues.hpp"

@interface SetupViewControllerTests : XCTestCase
@end

@implementation SetupViewControllerTests

- (void)testKeepsEachChangeAtOnceFromTheValuesItOpensWith {
  __block SetupValues  kept;
  __block BOOL         skips = YES;
  SetupViewController* setup = [[SetupViewController alloc] initWithRoom:@"One" values:SetupValues::ofInterim().withSwitch(SetupSetting::TITLE_BARS, false) skips:YES offersWiring:NO keep:^(const SetupValues& values, BOOL skipped) {
    kept  = values;
    skips = skipped;
  }];
  [setup loadViewIfNeeded];
  XCTAssertEqualObjects(setup.setupView.roomLabel.text, @"One");
  XCTAssertEqualObjects(setup.setupView.goButton.accessibilityLabel, @"Done");
  XCTAssertFalse(setup.setupView.appearanceView.titleBarsSwitch.on);
  XCTAssertTrue(kept.isEmpty());
  setup.setupView.skipSwitch.on = NO;
  [setup.setupView.skipSwitch sendActionsForControlEvents:UIControlEventValueChanged];
  XCTAssertFalse(skips);
  XCTAssertTrue(kept.areThoseOf(SetupValues::ofInterim().withSwitch(SetupSetting::TITLE_BARS, false)));
}

@end
