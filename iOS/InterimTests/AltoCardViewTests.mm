#import "AltoCardView.h"
#import "InfoView.h"
#import "TestRuns.hpp"

#import <XCTest/XCTest.h>

#include "RunCommand.hpp"

static const CGRect CARD = { { 0, 0 }, { 290, 500 } };

@interface AltoCardRecorder : NSObject <AltoCardViewDelegate>

@property(nonatomic, readonly) NSString* typed;
@property(nonatomic, readonly) NSInteger closes;
@property(nonatomic, readonly) NSInteger halts;

@end

@implementation AltoCardRecorder

- (void)altoCard:(AltoCardView*)card didAskToType:(NSString*)text {
  _typed = text;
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
  _card          = [[AltoCardView alloc] initWithLabel:@"101 Alto II XM" run:TestRuns::commanding({ RunCommand("Ftp", "Ftp"), RunCommand("Chat", "Chat") })];
  _card.delegate = _recorder;
  _card.frame    = CARD;
  [_card layoutIfNeeded];
}

- (void)testShowsTheLabelTheStatusAndTheDrivesOfItsAlto {
  XCTAssertEqualObjects(_card.nameLabel.text, @"101 Alto II XM");
  XCTAssertEqualObjects(_card.infoView.statusLabel.text, @"Running.");
  XCTAssertTrue([_card.infoView.textView.text containsString:@"DRIVES\nDrive 0: none"], @"%@", _card.infoView.textView.text);
}

- (void)testAsksToTypeTheCommandWhoseButtonIsTapped {
  XCTAssertEqual(_card.commandButtons.count, (NSUInteger) 2);
  [_card.commandButtons[1] sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertEqualObjects(_recorder.typed, [NSString stringWithUTF8String:RunCommand("Chat", "Chat").typed().c_str()]);
}

- (void)testShowsEachCommandByItsLabel {
  XCTAssertTrue([[_card.commandButtons[0] attributedTitleForState:UIControlStateNormal].string hasPrefix:@"Ftp"]);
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

- (void)testLetsTheRoomShowThrough {
  XCTAssertLessThan(CGColorGetAlpha(_card.backgroundColor.CGColor), 1);
}

@end
