#import "AppearanceView.h"
#import "FoldButton.h"
#import "LookChoice.h"
#import "LookChoiceSwatches.h"
#import "SetupView.h"

#import <XCTest/XCTest.h>

#include "SetupSetting.hpp"
#include "SetupValues.hpp"
#include "setup/KeptSetup.hpp"
#include "setup/RoomSetup.hpp"
#include "setup/SetupText.hpp"

static const CGRect  PANEL          = { { 0, 0 }, { 399, 1100 } };
static const CGFloat PLACE_ACCURACY = 0.01;

@interface SetupViewDelegateSpy : NSObject <SetupViewDelegate>

@property(nonatomic, readonly) int changes;
@property(nonatomic, readonly) int starts;
@property(nonatomic, readonly) int returns;

@end

@implementation SetupViewDelegateSpy

- (void)setupViewDidChange:(SetupView*)setupView {
  _changes++;
}

- (void)setupViewDidAskToGo:(SetupView*)setupView {
  _starts++;
}

- (void)setupViewDidAskToGoBack:(SetupView*)setupView {
  _returns++;
}

@end

@interface SetupViewTests : XCTestCase
@end

@implementation SetupViewTests {
  SetupView*            _view;
  AppearanceView*       _appearance;
  SetupViewDelegateSpy* _delegate;
}

- (void)setUp {
  _delegate      = [[SetupViewDelegateSpy alloc] init];
  _view          = [[SetupView alloc] initWithFrame:PANEL];
  _appearance    = _view.appearanceView;
  _view.delegate = _delegate;
  [_view layoutIfNeeded];
}

- (void)tap:(UIControl*)control {
  [control sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  [_view layoutIfNeeded];
}

- (void)turn:(UISwitch*)control on:(BOOL)on {
  control.on = on;
  [control sendActionsForControlEvents:UIControlEventValueChanged];
  [_view layoutIfNeeded];
}

- (void)propose:(const SetupValues&)proposal over:(const KeptSetup&)kept last:(const SetupValues&)last {
  const RoomSetup setup(kept, last, proposal);
  [_view showValues:setup.values() skips:setup.skips() choosesAStart:YES];
  [_view proposeStartWith:setup text:SetupText::ofASnapshot() start:@"Ready" back:@"Back"];
  [_view layoutIfNeeded];
}

- (void)proposeOverYours:(const SetupValues&)proposal {
  [self propose:proposal over:KeptSetup::none().with(SetupValues::ofInterim(), true) last:SetupValues()];
}

- (void)testOffersTheLooksAndTheSoundsOfTheRoomAsInterimHasThem {
  XCTAssertEqualObjects(_view.titleLabel.text, @"Setup");
  XCTAssertEqualObjects(_appearance.titleBarsSwitch.accessibilityLabel, @"Title bars");
  XCTAssertEqualObjects(_appearance.hardwareSoundSwitch.accessibilityLabel, @"Sound of the hardware");
  XCTAssertEqualObjects(_appearance.fansAndMotorsSwitch.accessibilityLabel, @"Fans and motors");
  XCTAssertEqualObjects(_appearance.roomButtonSwitch.accessibilityLabel, @"Room button");
  XCTAssertEqualObjects(_appearance.altos.chosen.name, @"Screen");
  XCTAssertEqualObjects(_appearance.background.chosen.name, @"Original");
  XCTAssertEqualObjects(_appearance.border.chosen.name, @"Black");
  XCTAssertTrue([_appearance values].areThoseOf(SetupValues::ofInterim()));
}

- (void)testShowsTheValuesItIsGivenWithoutTellingAChange {
  const SetupValues values = SetupValues::ofInterim().withSwitch(SetupSetting::TITLE_BARS, false).withSwitch(SetupSetting::HARDWARE_SOUND, false).with(SetupSetting::ALTOS, "whole").with(SetupSetting::BACKGROUND, "gray").with(SetupSetting::BORDER, "none");
  [_view showValues:values skips:NO choosesAStart:NO];
  XCTAssertTrue([_appearance values].areThoseOf(values));
  XCTAssertFalse(_view.skipSwitch.on);
  XCTAssertEqualObjects(_view.skipSwitch.accessibilityHint, @"This demo starts at once");
  XCTAssertFalse(_appearance.fansAndMotorsSwitch.enabled);
  XCTAssertEqual(_delegate.changes, 0);
}

- (void)testTellsEachChangeAndCountsTheFansOnlyWhileTheHardwareSounds {
  [self turn:_appearance.hardwareSoundSwitch on:NO];
  XCTAssertEqual(_delegate.changes, 1);
  XCTAssertFalse(_appearance.fansAndMotorsSwitch.enabled);
  [self turn:_view.skipSwitch on:NO];
  XCTAssertEqual(_delegate.changes, 2);
  [_appearance.altos chooseAt:1];
  XCTAssertEqual(_delegate.changes, 3);
  XCTAssertEqual([_appearance values].word(SetupSetting::ALTOS), "keyboard");
}

- (void)testOffersTheCableAndTheDevicesOnlyInAWiredRoom {
  const CGFloat height = [_appearance sizeThatFits:PANEL.size].height;
  XCTAssertTrue(_appearance.wiringSwitch.superview.hidden);
  _appearance.offersWiring = YES;
  XCTAssertFalse(_appearance.wiringSwitch.superview.hidden);
  XCTAssertGreaterThan([_appearance sizeThatFits:PANEL.size].height, height);
}

- (void)testKeepsTheBackgroundAndTheBorderFoldedUntilTheirTitleIsTapped {
  XCTAssertFalse(_appearance.altos.hidden);
  XCTAssertTrue(_appearance.background.hidden);
  XCTAssertTrue(_appearance.border.hidden);
  [self checkThatAllTheSettingsShow];
  [self tap:_appearance.backgroundAndBorderButton];
  XCTAssertFalse(_appearance.background.hidden);
  XCTAssertFalse(_appearance.border.hidden);
  [self checkThatAllTheSettingsShow];
  [self tap:_appearance.backgroundAndBorderButton];
  XCTAssertTrue(_appearance.background.hidden);
  [self checkThatAllTheSettingsShow];
}

- (void)checkThatAllTheSettingsShow {
  XCTAssertEqualWithAccuracy(CGRectGetHeight(_appearance.frame), [_appearance sizeThatFits:_appearance.bounds.size].height, PLACE_ACCURACY);
}

- (void)testIsDoneWhileTheRoomRunsWithNoWayBackNorBanner {
  XCTAssertEqualObjects(_view.goButton.accessibilityLabel, @"Done");
  XCTAssertTrue(_view.backButton.hidden);
  XCTAssertTrue(_view.bannerLabel.superview.hidden);
  XCTAssertEqualObjects(_view.originLabel.text, @"Yours");
  [self tap:_view.goButton];
  XCTAssertEqual(_delegate.starts, 1);
}

- (void)testStartsOrGoesBackFromTheStartItNames {
  [self propose:SetupValues() over:KeptSetup::none() last:SetupValues()];
  XCTAssertEqualObjects(_view.goButton.accessibilityLabel, @"START");
  XCTAssertEqualObjects(_view.backButton.accessibilityLabel, @"Back");
  XCTAssertEqualObjects(_view.startLabel.text, @"Ready");
  XCTAssertTrue(_view.skipSwitch.on);
  XCTAssertTrue(_view.bannerLabel.superview.hidden);
  [self tap:_view.goButton];
  [self tap:_view.backButton];
  XCTAssertEqual(_delegate.starts, 1);
  XCTAssertEqual(_delegate.returns, 1);
}

- (void)testSaysWhereTheValuesComeFromUntilOneIsTouched {
  [self propose:SetupValues().withSwitch(SetupSetting::TITLE_BARS, false) over:KeptSetup::none() last:SetupValues()];
  XCTAssertEqualObjects(_view.originLabel.text, @"As this snapshot proposes");
  XCTAssertFalse(_appearance.titleBarsSwitch.on);
  [self turn:_appearance.roomButtonSwitch on:NO];
  XCTAssertEqualObjects(_view.originLabel.text, @"Yours");
}

- (void)testTellsWhatIsNotYoursAndMarksEachWithTheBackgroundUnfolded {
  [self proposeOverYours:SetupValues().withSwitch(SetupSetting::TITLE_BARS, false).with(SetupSetting::BACKGROUND, "gray")];
  XCTAssertFalse(_view.bannerLabel.superview.hidden);
  XCTAssertEqualObjects(_view.bannerLabel.text, @"This snapshot comes with 2 settings that are not yours. Yours are kept unless you take them.");
  XCTAssertTrue(_appearance.titleBarsSwitch.on);
  XCTAssertTrue(_appearance.backgroundAndBorderButton.open);
  XCTAssertEqualObjects([self marksShown], ([NSSet setWithObjects:@"Snapshot: off", @"Snapshot: Gray", nil]));
  [_view showRunning];
  XCTAssertEqual([self marksShown].count, 0u);
  XCTAssertTrue(_view.bannerLabel.superview.hidden);
}

- (NSSet<NSString*>*)marksShown {
  NSMutableSet<NSString*>* marks = [NSMutableSet set];
  for (UIView* piece in _appearance.subviews) {
    if ([piece isKindOfClass:UILabel.class] && !piece.hidden) {
      [marks addObject:((UILabel*) piece).text];
    }
  }
  return marks;
}

- (void)testTakesWhatTheSnapshotProposesAndGivesYoursBack {
  [self proposeOverYours:SetupValues().withSwitch(SetupSetting::TITLE_BARS, false)];
  [self turn:_appearance.roomButtonSwitch on:NO];
  [self tap:_view.takeButton];
  XCTAssertFalse(_appearance.titleBarsSwitch.on);
  XCTAssertFalse(_appearance.roomButtonSwitch.on);
  XCTAssertEqualObjects(_view.takeButton.accessibilityLabel, @"Back to yours");
  XCTAssertEqualObjects(_view.originLabel.text, @"As this snapshot proposes");
  [self tap:_view.takeButton];
  XCTAssertTrue(_appearance.titleBarsSwitch.on);
  XCTAssertFalse(_appearance.roomButtonSwitch.on);
  XCTAssertEqualObjects(_view.takeButton.accessibilityLabel, @"Use the snapshot’s");
  XCTAssertEqual(_delegate.changes, 3);
}

- (void)testSaysThatASoundStaysOffAsInTheLastDemoThoughThisOneProposesIt {
  [self propose:SetupValues().withSwitch(SetupSetting::HARDWARE_SOUND, true) over:KeptSetup::none() last:SetupValues::ofInterim().withSwitch(SetupSetting::HARDWARE_SOUND, false)];
  XCTAssertFalse(_appearance.hardwareSoundSwitch.on);
  XCTAssertEqualObjects(_appearance.hardwareSoundSwitch.accessibilityHint, @"Off, as in your last demo. This one proposes it on.");
  [_view showRunning];
  XCTAssertEqualObjects(_appearance.hardwareSoundSwitch.accessibilityHint, @"The fans, the disks and the printers of each Alto");
}

- (void)testKeepsStartInSightOnALowPanelWhileTheSettingsScroll {
  _view.frame = CGRectMake(0, 0, 333, 390);
  [self proposeOverYours:SetupValues().withSwitch(SetupSetting::TITLE_BARS, false)];
  UIScrollView* scroll = (UIScrollView*) _view.bannerLabel.superview.superview;
  XCTAssertLessThanOrEqual(CGRectGetMaxY(_view.goButton.frame), CGRectGetMaxY(_view.bounds));
  XCTAssertLessThanOrEqual(CGRectGetMaxY(scroll.frame), CGRectGetMinY(_view.goButton.frame));
  XCTAssertGreaterThan(scroll.contentSize.height, CGRectGetHeight(scroll.bounds));
}

@end
