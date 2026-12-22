#import "HelpView.h"
#import "InfoView.h"
#import "MouseButtonsView.h"
#import "PrintTrayView.h"
#import "RightPanelView.h"
#import "TestRuns.hpp"

#import <XCTest/XCTest.h>

static const CGRect RIGHT_PANEL = { { 0, 0 }, { 176, 1000 } };

@interface RightPanelViewTests : XCTestCase
@end

@implementation RightPanelViewTests {
  InfoView*       _infoView;
  RightPanelView* _view;
}

- (void)setUp {
  _infoView   = [[InfoView alloc] initWithRun:TestRuns::blank()];
  _view       = [[RightPanelView alloc] initWithInfoView:_infoView];
  _view.frame = RIGHT_PANEL;
  [_view layoutIfNeeded];
}

- (void)testShowsTheRunsButtonInAStripAcrossTheTop {
  XCTAssertEqualObjects([_view.runsButton titleForState:UIControlStateNormal], @"Runs");
  XCTAssertTrue([_view.subviews containsObject:_view.runsButton]);
  XCTAssertTrue(CGRectEqualToRect(_view.runsButton.frame, CGRectMake(8, 8, 160, 44)), @"%@", NSStringFromCGRect(_view.runsButton.frame));
}

- (void)testLeavesTheMouseButtonsToTheKeyboardPanel {
  XCTAssertNil([self mouseButtons]);
}

- (void)testShowsTheInfoOfTheRunUnderTheRunsButtonDownToTheBottom {
  XCTAssertEqual(_infoView.superview, _view);
  XCTAssertTrue(CGRectEqualToRect(_infoView.frame, CGRectMake(8, 60, 160, 932)), @"%@", NSStringFromCGRect(_infoView.frame));
}

- (void)testGivesThePrinterOfARunThatPrintsOnTheDoverAStripAtTheBottomAndTheInfoTheRoomAboveIt {
  PrintTrayView*  printer = [[PrintTrayView alloc] initWithPDFName:@"spruce-print.pdf"];
  RightPanelView* panel   = [[RightPanelView alloc] initWithInfoView:_infoView printTrayView:printer];
  panel.frame             = RIGHT_PANEL;
  [panel layoutIfNeeded];
  XCTAssertEqual(printer.superview, panel);
  XCTAssertTrue(CGRectEqualToRect(printer.frame, CGRectMake(8, 792, 160, 200)), @"%@", NSStringFromCGRect(printer.frame));
  XCTAssertTrue(CGRectEqualToRect(_infoView.frame, CGRectMake(8, 60, 160, 724)), @"%@", NSStringFromCGRect(_infoView.frame));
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

- (void)testOffersTheOverviewButtonOfARoomUnderTheRunsButtonAndTheInfoUnderBoth {
  [_view offerOverview];
  [_view layoutIfNeeded];
  XCTAssertFalse(_view.overviewButton.hidden);
  XCTAssertEqualObjects([_view.overviewButton titleForState:UIControlStateNormal], @"Overview");
  XCTAssertTrue(CGRectEqualToRect(_view.overviewButton.frame, CGRectMake(8, 60, 160, 44)), @"%@", NSStringFromCGRect(_view.overviewButton.frame));
  XCTAssertTrue(CGRectEqualToRect(_infoView.frame, CGRectMake(8, 112, 160, 880)), @"%@", NSStringFromCGRect(_infoView.frame));
}

- (void)testShowsTheInfoOfTheAltoTheRoomFocuses {
  InfoView* other = [[InfoView alloc] initWithRun:TestRuns::blank()];
  [_view showInfoView:other printTrayView:nil];
  [_view layoutIfNeeded];
  XCTAssertNil(_infoView.superview);
  XCTAssertEqual(other.superview, _view);
  XCTAssertEqual(CGColorGetAlpha(other.backgroundColor.CGColor), 0);
  XCTAssertTrue(CGRectEqualToRect(other.frame, CGRectMake(8, 60, 160, 932)), @"%@", NSStringFromCGRect(other.frame));
}

- (void)testShowsThePrinterOfTheAltoTheRoomFocusesUnderItsInfo {
  PrintTrayView* printer = [[PrintTrayView alloc] initWithPDFName:@"spruce-print.pdf"];
  [_view showInfoView:_infoView printTrayView:printer];
  [_view layoutIfNeeded];
  XCTAssertEqual(printer.superview, _view);
  XCTAssertTrue(CGRectEqualToRect(printer.frame, CGRectMake(8, 792, 160, 200)), @"%@", NSStringFromCGRect(printer.frame));
  XCTAssertTrue(CGRectEqualToRect(_infoView.frame, CGRectMake(8, 60, 160, 724)), @"%@", NSStringFromCGRect(_infoView.frame));
}

- (void)testTakesThePrinterAwayWhenTheRoomFocusesAnAltoWithoutOne {
  PrintTrayView* printer = [[PrintTrayView alloc] initWithPDFName:@"spruce-print.pdf"];
  [_view showInfoView:_infoView printTrayView:printer];
  [_view showInfoView:_infoView printTrayView:nil];
  [_view layoutIfNeeded];
  XCTAssertNil(printer.superview);
  XCTAssertTrue(CGRectEqualToRect(_infoView.frame, CGRectMake(8, 60, 160, 932)), @"%@", NSStringFromCGRect(_infoView.frame));
}

- (HelpView*)shownHelp {
  HelpView* help = [[HelpView alloc] initWithPage:"<p>Help</p>" folder:"/"];
  [_view showHelpView:help];
  [_view layoutIfNeeded];
  return help;
}

- (void)testShowsNoTitlesWithoutAHelp {
  XCTAssertTrue(_view.infoTitle.hidden);
  XCTAssertTrue(_view.helpTitle.hidden);
}

- (void)testShowsTheHelpUnderTheInfoEachUnderItsTitle {
  HelpView* help = [self shownHelp];
  XCTAssertEqual(help.superview, _view);
  XCTAssertEqualObjects([_view.infoTitle titleForState:UIControlStateNormal], @"▼ Info");
  XCTAssertEqualObjects([_view.helpTitle titleForState:UIControlStateNormal], @"▼ Help");
  XCTAssertEqual(CGRectGetMinY(_view.infoTitle.frame), 60);
  XCTAssertEqual(CGRectGetMinY(_infoView.frame), CGRectGetMaxY(_view.infoTitle.frame));
  XCTAssertEqual(CGRectGetMinY(_view.helpTitle.frame), CGRectGetMaxY(_infoView.frame));
  XCTAssertEqual(CGRectGetMinY(help.frame), CGRectGetMaxY(_view.helpTitle.frame));
  XCTAssertEqualWithAccuracy(CGRectGetMaxY(help.frame), 992, 0.01);
}

- (void)testFoldsTheInfoAndGivesItsRoomToTheHelp {
  HelpView* help = [self shownHelp];
  [_view.infoTitle sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  [_view layoutIfNeeded];
  XCTAssertTrue(_infoView.hidden);
  XCTAssertEqualObjects([_view.infoTitle titleForState:UIControlStateNormal], @"▶ Info");
  XCTAssertEqual(CGRectGetMinY(help.frame), 148);
  [_view foldOrUnfoldInfo];
  XCTAssertFalse(_infoView.hidden);
}

- (void)testFoldsTheHelpAndKeepsTheInfoFoldedOrNotAsTheFocusMoves {
  HelpView* help = [self shownHelp];
  [_view.helpTitle sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertTrue(help.hidden);
  [_view foldOrUnfoldInfo];
  InfoView* other = [[InfoView alloc] initWithRun:TestRuns::blank()];
  [_view showInfoView:other printTrayView:nil];
  XCTAssertTrue(other.hidden);
}

@end
