#import "HyTypePaperView.h"

#import <XCTest/XCTest.h>

static const PageRect HYTYPE(100, 500, 298.5, 151);

@interface HyTypePaperViewTests : XCTestCase
@end

@implementation HyTypePaperViewTests {
  HyTypePaperView* _view;
}

- (void)setUp {
  _view = [[HyTypePaperView alloc] initWithFrame:CGRectMake(0, 0, 1000, 800)];
}

- (void)testShowsItsPaperOnceItTypes {
  HyTypeWork work;
  [_view placeAt:TypingPlace(0, HYTYPE, 0)];
  XCTAssertTrue(_view.hidden);
  work.paperAt(0.1);
  work.struck();
  [_view showWork:work];
  XCTAssertFalse(_view.hidden);
  XCTAssertEqual(_view.strikeCount, (NSUInteger) 1);
}

- (void)testShowsTheLettersOfASheetRestoredFromASnapshot {
  HyTypeWork work;
  [_view placeAt:TypingPlace(0, HYTYPE, 0)];
  work.recover({ HyTypeStrike(0.1, 0.1), HyTypeStrike(0.2, 0.1) });
  [_view showWork:work];
  XCTAssertFalse(_view.hidden);
  XCTAssertEqual(_view.strikeCount, (NSUInteger) 2);
}

- (void)testRaisesThePaperAndMovesTheCarriageAlongIt {
  HyTypeWork work;
  [_view placeAt:TypingPlace(0, HYTYPE, 0)];
  work.paperAt(0.1);
  [_view showWork:work];
  const CGFloat top  = CGRectGetMinY(_view.sheetFrame);
  const CGFloat left = CGRectGetMinX(_view.carriageFrame);
  work.paperAt(0.3);
  work.carriageAt(0.5);
  [_view showWork:work];
  XCTAssertLessThan(CGRectGetMinY(_view.sheetFrame), top);
  XCTAssertGreaterThan(CGRectGetMinX(_view.carriageFrame), left);
}

- (void)testForgetsTheLettersOfTheSheetBeforeAndKeepsThoseOfThisOneInANewPlace {
  HyTypeWork work;
  HyTypeWork next;
  [_view placeAt:TypingPlace(0, HYTYPE, 0)];
  work.struck();
  work.struck();
  [_view showWork:work];
  next.takeNewSheet();
  next.struck();
  [_view showWork:next];
  XCTAssertEqual(_view.strikeCount, (NSUInteger) 1);
  [_view placeAt:std::nullopt];
  XCTAssertTrue(_view.hidden);
  [_view placeAt:TypingPlace(0, HYTYPE, 480)];
  XCTAssertFalse(_view.hidden);
  XCTAssertEqual(_view.strikeCount, (NSUInteger) 1);
}

@end
