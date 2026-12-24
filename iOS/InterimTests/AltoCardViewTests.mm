#import "AltoCardView.h"
#import "InfoView.h"
#import "PrintTrayView.h"
#import "TestRuns.hpp"

#import <XCTest/XCTest.h>

#include "RunCommand.hpp"

static const CGRect CARD = { { 0, 0 }, { 290, 500 } };

@interface AltoCardRecorder : NSObject <AltoCardViewDelegate>

@property(nonatomic, readonly) NSString* typed;
@property(nonatomic, readonly) NSNumber* power;
@property(nonatomic, readonly) NSInteger closes;
@property(nonatomic, readonly) NSInteger halts;

@end

@implementation AltoCardRecorder

- (void)altoCard:(AltoCardView*)card didAskToType:(NSString*)text {
  _typed = text;
}

- (void)altoCard:(AltoCardView*)card didAskForPower:(BOOL)on {
  _power = @(on);
}

- (void)altoCardDidAskToClose:(AltoCardView*)card {
  _closes++;
}

- (void)altoCardDidShowHalt:(AltoCardView*)card {
  _halts++;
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
  _card          = [[AltoCardView alloc] initWithLabel:@"101 Alto II XM" run:TestRuns::commanding({ RunCommand("Ftp", "Ftp"), RunCommand("Talk to the server", "Chat Ivy") })];
  _card.delegate = _recorder;
  _card.frame    = CARD;
  [_card layoutIfNeeded];
}

- (void)testShowsTheLabelTheStatusAndTheDrivesOfItsAlto {
  XCTAssertEqualObjects(_card.nameLabel.text, @"101 Alto II XM");
  XCTAssertEqualObjects(_card.infoView.statusLabel.text, @"Running.");
  XCTAssertTrue([_card.infoView.textView.text containsString:@"DRIVES\nDrive 0: none"], @"%@", _card.infoView.textView.text);
}

- (void)testShowsItsFirstCommandByItsLabelOverItsTextInMonospace {
  UIButtonConfiguration* shown = _card.commandListButton.configuration;
  XCTAssertEqualObjects(shown.attributedTitle.string, @"Ftp");
  XCTAssertEqualObjects(shown.attributedSubtitle.string, @"Ftp");
  UIFont* font = [shown.attributedSubtitle attribute:NSFontAttributeName atIndex:0 effectiveRange:nil];
  XCTAssertTrue((font.fontDescriptor.symbolicTraits & UIFontDescriptorTraitMonoSpace) != 0);
}

- (void)testListsItsCommandsAsAMenuWithTheChosenOneMarked {
  XCTAssertTrue(_card.commandListButton.showsMenuAsPrimaryAction);
  NSArray<UIMenuElement*>* listed = _card.commandListButton.menu.children;
  XCTAssertEqual(listed.count, (NSUInteger) 2);
  XCTAssertEqualObjects(listed[1].title, @"Talk to the server");
  XCTAssertEqual(((UIAction*) listed[0]).state, UIMenuElementStateOn);
  XCTAssertEqual(((UIAction*) listed[1]).state, UIMenuElementStateOff);
}

- (void)testShowsAndMarksAnotherCommandChosenAndTypesNothing {
  [_card chooseCommandAt:1];
  UIButtonConfiguration* shown = _card.commandListButton.configuration;
  XCTAssertEqualObjects(shown.attributedTitle.string, @"Talk to the server");
  XCTAssertEqualObjects(shown.attributedSubtitle.string, @"Chat Ivy");
  XCTAssertEqual(((UIAction*) _card.commandListButton.menu.children[1]).state, UIMenuElementStateOn);
  XCTAssertNil(_recorder.typed);
}

- (void)testAsksToTypeTheCommandChosenWhichStaysChosen {
  [_card chooseCommandAt:1];
  [_card.typeButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertEqualObjects(_recorder.typed, [NSString stringWithUTF8String:RunCommand("Talk to the server", "Chat Ivy").typed().c_str()]);
  XCTAssertEqualObjects(_card.commandListButton.configuration.attributedTitle.string, @"Talk to the server");
}

- (void)testPutsTheTypeButtonAtTheRightOfTheListAsHighAsIt {
  const CGRect list = _card.commandListButton.frame;
  const CGRect type = _card.typeButton.frame;
  XCTAssertGreaterThan(CGRectGetMinX(type), CGRectGetMaxX(list));
  XCTAssertEqual(CGRectGetMinY(type), CGRectGetMinY(list));
  XCTAssertEqual(CGRectGetHeight(type), CGRectGetHeight(list));
}

- (void)testHidesTheListAndTheTypeButtonOfAnAltoWithNoCommands {
  AltoCardView* plain = [[AltoCardView alloc] initWithLabel:@"102" run:TestRuns::blank()];
  XCTAssertTrue(plain.commandListButton.hidden);
  XCTAssertTrue(plain.typeButton.hidden);
}

- (void)testShowsThePrintedSheetsOfAnAltoWithAPrinterUnderItsInfo {
  AltoCardView* printing = [[AltoCardView alloc] initWithLabel:@"102" run:TestRuns::printing()];
  printing.frame         = CARD;
  [printing layoutIfNeeded];
  XCTAssertEqual(printing.printTrayView.superview, printing);
  XCTAssertEqual(CGRectGetMinY(printing.printTrayView.frame), CGRectGetMaxY(printing.infoView.frame));
  XCTAssertLessThan(CGRectGetMaxY(printing.printTrayView.frame), CGRectGetMaxY(CARD));
}

- (void)testHasNoPrintedSheetsForAnAltoWithoutAPrinter {
  XCTAssertNil(_card.printTrayView);
}

- (void)testPutsThePowerButtonBesideTheName {
  XCTAssertFalse(_card.powerButton.hidden);
  XCTAssertGreaterThanOrEqual(CGRectGetMinX(_card.powerButton.frame), CGRectGetMaxX(_card.nameLabel.frame));
  XCTAssertLessThanOrEqual(CGRectGetMaxX(_card.powerButton.frame), CGRectGetMinX(_card.closeButton.frame));
}

- (void)testAsksToPowerItsAltoOffAndOnceItIsOffOnAgain {
  XCTAssertEqualObjects(_card.powerButton.configuration.attributedTitle.string, @"Power off");
  XCTAssertEqualObjects(_card.powerButton.accessibilityLabel, @"Power off, 101 Alto II XM");
  [_card.powerButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertEqualObjects(_recorder.power, @NO);
  [_card showPower:NO];
  XCTAssertEqualObjects(_card.powerButton.configuration.attributedTitle.string, @"Power on");
  [_card.powerButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertEqualObjects(_recorder.power, @YES);
}

- (void)testTypesNoCommandOnAnAltoThatIsOff {
  [_card showPower:NO];
  XCTAssertFalse(_card.typeButton.enabled);
  XCTAssertEqualObjects(_card.infoView.statusLabel.text, @"Off.");
  [_card showPower:YES];
  XCTAssertTrue(_card.typeButton.enabled);
}

- (void)testHasNoPowerButtonForAnAltoWhosePowerIsAuto {
  AltoCardView* automatic = [[AltoCardView alloc] initWithLabel:@"103" run:TestRuns::powered(Run::AUTO)];
  XCTAssertTrue(automatic.powerButton.hidden);
}

- (void)testAsksToClose {
  [_card.closeButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertEqual(_recorder.closes, 1);
}

- (void)testTellsThatItsAltoHalted {
  [_card.infoView showHalt:"the microcode jumped to 0" atCycle:1234];
  XCTAssertEqual(_recorder.halts, 1);
}

- (void)testIsAsHighAsWhatItShowsAndNoHigherThanThePage {
  AltoCardView* plain = [[AltoCardView alloc] initWithLabel:@"102" run:TestRuns::blank()];
  const CGSize  room  = CGSizeMake(290, 2000);
  XCTAssertGreaterThan([_card sizeThatFits:room].height, [plain sizeThatFits:room].height);
  XCTAssertLessThan([_card sizeThatFits:room].height, 2000);
  XCTAssertEqual([_card sizeThatFits:CGSizeMake(290, 120)].height, 120);
}

- (void)testIsHigherWithAPrinter {
  AltoCardView* plain    = [[AltoCardView alloc] initWithLabel:@"102" run:TestRuns::blank()];
  AltoCardView* printing = [[AltoCardView alloc] initWithLabel:@"102" run:TestRuns::printing()];
  const CGSize  room     = CGSizeMake(290, 2000);
  XCTAssertGreaterThan([printing sizeThatFits:room].height, [plain sizeThatFits:room].height);
}

- (void)testLetsTheRoomShowThrough {
  XCTAssertLessThan(CGColorGetAlpha(_card.backgroundColor.CGColor), 1);
}

@end
