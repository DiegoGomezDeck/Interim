#import "ActivityView.h"
#import "FoldButton.h"

#import <XCTest/XCTest.h>

#include "activity/ActivityReport.hpp"
#include "activity/AltoHardwareActivity.hpp"
#include "audio/AudioDAC.hpp"
#include "fakes/AltoHardwareRig.hpp"
#include "fakes/NOPMicroInstructionMemoryFake.hpp"
#include "input/InputDevices.hpp"
#include "system/AltoBoards.hpp"
#include "system/AltoHardware.hpp"

#include <memory>

static const CGSize CARD = { 377, 1000 };

@interface HeightCounter : NSObject <ActivityViewDelegate>

@property(nonatomic, readonly) NSInteger changes;

@end

@implementation HeightCounter

- (void)activityViewDidChangeHeight:(ActivityView*)activityView {
  _changes++;
}

@end

@interface ActivityViewTests : XCTestCase
@end

@implementation ActivityViewTests {
  std::unique_ptr<NOPMicroInstructionMemoryFake> _microcode;
  std::unique_ptr<InputDevices>                  _devices;
  std::unique_ptr<AudioDAC>                      _dac;
  std::unique_ptr<AltoHardwareRig>               _rig;
  std::unique_ptr<AltoHardware>                  _alto;
  std::unique_ptr<AltoHardwareActivity>          _activity;
  ActivityView*                                  _view;
  HeightCounter*                                 _counter;
}

- (void)setUp {
  _microcode     = std::make_unique<NOPMicroInstructionMemoryFake>();
  _devices       = std::make_unique<InputDevices>();
  _dac           = std::make_unique<AudioDAC>(_devices.get());
  _rig           = std::make_unique<AltoHardwareRig>(_microcode.get(), _dac.get());
  _alto          = std::unique_ptr<AltoHardware>(new AltoHardware(_rig->altoWith(AltoBoards::none())));
  _activity      = std::make_unique<AltoHardwareActivity>(_alto.get());
  _counter       = [[HeightCounter alloc] init];
  _view          = [[ActivityView alloc] initWithFrame:CGRectMake(0, 0, CARD.width, CARD.height)];
  _view.delegate = _counter;
}

- (CGFloat)height {
  return [_view sizeThatFits:CARD].height;
}

- (void)testTellsTheShareOfEachGroupOfTasks {
  _alto->run(100);
  [_view showReport:ActivityReport(*_activity)];
  XCTAssertEqualObjects(_view.chart.accessibilityLabel, @"emulator 100 %, display 0 %, memory refresh 0 %, disk 0 %, Ethernet 0 %, other 0 %");
}

- (void)testGrowsWithItsFirstReportAndNotWithTheNextOnes {
  const CGFloat before = [self height];
  [_view showReport:ActivityReport(*_activity)];
  XCTAssertGreaterThan([self height], before);
  XCTAssertFalse(_view.detailsButton.hidden);
  _alto->run(100);
  [_view showReport:ActivityReport(*_activity)];
  XCTAssertEqual(_counter.changes, 1);
}

- (void)testUnfoldsAndFoldsItsDetails {
  [_view showReport:ActivityReport(*_activity)];
  const CGFloat folded = [self height];
  [_view.detailsButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertGreaterThan([self height], folded);
  XCTAssertEqualObjects(_view.detailsButton.accessibilityValue, @"Unfolded");
  [_view foldOrUnfoldDetails];
  XCTAssertEqual([self height], folded);
}

- (void)testSaysThatTheAltoIsOffInPlaceOfItsActivity {
  const CGFloat before = [self height];
  [_view showReport:ActivityReport(*_activity)];
  [_view showPowerOff];
  XCTAssertEqual([self height], before);
  XCTAssertTrue(_view.detailsButton.hidden);
  XCTAssertEqualObjects(_view.chart.accessibilityLabel, @"The Alto is off.");
}

@end
