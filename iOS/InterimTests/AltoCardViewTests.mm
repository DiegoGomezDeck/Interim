#import "AltoCardView.h"
#import "DrivesView.h"
#import "HelpView.h"
#import "InfoView.h"
#import "PanelPartView.h"
#import "PrintTrayView.h"
#import "TestRuns.hpp"
#import "ThisAltoView.h"
#import "TileButton.h"

#import <XCTest/XCTest.h>

#include "RunJSON.hpp"
#include "session/Speed.hpp"

static const CGRect CARD        = { { 0, 0 }, { 393, 900 } };
static const CGSize ALTO_SCREEN = { 606, 808 };

@interface AltoCardRecorder : NSObject <AltoCardViewDelegate>

@property(nonatomic, readonly) NSNumber* power;
@property(nonatomic, readonly) NSInteger closes;
@property(nonatomic, readonly) NSInteger enlarged;
@property(nonatomic, readonly) NSInteger reduced;
@property(nonatomic, readonly) NSInteger halts;
@property(nonatomic, readonly) NSInteger sizes;

@end

@implementation AltoCardRecorder

- (void)altoCard:(AltoCardView*)card didAskForPower:(BOOL)on {
  _power = @(on);
}

- (void)altoCardDidAskToClose:(AltoCardView*)card {
  _closes++;
}

- (void)altoCardDidAskToEnlarge:(AltoCardView*)card {
  _enlarged++;
}

- (void)altoCardDidAskToReduce:(AltoCardView*)card {
  _reduced++;
}

- (void)altoCardDidShowHalt:(AltoCardView*)card {
  _halts++;
}

- (void)altoCardDidChangeSize:(AltoCardView*)card {
  _sizes++;
}

@end

@interface AltoCardViewTests : XCTestCase
@end

@implementation AltoCardViewTests {
  AltoCardView*     _card;
  AltoCardRecorder* _recorder;
}

- (void)setUp {
  _recorder      = [[AltoCardRecorder alloc] init];
  _card          = [[AltoCardView alloc] initWithLabel:@"101 Alto II XM" run:TestRuns::blank() alone:NO];
  _card.delegate = _recorder;
  _card.frame    = CARD;
  [_card layoutIfNeeded];
}

- (HelpView*)page {
  return [[HelpView alloc] initWithPage:"<p>Type</p>" folder:"/"];
}

- (void)tapTheTitleOf:(PanelPartView*)part {
  [part.titleButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  [_card layoutIfNeeded];
}

- (void)testShowsTheLabelAndTheStatusOfItsAlto {
  XCTAssertEqualObjects(_card.nameLabel.text, @"101 Alto II XM");
  XCTAssertEqualObjects(_card.statusLabel.text, @"Running");
  XCTAssertEqualObjects(_card.activityPart.detailLabel.text, @"Running");
}

- (void)testShowsTheSpeedOfTheAltoAndWarnsWhenItIsBelowRealTime {
  [_card showSpeed:Speed(5880000, 1000, 60, 600)];
  XCTAssertEqualObjects(_card.statusLabel.text, @"5.9 Mcycles/s · 1.00× real time · 10.0 ms/frame");
  UIColor* inTime = _card.statusLabel.textColor;
  [_card showSpeed:Speed(2940000, 1000, 60, 600)];
  XCTAssertNotEqualObjects(_card.statusLabel.textColor, inTime);
}

- (void)testKeepsShowingWhereTheAltoHaltedWhenItsSpeedComesAfter {
  [_card showHalt:"the microcode jumped to 0" atCycle:1234];
  [_card showSpeed:Speed(0, 1000, 60, 600)];
  XCTAssertEqualObjects(_card.statusLabel.text, @"Halted at cycle 1234: the microcode jumped to 0");
  XCTAssertEqualObjects(_card.activityPart.detailLabel.text, @"Halted");
}

- (void)testShowsTheMachineUnfoldedAndAfterTheDescriptionForTheOnlyAltoOfARoomAndForOneOfSeveral {
  const Run     pinball = RunJSON::read("pinball.json", R"json({"drive0": null, "description": "Bounce the ball.", "help": "Type Pinball."})json");
  AltoCardView* alone   = [[AltoCardView alloc] initWithLabel:@"102" run:pinball alone:YES];
  XCTAssertFalse(alone.altoPart.folded);
  XCTAssertFalse(_card.altoPart.folded);
  XCTAssertTrue([alone.infoView.textView.text hasPrefix:@"Bounce the ball."], @"%@", alone.infoView.textView.text);
  XCTAssertFalse([alone.infoView.textView.text containsString:@"Type Pinball."], @"%@", alone.infoView.textView.text);
  XCTAssertEqualObjects(_card.drivesView.packLabels.firstObject.text, @"none");
}

- (void)testShowsNoTurnNorCommandsUntilItIsGivenThem {
  XCTAssertTrue(_card.turnPart.hidden);
  XCTAssertTrue(_card.moreCommandsPart.hidden);
}

- (void)testShowsTheStepsOfItsTurnAboveItsActivity {
  HelpView* steps = [self page];
  [_card showTurn:@"Turn 3 of 8" steps:steps];
  [_card layoutIfNeeded];
  XCTAssertTrue([_card showsTurn:@"Turn 3 of 8"]);
  XCTAssertFalse([_card showsTurn:@"Turn 4 of 8"]);
  XCTAssertEqualObjects(_card.turnPart.titleButton.accessibilityLabel, @"Turn 3 of 8");
  XCTAssertEqual(steps.superview, _card.turnPart);
  XCTAssertFalse(steps.scrolls);
  XCTAssertLessThan(CGRectGetMaxY(_card.turnPart.frame), CGRectGetMinY(_card.activityPart.frame));
}

- (void)testShowsItsMoreCommandsUnderItsTurn {
  [_card showTurn:@"Turn 3 of 8" steps:[self page]];
  [_card showMoreCommands:[self page]];
  [_card layoutIfNeeded];
  XCTAssertFalse(_card.moreCommandsPart.hidden);
  XCTAssertLessThan(CGRectGetMaxY(_card.turnPart.frame), CGRectGetMinY(_card.moreCommandsPart.frame));
  XCTAssertLessThan(CGRectGetMaxY(_card.moreCommandsPart.frame), CGRectGetMinY(_card.activityPart.frame));
}

- (void)testGrowsWithTheStepsOnceTheirPageTellsItsHeight {
  const CGSize room  = CGSizeMake(393, 2000);
  HelpView*    steps = [self page];
  [_card showTurn:@"Turn 3 of 8" steps:steps];
  const CGFloat   before = [_card sizeThatFits:room].height;
  const NSInteger sizes  = _recorder.sizes;
  [steps takeHeight:@240];
  XCTAssertEqual([_card sizeThatFits:room].height, before + 240);
  XCTAssertEqual(_recorder.sizes, sizes + 1);
}

- (void)testTakesLessRoomWithAPartFoldedAndSaysSo {
  const CGSize  room   = CGSizeMake(393, 2000);
  const CGFloat before = [_card sizeThatFits:room].height;
  [self tapTheTitleOf:_card.activityPart];
  XCTAssertLessThan([_card sizeThatFits:room].height, before);
  XCTAssertEqual(_recorder.sizes, 1);
}

- (void)testShowsThePrintedSheetsOfAnAltoWithAPrinterUnderItsActivityWithTheirCount {
  AltoCardView* printing = [[AltoCardView alloc] initWithLabel:@"102" run:TestRuns::printing() alone:YES];
  printing.frame         = CARD;
  [printing layoutIfNeeded];
  XCTAssertEqual(printing.sheetsPart.body, printing.printTrayView);
  XCTAssertEqualObjects(printing.sheetsPart.detailLabel.text, @"No sheets yet");
  XCTAssertLessThan(CGRectGetMaxY(printing.activityPart.frame), CGRectGetMinY(printing.sheetsPart.frame));
}

- (void)testHasNoPrintedSheetsForAnAltoWithoutAPrinter {
  XCTAssertNil(_card.printTrayView);
  XCTAssertTrue(_card.sheetsPart.hidden);
}

- (void)testSharesTheScreenOfItsAltoPointForPointAsAPNGNamedAfterItsRun {
  AltoCardView* card = [[AltoCardView alloc] initWithLabel:@"102" run:TestRuns::printing() alone:NO];
  UIGraphicsImageRendererFormat* format = [UIGraphicsImageRendererFormat defaultFormat];
  format.scale = 1;
  UIImage* screen = [[[UIGraphicsImageRenderer alloc] initWithSize:ALTO_SCREEN format:format] imageWithActions:^(UIGraphicsImageRendererContext* context) {
    [context fillRect:CGRectMake(0, 0, ALTO_SCREEN.width, ALTO_SCREEN.height)];
  }];
  card.screenProvider = ^UIImage* {
    return screen;
  };
  XCTAssertEqualObjects(card.screenshotButton.tileTitle, @"Screenshot");
  NSURL* file = card.screenshotFile;
  XCTAssertEqualObjects(file.lastPathComponent, @"spruce-print.png");
  const CGImageRef saved = [UIImage imageWithContentsOfFile:file.path].CGImage;
  XCTAssertEqual(CGImageGetWidth(saved), (size_t) ALTO_SCREEN.width);
  XCTAssertEqual(CGImageGetHeight(saved), (size_t) ALTO_SCREEN.height);
}

- (void)testHasNoScreenshotBeforeTheFirstFrameOfItsAlto {
  _card.screenProvider = ^UIImage* {
    return nil;
  };
  XCTAssertNil(_card.screenshotFile);
}

- (void)testKeepsTheButtonThatClosesItLightOnItsDarkGroundInTheLightAppearanceToo {
  XCTAssertEqual(_card.closeButton.buttonType, UIButtonTypeClose);
  XCTAssertEqual(_card.closeButton.overrideUserInterfaceStyle, UIUserInterfaceStyleDark);
}

- (void)testPutsTheNameBesideTheButtonThatClosesTheCardAndTheScreenshotAndThePowerUnderThem {
  XCTAssertGreaterThanOrEqual(CGRectGetMinX(_card.nameLabel.frame), CGRectGetMaxX(_card.closeButton.frame));
  XCTAssertGreaterThanOrEqual(CGRectGetMinY(_card.screenshotButton.frame), CGRectGetMaxY(_card.closeButton.frame));
  XCTAssertGreaterThan(CGRectGetMinX(_card.powerButton.frame), CGRectGetMaxX(_card.screenshotButton.frame));
}

- (void)testMakesRoomForTheWholeReasonOfAHalt {
  const CGFloat before = CGRectGetHeight(_card.statusLabel.frame);
  [_card showHalt:"the microcode jumped to 0 and then went on to somewhere no Alto has ever been before" atCycle:1234];
  [_card layoutIfNeeded];
  XCTAssertGreaterThan(CGRectGetHeight(_card.statusLabel.frame), before);
  XCTAssertGreaterThanOrEqual(CGRectGetMinY(_card.screenshotButton.frame), CGRectGetMaxY(_card.statusLabel.frame));
}

- (void)testAsksToPowerItsAltoOffAndOnceItIsOffOnAgain {
  XCTAssertEqualObjects(_card.powerButton.tileTitle, @"Power off");
  XCTAssertEqualObjects(_card.powerButton.accessibilityLabel, @"Power off, 101 Alto II XM");
  [_card.powerButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertEqualObjects(_recorder.power, @NO);
  [_card showPower:NO];
  XCTAssertEqualObjects(_card.powerButton.tileTitle, @"Power on");
  [_card.powerButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertEqualObjects(_recorder.power, @YES);
}

- (void)testSaysThatItsAltoIsOffAndRunningOnceOnAgainThoughItHadHalted {
  [_card showHalt:"the microcode jumped to 0" atCycle:1234];
  [_card showPower:NO];
  XCTAssertEqualObjects(_card.statusLabel.text, @"Off");
  [_card showPower:YES];
  XCTAssertEqualObjects(_card.statusLabel.text, @"Running");
}

- (void)testHasNoPowerButtonForAnAltoWhosePowerIsAuto {
  AltoCardView* automatic = [[AltoCardView alloc] initWithLabel:@"103" run:TestRuns::powered(Run::AUTO) alone:NO];
  XCTAssertTrue(automatic.powerButton.hidden);
}

- (void)testAsksForItsAltoLargerOrSmallerWithTheTilesThatDoSomethingNow {
  XCTAssertEqualObjects(_card.enlargeButton.tileTitle, @"Larger");
  XCTAssertEqualObjects(_card.reduceButton.tileTitle, @"Smaller");
  XCTAssertTrue(_card.reduceButton.hidden);
  [_card offerLarger:YES smaller:YES largest:YES alone:NO];
  XCTAssertFalse(_card.reduceButton.hidden);
  XCTAssertEqualObjects(_card.enlargeButton.accessibilityLabel, @"Show only this Alto");
  [_card.enlargeButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  [_card.reduceButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertEqual(_recorder.enlarged, 1);
  XCTAssertEqual(_recorder.reduced, 1);
  [_card offerLarger:NO smaller:YES largest:YES alone:YES];
  XCTAssertTrue(_card.enlargeButton.hidden);
}

- (void)testNamesTheSnapshotThatItsAltoStartedFrom {
  [_card nameTheSnapshot:@""];
  XCTAssertFalse([_card.infoView.textView.text containsString:@"Snapshot"]);
  [_card nameTheSnapshot:@"Factorial of 3"];
  XCTAssertTrue([_card.infoView.textView.text containsString:@"Snapshot\tFactorial of 3"]);
  XCTAssertEqual(((ThisAltoView*) _card.altoPart.body).infoView, _card.infoView);
}

- (void)testShowsTheDrivesOfItsAltoUnderItsDescription {
  XCTAssertEqual(_card.drivesView.superview, _card.altoPart.body);
  XCTAssertEqual(CGRectGetMinY(_card.drivesView.frame), CGRectGetMaxY(_card.infoView.frame));
  XCTAssertEqual(CGRectGetMaxY(_card.drivesView.frame), _card.altoPart.body.bounds.size.height);
}

- (void)testAsksToClose {
  [_card.closeButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertEqual(_recorder.closes, 1);
}

- (void)testTellsThatItsAltoHalted {
  [_card showHalt:"the microcode jumped to 0" atCycle:1234];
  XCTAssertEqual(_recorder.halts, 1);
}

- (void)testIsAsHighAsWhatItShowsAndNoHigherThanThePage {
  XCTAssertLessThan([_card sizeThatFits:CGSizeMake(393, 2000)].height, 2000);
  XCTAssertEqual([_card sizeThatFits:CGSizeMake(393, 220)].height, 220);
}

- (void)testIsHigherWithAPrinter {
  AltoCardView* plain    = [[AltoCardView alloc] initWithLabel:@"102" run:TestRuns::blank() alone:NO];
  AltoCardView* printing = [[AltoCardView alloc] initWithLabel:@"102" run:TestRuns::printing() alone:NO];
  const CGSize  room     = CGSizeMake(393, 2000);
  XCTAssertGreaterThan([printing sizeThatFits:room].height, [plain sizeThatFits:room].height);
}

- (void)testLetsTheRoomShowThrough {
  XCTAssertLessThan(CGColorGetAlpha(_card.backgroundColor.CGColor), 1);
}

@end
