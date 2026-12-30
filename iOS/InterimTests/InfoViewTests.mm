#import "InfoView.h"

#import <XCTest/XCTest.h>

#include "Background.hpp"
#include "Run.hpp"
#include "panels/InfoLine.hpp"
#include "panels/InfoText.hpp"
#include "panels/MarkedRun.hpp"

static const CGRect INFO_AREA = { { 0, 0 }, { 300, 600 } };

static Run pinballRun() {
  return Run("pinball.json", "Pinball", "Bounce the ball off the bumpers. Type `Bravo` and RETURN.", "", "", "Alto II XM", "1K", 042, "none", "contralto2/Disks/games.dsk", "", false, false, "", false, {}, {}, {}, Background::none(), Run::AUTO_AND_BUTTON, "");
}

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

- (void)testStartsWithTheDescriptionOfTheRunWhoseNameHeadsThePanel {
  XCTAssertTrue([_view.textView.text hasPrefix:@"Bounce the ball off the bumpers. Type Bravo and RETURN.\n"], @"%@", _view.textView.text);
}

- (void)testSaysWhereThePacksAndThePROMsOfTheRunComeFrom {
  XCTAssertTrue([_view.textView.text containsString:@"\nPACKS AND PROMS\ngames.dsk: ContrAlto 2. The disk image, as it is there.\nPROMs of the Alto II XM: ContrAlto 2. "], @"%@", _view.textView.text);
}

- (void)testShowsTheMachineOfAnAltoAsNamesWithTheirValuesInAColumn {
  InfoView* alto = [[InfoView alloc] initWithLines:InfoText::ofAltoWithoutItsHelp(pinballRun())];
  XCTAssertEqualObjects(alto.textView.text, @"Bounce the ball off the bumpers. Type Bravo and RETURN.\nModel\tAlto II XM, 1K control RAM\nSound\tnone\nPrinter\tnone\nEthernet\thost address 42\nDrive 0\tgames.dsk\nDrive 1\tnone");
  XCTAssertEqual(((NSParagraphStyle*) [alto.textView.attributedText attribute:NSParagraphStyleAttributeName atIndex:[alto.textView.text rangeOfString:@"Model"].location effectiveRange:nil]).tabStops.count, 1u);
}

- (void)testAsksForTheHeightItsTextTakesAtAWidth {
  XCTAssertGreaterThan([_view sizeThatFits:CGSizeMake(150, 600)].height, [_view sizeThatFits:INFO_AREA.size].height);
  XCTAssertEqual([_view sizeThatFits:INFO_AREA.size].width, INFO_AREA.size.width);
}

- (void)testShowsTheCommandsOfTheDescriptionInAMonospacedFont {
  XCTAssertTrue([self isMonospacedAt:@"Bravo"]);
  XCTAssertFalse([self isMonospacedAt:@"Type"]);
}

- (void)testShowsTheHeadingsInCapitals {
  InfoView* view = [[InfoView alloc] initWithLines:{ InfoLine(InfoStyle::TEXT, { MarkedRun("Pinball", false) }), InfoLine(InfoStyle::HEADING, { MarkedRun("Drives", false) }) }];
  XCTAssertEqualObjects(view.textView.text, @"Pinball\nDRIVES");
}

- (void)testOnlyShowsItsTextAndScrollsItWhenItIsLongerThanItsRoom {
  XCTAssertFalse(_view.textView.editable);
  XCTAssertFalse(_view.textView.selectable);
  XCTAssertTrue(_view.textView.scrollEnabled);
  XCTAssertTrue(CGRectEqualToRect(_view.textView.frame, _view.bounds), @"%@", NSStringFromCGRect(_view.textView.frame));
}

- (void)testLetsThePanelShowThrough {
  XCTAssertEqual(CGColorGetAlpha(_view.backgroundColor.CGColor), 0);
  XCTAssertEqual(CGColorGetAlpha(_view.textView.backgroundColor.CGColor), 0);
}

- (BOOL)isMonospacedAt:(NSString*)text {
  const NSRange range = [_view.textView.text rangeOfString:text];
  UIFont*       font  = [_view.textView.attributedText attribute:NSFontAttributeName atIndex:range.location effectiveRange:nil];
  return (font.fontDescriptor.symbolicTraits & UIFontDescriptorTraitMonoSpace) != 0;
}

@end
