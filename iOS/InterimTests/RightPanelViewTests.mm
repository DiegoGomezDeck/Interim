#import "HelpView.h"
#import "InfoView.h"
#import "LookChoice.h"
#import "LookChoiceButton.h"
#import "MouseButtonsView.h"
#import "RightPanelView.h"
#import "TestRuns.hpp"

#import <XCTest/XCTest.h>

static const CGRect  RIGHT_PANEL    = { { 0, 0 }, { 176, 1000 } };
static const CGFloat PLACE_ACCURACY = 0.01;

@interface RightPanelViewTests : XCTestCase
@end

@implementation RightPanelViewTests {
  InfoView*       _infoView;
  RightPanelView* _view;
  HelpView*       _usingInterim;
}

- (void)setUp {
  _infoView   = [[InfoView alloc] initWithRun:TestRuns::blank()];
  _view       = [[RightPanelView alloc] initWithInfoView:_infoView];
  _view.frame = RIGHT_PANEL;
  [_view layoutIfNeeded];
}

- (void)testShowsTheButtonThatClosesThePanelAtItsTopLeft {
  XCTAssertEqual(_view.closeButton.buttonType, UIButtonTypeClose);
  XCTAssertEqual(_view.closeButton.overrideUserInterfaceStyle, UIUserInterfaceStyleDark);
  XCTAssertEqual(_view.closeButton.superview, _view);
  XCTAssertTrue(CGRectEqualToRect(_view.closeButton.frame, CGRectMake(8, 8, 44, 44)), @"%@", NSStringFromCGRect(_view.closeButton.frame));
}

- (void)testShowsTheLobbyAndSaveButtonsSideBySideInTheRestOfItsStrip {
  XCTAssertEqualObjects([_view.lobbyButton titleForState:UIControlStateNormal], @"Lobby");
  XCTAssertTrue([_view.subviews containsObject:_view.lobbyButton]);
  XCTAssertTrue(CGRectEqualToRect(_view.lobbyButton.frame, CGRectMake(60, 8, 50, 44)), @"%@", NSStringFromCGRect(_view.lobbyButton.frame));
  XCTAssertEqualObjects([_view.saveButton titleForState:UIControlStateNormal], @"Save");
  XCTAssertEqualObjects(_view.saveButton.accessibilityLabel, @"Save a snapshot");
  XCTAssertTrue([_view.subviews containsObject:_view.saveButton]);
  XCTAssertTrue(CGRectEqualToRect(_view.saveButton.frame, CGRectMake(118, 8, 50, 44)), @"%@", NSStringFromCGRect(_view.saveButton.frame));
}

- (void)testLeavesTheMouseButtonsToTheKeyboardPanel {
  XCTAssertNil([self mouseButtons]);
}

- (void)testOffersACheckedBoxForTheTitleBarsUnderTheLobbyButton {
  UIButton* titleBars = _view.titleBarsButton;
  XCTAssertTrue([_view.subviews containsObject:titleBars]);
  XCTAssertEqualObjects([titleBars titleForState:UIControlStateNormal], @"Title bars");
  XCTAssertTrue(titleBars.selected);
  XCTAssertEqualObjects([titleBars imageForState:UIControlStateSelected], [UIImage systemImageNamed:@"checkmark.square"]);
  XCTAssertEqualObjects([titleBars imageForState:UIControlStateNormal], [UIImage systemImageNamed:@"square"]);
  XCTAssertTrue(CGRectEqualToRect(titleBars.frame, CGRectMake(8, 60, 160, 44)), @"%@", NSStringFromCGRect(titleBars.frame));
}

- (void)testOffersTheChoicesOfTheBackgroundAndOfTheBorderSideBySideUnderTheTitleBarsBox {
  XCTAssertTrue([_view.subviews containsObject:_view.backgroundButton]);
  XCTAssertTrue([_view.subviews containsObject:_view.borderButton]);
  XCTAssertEqualObjects(_view.backgroundButton.chosen.name, @"Room's");
  XCTAssertEqualObjects(_view.borderButton.chosen.name, @"Black");
  XCTAssertTrue(CGRectEqualToRect(_view.backgroundButton.frame, CGRectMake(8, 112, 76, 44)), @"%@", NSStringFromCGRect(_view.backgroundButton.frame));
  XCTAssertTrue(CGRectEqualToRect(_view.borderButton.frame, CGRectMake(92, 112, 76, 44)), @"%@", NSStringFromCGRect(_view.borderButton.frame));
}

- (void)testShowsTheInfoOfTheRunUnderTheChoicesDownToTheBottom {
  XCTAssertEqual(_infoView.superview, _view);
  XCTAssertTrue(CGRectEqualToRect(_infoView.frame, CGRectMake(8, 164, 160, 828)), @"%@", NSStringFromCGRect(_infoView.frame));
}

- (void)testLetsThePanelShowThroughTheInfoOfTheRun {
  XCTAssertEqual(CGColorGetAlpha(_infoView.backgroundColor.CGColor), 0);
}

- (UIView*)mouseButtons {
  for (UIView* view in _view.subviews) {
    if ([view isKindOfClass:MouseButtonsView.class]) {
      return view;
    }
  }
  return nil;
}

- (void)testOffersNoOverviewButtonToARun {
  XCTAssertTrue(_view.overviewButton.hidden);
}

- (void)testOffersNoStoryToADemoWithoutAnEntryInTheEncyclopedia {
  XCTAssertTrue(_view.storyButton.hidden);
}

- (void)testOffersTheStoryOfADemoUnderTheLobbyButtonAndUnderTheOverviewButtonOfARoom {
  [_view offerStory];
  [_view layoutIfNeeded];
  XCTAssertFalse(_view.storyButton.hidden);
  XCTAssertEqualObjects([_view.storyButton titleForState:UIControlStateNormal], @"Its story");
  XCTAssertTrue(CGRectEqualToRect(_view.storyButton.frame, CGRectMake(8, 60, 160, 44)), @"%@", NSStringFromCGRect(_view.storyButton.frame));
  XCTAssertTrue(CGRectEqualToRect(_view.titleBarsButton.frame, CGRectMake(8, 112, 160, 44)), @"%@", NSStringFromCGRect(_view.titleBarsButton.frame));
  [_view offerOverview];
  [_view layoutIfNeeded];
  XCTAssertTrue(CGRectEqualToRect(_view.overviewButton.frame, CGRectMake(8, 60, 160, 44)), @"%@", NSStringFromCGRect(_view.overviewButton.frame));
  XCTAssertTrue(CGRectEqualToRect(_view.storyButton.frame, CGRectMake(8, 112, 160, 44)), @"%@", NSStringFromCGRect(_view.storyButton.frame));
}

- (void)testOffersTheOverviewButtonOfARoomUnderTheLobbyButtonAndTheRestUnderBoth {
  [_view offerOverview];
  [_view layoutIfNeeded];
  XCTAssertFalse(_view.overviewButton.hidden);
  XCTAssertEqualObjects([_view.overviewButton titleForState:UIControlStateNormal], @"Overview");
  XCTAssertTrue(CGRectEqualToRect(_view.overviewButton.frame, CGRectMake(8, 60, 160, 44)), @"%@", NSStringFromCGRect(_view.overviewButton.frame));
  XCTAssertTrue(CGRectEqualToRect(_view.titleBarsButton.frame, CGRectMake(8, 112, 160, 44)), @"%@", NSStringFromCGRect(_view.titleBarsButton.frame));
  XCTAssertTrue(CGRectEqualToRect(_infoView.frame, CGRectMake(8, 216, 160, 776)), @"%@", NSStringFromCGRect(_infoView.frame));
}

- (HelpView*)shownHelp {
  HelpView* help = [[HelpView alloc] initWithPage:"<p>Help</p>" folder:"/"];
  _usingInterim  = [[HelpView alloc] initWithPage:"<p>Using Interim</p>" folder:"/"];
  [_view showHelpView:help usingInterimView:_usingInterim];
  [_view layoutIfNeeded];
  return help;
}

- (void)testShowsNoTitlesWithoutAHelp {
  XCTAssertTrue(_view.infoTitle.hidden);
  XCTAssertTrue(_view.helpTitle.hidden);
  XCTAssertTrue(_view.usingInterimTitle.hidden);
}

- (void)testShowsTheHelpUnderTheInfoEachUnderItsTitle {
  HelpView* help = [self shownHelp];
  XCTAssertEqual(help.superview, _view);
  XCTAssertEqualObjects([_view.infoTitle titleForState:UIControlStateNormal], @"▼ Info");
  XCTAssertEqualObjects([_view.helpTitle titleForState:UIControlStateNormal], @"▼ Help");
  XCTAssertEqual(CGRectGetMinY(_view.infoTitle.frame), 164);
  XCTAssertEqualWithAccuracy(CGRectGetMinY(_infoView.frame), CGRectGetMaxY(_view.infoTitle.frame), PLACE_ACCURACY);
  XCTAssertEqualWithAccuracy(CGRectGetMinY(_view.helpTitle.frame), CGRectGetMaxY(_infoView.frame), PLACE_ACCURACY);
  XCTAssertEqualWithAccuracy(CGRectGetMinY(help.frame), CGRectGetMaxY(_view.helpTitle.frame), PLACE_ACCURACY);
  XCTAssertEqualWithAccuracy(CGRectGetMaxY(help.frame), CGRectGetMinY(_view.usingInterimTitle.frame), PLACE_ACCURACY);
}

- (void)testShowsTheTitleOfTheGeneralHelpFoldedAtTheBottom {
  [self shownHelp];
  XCTAssertEqual(_usingInterim.superview, _view);
  XCTAssertTrue(_usingInterim.hidden);
  XCTAssertEqualObjects([_view.usingInterimTitle titleForState:UIControlStateNormal], @"▶ Using Interim");
  XCTAssertEqualWithAccuracy(CGRectGetMaxY(_view.usingInterimTitle.frame), 992, PLACE_ACCURACY);
}

- (void)testUnfoldsTheGeneralHelpInThePlaceOfTheHelpAndBack {
  HelpView* help = [self shownHelp];
  [_view.usingInterimTitle sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  [_view layoutIfNeeded];
  XCTAssertTrue(help.hidden);
  XCTAssertFalse(_usingInterim.hidden);
  XCTAssertEqualObjects([_view.usingInterimTitle titleForState:UIControlStateNormal], @"▼ Using Interim");
  XCTAssertEqualWithAccuracy(CGRectGetMaxY(_usingInterim.frame), 992, PLACE_ACCURACY);
  [_view.helpTitle sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertFalse(help.hidden);
  XCTAssertTrue(_usingInterim.hidden);
}

- (void)testFoldsTheInfoAndGivesItsRoomToTheHelp {
  HelpView* help = [self shownHelp];
  [_view.infoTitle sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  [_view layoutIfNeeded];
  XCTAssertTrue(_infoView.hidden);
  XCTAssertEqualObjects([_view.infoTitle titleForState:UIControlStateNormal], @"▶ Info");
  XCTAssertEqual(CGRectGetMinY(help.frame), 252);
  [_view foldOrUnfoldInfo];
  XCTAssertFalse(_infoView.hidden);
}

- (void)testFoldsTheHelpAndTheInfo {
  HelpView* help = [self shownHelp];
  [_view.helpTitle sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertTrue(help.hidden);
  [_view foldOrUnfoldInfo];
  XCTAssertTrue(_infoView.hidden);
}

@end
