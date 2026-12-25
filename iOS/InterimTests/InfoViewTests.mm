#import "InfoView.h"

#import <XCTest/XCTest.h>

#include "Background.hpp"
#include "Run.hpp"
#include "panels/InfoLine.hpp"
#include "panels/MarkedRun.hpp"
#include "session/Speed.hpp"

static const CGRect  INFO_AREA      = { { 0, 0 }, { 300, 600 } };
static const CGFloat WIDTH_ACCURACY = 0.01;

static std::vector<InfoLine> activityLines() {
  return {
    InfoLine(InfoStyle::HEADING, { MarkedRun("Hardware activity, per frame", false) }),
    InfoLine(InfoStyle::TEXT, { MarkedRun("Running", false) }),
    InfoLine(InfoStyle::TEXT, { MarkedRun("DP0: no pack", false) })
  };
}

static std::vector<InfoLine> driveLines(bool reading) {
  return {
    InfoLine(InfoStyle::TEXT, { MarkedRun("DP0 ", false), MarkedRun::lamp("read", reading), MarkedRun(": no pack", false) })
  };
}

static Run pinballRun() {
  return Run("pinball.json", "Pinball", "Bounce the ball off the bumpers. Type `Bravo` and RETURN.", "", "", "Alto II XM", "1K", 042, "none", "contralto2/Disks/games.dsk", "", false, false, "", false, {}, {}, {}, Background::none(), Run::AUTO_AND_BUTTON);
}

@interface HaltCounter : NSObject <InfoViewDelegate>

@property(nonatomic) int halts;

@end

@implementation HaltCounter

- (void)infoViewDidShowHalt:(InfoView*)infoView {
  self.halts++;
}

@end

@interface InfoViewTests : XCTestCase
@end

@implementation InfoViewTests {
  InfoView* _view;
}

- (void)setUp {
  _view       = [[InfoView alloc] initWithRun:pinballRun()];
  _view.frame = INFO_AREA;
  [_view layoutIfNeeded];
}

- (void)testShowsTheNameOfTheRunFirstAndThenItsDescription {
  XCTAssertTrue([_view.textView.text hasPrefix:@"Pinball\nBounce the ball off the bumpers. Type Bravo and RETURN.\n"], @"%@", _view.textView.text);
}

- (void)testSaysWhereThePacksAndThePROMsOfTheRunComeFrom {
  XCTAssertTrue([_view.textView.text containsString:@"\nWHERE ITS PACKS AND PROMS COME FROM\ngames.dsk: ContrAlto 2. The disk image, as it is there.\nPROMs of the Alto II XM: ContrAlto 2. "], @"%@", _view.textView.text);
}

- (void)testShowsNoStatusOnceItLeavesItOut {
  [_view leaveOutTheStatus];
  [_view layoutIfNeeded];
  XCTAssertTrue(_view.statusLabel.hidden);
  XCTAssertLessThan(CGRectGetMinY(_view.textView.frame), CGRectGetHeight(_view.statusLabel.frame));
}

- (void)testAsksForTheHeightItsStatusActivityAndTextTakeAtAWidth {
  const CGFloat text = [_view sizeThatFits:INFO_AREA.size].height;
  XCTAssertGreaterThan(text, CGRectGetHeight(_view.statusLabel.frame));
  [_view showActivity:activityLines()];
  XCTAssertGreaterThan([_view sizeThatFits:INFO_AREA.size].height, text);
  XCTAssertEqual([_view sizeThatFits:INFO_AREA.size].width, INFO_AREA.size.width);
}

- (void)testShowsTheLinesItIsGiven {
  InfoView* view = [[InfoView alloc] initWithLines:{ InfoLine(InfoStyle::NAME, { MarkedRun("Two stations", false) }), InfoLine(InfoStyle::NAME, { MarkedRun("101 Alto II XM", false) }) }];
  XCTAssertEqualObjects(view.textView.text, @"Two stations\n101 Alto II XM");
}

- (void)testShowsTheCommandsOfTheDescriptionInAMonospacedFont {
  XCTAssertTrue([self isMonospacedAt:@"Bravo"]);
  XCTAssertFalse([self isMonospacedAt:@"Type"]);
}

- (void)testShowsTheHeadingsInCapitals {
  InfoView* view = [[InfoView alloc] initWithLines:{ InfoLine(InfoStyle::NAME, { MarkedRun("Pinball", false) }), InfoLine(InfoStyle::HEADING, { MarkedRun("Drives", false) }) }];
  XCTAssertEqualObjects(view.textView.text, @"Pinball\nDRIVES");
}

- (void)testOnlyShowsItsTextAndScrollsItWhenItIsLongerThanItsRoom {
  XCTAssertFalse(_view.textView.editable);
  XCTAssertFalse(_view.textView.selectable);
  XCTAssertTrue(_view.textView.scrollEnabled);
}

- (void)testShowsTheStatusAboveTheText {
  XCTAssertLessThanOrEqual(CGRectGetMaxY(_view.statusLabel.frame), CGRectGetMinY(_view.textView.frame));
  XCTAssertTrue(CGRectContainsRect(_view.bounds, _view.statusLabel.frame));
  XCTAssertTrue(CGRectContainsRect(_view.bounds, _view.textView.frame));
}

- (void)testShowsTheAltoRunningAtFirst {
  XCTAssertEqualObjects(_view.statusLabel.text, @"Running.");
}

- (void)testShowsTheSpeedOfTheAltoAndWarnsWhenItIsBelowRealTime {
  [_view showSpeed:Speed(5870000, 1000, 60, 600)];
  XCTAssertEqualObjects(_view.statusLabel.text, @"Running at 5.9 Mcycles/s · 1.00× real time");
  UIColor* inTime = _view.statusLabel.textColor;
  [_view showSpeed:Speed(2935000, 1000, 60, 600)];
  XCTAssertNotEqualObjects(_view.statusLabel.textColor, inTime);
  [_view showSpeed:Speed(5870000, 1000, 60, 600)];
  XCTAssertEqualObjects(_view.statusLabel.textColor, inTime);
}

- (void)testShowsWhereTheAltoHalted {
  [_view showHalt:"the microcode jumped to 0" atCycle:1234];
  XCTAssertEqualObjects(_view.statusLabel.text, @"Halted at cycle 1234: the microcode jumped to 0");
}

- (void)testTellsItsDelegateWhenItShowsWhereTheAltoHalted {
  HaltCounter* counter = [[HaltCounter alloc] init];
  _view.delegate = counter;
  [_view showSpeed:Speed(5870000, 1000, 60, 600)];
  XCTAssertEqual(counter.halts, 0);
  [_view showHalt:"the microcode jumped to 0" atCycle:1234];
  XCTAssertEqual(counter.halts, 1);
}

- (void)testKeepsShowingWhereTheAltoHaltedWhenItsSpeedComesAfter {
  [_view showHalt:"the microcode jumped to 0" atCycle:1234];
  [_view showSpeed:Speed(0, 1000, 60, 600)];
  XCTAssertEqualObjects(_view.statusLabel.text, @"Halted at cycle 1234: the microcode jumped to 0");
}

- (void)testShowsAnAltoThatIsOffWithNoActivityThoughItHadHalted {
  [_view showActivity:activityLines()];
  [_view showHalt:"the microcode jumped to 0" atCycle:1234];
  [_view showPower:NO];
  XCTAssertEqualObjects(_view.statusLabel.text, @"Off.");
  XCTAssertEqual(_view.activityLabel.text.length, (NSUInteger) 0);
}

- (void)testShowsAnAltoPoweredOnAgainRunningThoughItHadHalted {
  [_view showHalt:"the microcode jumped to 0" atCycle:1234];
  [_view showPower:NO];
  [_view showPower:YES];
  XCTAssertEqualObjects(_view.statusLabel.text, @"Running.");
}

- (void)testShowsNoActivityBeforeTheFirstFrame {
  XCTAssertEqual(_view.activityLabel.text.length, (NSUInteger) 0);
}

- (void)testShowsTheActivityOfTheFrameWithItsHeadingInCapitals {
  [_view showActivity:activityLines()];
  XCTAssertEqualObjects(_view.activityLabel.text, @"HARDWARE ACTIVITY, PER FRAME\nRunning\nDP0: no pack");
}

- (void)testShowsTheActivityBetweenTheStatusAndTheText {
  [_view showActivity:activityLines()];
  [_view layoutIfNeeded];
  XCTAssertGreaterThan(CGRectGetHeight(_view.activityLabel.frame), 0);
  XCTAssertLessThanOrEqual(CGRectGetMaxY(_view.statusLabel.frame), CGRectGetMinY(_view.activityLabel.frame));
  XCTAssertLessThanOrEqual(CGRectGetMaxY(_view.activityLabel.frame), CGRectGetMinY(_view.textView.frame));
  XCTAssertTrue(CGRectContainsRect(_view.bounds, _view.textView.frame));
}

- (void)testShowsTheActivityWithDigitsAndFigureSpacesOfOneWidthSoItsNumbersDoNotShift {
  [_view showActivity:activityLines()];
  const NSRange range = [_view.activityLabel.text rangeOfString:@"Running"];
  UIFont*       font  = [_view.activityLabel.attributedText attribute:NSFontAttributeName atIndex:range.location effectiveRange:nil];
  XCTAssertEqualWithAccuracy([self widthOf:@"1111" in:font], [self widthOf:@"8888" in:font], WIDTH_ACCURACY);
  XCTAssertEqualWithAccuracy([self widthOf:@"\u2007" in:font], [self widthOf:@"0" in:font], WIDTH_ACCURACY);
}

- (void)testShowsALampsWordAsWideLitAsUnlitAndOnlyInOtherColoursSoTheWordsAfterItDoNotShift {
  [_view showActivity:driveLines(false)];
  NSAttributedString* unlit = [self activityRunOf:@"read"];
  [_view showActivity:driveLines(true)];
  NSAttributedString* lit = [self activityRunOf:@"read"];
  XCTAssertEqualWithAccuracy(lit.size.width, unlit.size.width, WIDTH_ACCURACY);
  XCTAssertEqualObjects([lit attribute:NSFontAttributeName atIndex:0 effectiveRange:nil], [unlit attribute:NSFontAttributeName atIndex:0 effectiveRange:nil]);
  XCTAssertNotEqualObjects([lit attribute:NSForegroundColorAttributeName atIndex:0 effectiveRange:nil], [unlit attribute:NSForegroundColorAttributeName atIndex:0 effectiveRange:nil]);
  XCTAssertNotEqualObjects([lit attribute:NSBackgroundColorAttributeName atIndex:0 effectiveRange:nil], [unlit attribute:NSBackgroundColorAttributeName atIndex:0 effectiveRange:nil]);
}

- (NSAttributedString*)activityRunOf:(NSString*)text {
  return [_view.activityLabel.attributedText attributedSubstringFromRange:[_view.activityLabel.text rangeOfString:text]];
}

- (CGFloat)widthOf:(NSString*)text in:(UIFont*)font {
  return [text sizeWithAttributes:@{ NSFontAttributeName: font }].width;
}

- (BOOL)isMonospacedAt:(NSString*)text {
  const NSRange range = [_view.textView.text rangeOfString:text];
  UIFont*       font  = [_view.textView.attributedText attribute:NSFontAttributeName atIndex:range.location effectiveRange:nil];
  return (font.fontDescriptor.symbolicTraits & UIFontDescriptorTraitMonoSpace) != 0;
}

@end
