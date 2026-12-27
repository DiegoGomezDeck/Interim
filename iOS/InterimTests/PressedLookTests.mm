#import "CloseButton.h"
#import "LobbyCardCell.h"
#import "PressedLook.h"
#import "PressedTime.h"
#import "PressedVeil.h"
#import "RoomPalette.h"
#import "TileButton.h"

#import <XCTest/XCTest.h>

@interface PressedLookTests : XCTestCase
@end

@implementation PressedLookTests {
  UIButton* _button;
  NSInteger _actions;
}

- (void)setUp {
  _button                    = [UIButton buttonWithType:UIButtonTypeCustom];
  _button.frame              = CGRectMake(0, 0, 100, 44);
  _button.layer.cornerRadius = 9;
  [PressedLook follow:_button];
}

- (void)testLooksPressedWhileAFingerHoldsIt {
  [_button sendActionsForControlEvents:UIControlEventTouchDown];
  [PressedTime letItPass];
  PressedVeil* veil = [self veilOver:_button];
  XCTAssertTrue(CGRectEqualToRect(veil.frame, _button.bounds));
  XCTAssertEqual(veil.layer.cornerRadius, 9);
  XCTAssertEqualObjects(veil.backgroundColor, PressedVeil.onAnyGround);
  XCTAssertFalse(veil.userInteractionEnabled);
}

- (void)testLooksPressedAfterAQuickTapForLongEnoughToBeSeen {
  XCTAssertEqual(PressedLook.shortestTime, 0.2);
  [_button sendActionsForControlEvents:UIControlEventTouchDown];
  [_button sendActionsForControlEvents:UIControlEventTouchUpInside];
  XCTAssertNotNil([self veilOver:_button]);
  [PressedTime letItPass];
  XCTAssertNil([self veilOver:_button]);
}

- (void)testDoesNotDelayTheActionOfItsButton {
  [_button addTarget:self action:@selector(act) forControlEvents:UIControlEventTouchUpInside];
  [_button sendActionsForControlEvents:UIControlEventTouchDown];
  [_button sendActionsForControlEvents:UIControlEventTouchUpInside];
  XCTAssertEqual(_actions, 1);
}

- (void)act {
  _actions++;
}

- (void)testStopsAtOnceWhenTheFingerLeavesOrScrolls {
  for (NSNumber* event in @[ @(UIControlEventTouchDragExit), @(UIControlEventTouchUpOutside), @(UIControlEventTouchCancel) ]) {
    [_button sendActionsForControlEvents:UIControlEventTouchDown];
    [_button sendActionsForControlEvents:event.unsignedIntegerValue];
    XCTAssertNil([self veilOver:_button]);
  }
}

- (void)testLooksPressedWhenNoFingerPressesIt {
  [_button sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertNotNil([self veilOver:_button]);
  [PressedTime letItPass];
  XCTAssertNil([self veilOver:_button]);
}

- (void)testTheActionOfAFingerDoesNotPressItAgain {
  __block NSInteger presses = 0;
  PressedLook* look = [[PressedLook alloc] initWithChange:^(BOOL isPressed) {
    presses += isPressed ? 1 : 0;
  }];
  [look press];
  [look letGo];
  [look flash];
  XCTAssertEqual(presses, 1);
}

- (void)testIsWhiterWhereTheGroundIsLightBlueAlready {
  _button.backgroundColor = RoomPalette.accent;
  [_button sendActionsForControlEvents:UIControlEventTouchDown];
  XCTAssertEqualObjects([self veilOver:_button].backgroundColor, PressedVeil.onLightBlue);
}

- (void)testIsRoundOverTheCrossThatCloses {
  for (UIButton* close in @[ [CloseButton onDark], [CloseButton onBeige] ]) {
    close.frame = CGRectMake(0, 0, 44, 44);
    [close sendActionsForControlEvents:UIControlEventTouchDown];
    XCTAssertEqual([self veilOver:close].layer.cornerRadius, 22);
  }
}

- (void)testHasTheCornersOfATile {
  TileButton* tile = [TileButton tileTitled:@"Lobby" symbol:@"house"];
  tile.frame = CGRectMake(0, 0, 90, 56);
  [tile sendActionsForControlEvents:UIControlEventTouchDown];
  XCTAssertEqual([self veilOver:tile].layer.cornerRadius, 10);
}

- (void)testCoversTheCardThatAFingerTouches {
  LobbyCardCell* card = [[LobbyCardCell alloc] initWithFrame:CGRectMake(0, 0, 240, 320)];
  card.highlighted = YES;
  card.highlighted = NO;
  XCTAssertNotNil([self veilOver:card.contentView]);
  [PressedTime letItPass];
  XCTAssertNil([self veilOver:card.contentView]);
}

- (void)testAFlashOverAViewThatNobodyKeepsEndsByItself {
  UIView* sheet = [[UIView alloc] initWithFrame:CGRectMake(0, 0, 85, 100)];
  @autoreleasepool {
    [[PressedLook over:sheet] flash];
  }
  XCTAssertNotNil([self veilOver:sheet]);
  [PressedTime letItPass];
  XCTAssertNil([self veilOver:sheet]);
}

- (PressedVeil*)veilOver:(UIView*)view {
  for (UIView* part in view.subviews) {
    if ([part isKindOfClass:PressedVeil.class]) {
      return (PressedVeil*) part;
    }
  }
  return nil;
}

@end
