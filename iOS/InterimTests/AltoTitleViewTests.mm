#import "AltoSpeedView.h"
#import "AltoTitleView.h"

#import <XCTest/XCTest.h>

#include "session/Speed.hpp"

static const CGRect  ABOVE    = { { 100, 50 }, { 400, 22 } };
static const CGRect  ON_LEFT  = { { 100, 50 }, { 22, 400 } };
static const CGRect  NARROW   = { { 100, 50 }, { 60, 22 } };
static const CGFloat ROUNDING = 0.01;

@interface AltoTitleViewTests : XCTestCase
@end

@implementation AltoTitleViewTests {
  AltoTitleView* _title;
}

- (void)setUp {
  _title = [[AltoTitleView alloc] initWithLabel:@"101 Alto II XM"];
}

- (void)testShowsTheLabelOfItsAltoWithAnArrowThatSaysItOpens {
  XCTAssertEqualObjects([_title.nameButton titleForState:UIControlStateNormal], @"▾ 101 Alto II XM");
}

- (void)testTakesTheWholePlaceAboveItsScreen {
  [_title placeIn:ABOVE turned:NO];
  XCTAssertEqualWithAccuracy(CGRectGetMinX(_title.frame), 100, ROUNDING);
  XCTAssertEqualWithAccuracy(CGRectGetMinY(_title.frame), 50, ROUNDING);
  XCTAssertEqualWithAccuracy(CGRectGetHeight(_title.frame), 22, ROUNDING);
  XCTAssertEqualWithAccuracy(CGRectGetWidth(_title.frame), 400, ROUNDING);
}

- (void)testIsNeverWiderThanItsScreen {
  [_title placeIn:NARROW turned:NO];
  XCTAssertEqualWithAccuracy(CGRectGetWidth(_title.frame), 60, ROUNDING);
}

- (void)testStartsWithTheNameAndEndsWithTheIcon {
  [_title placeIn:ABOVE turned:NO];
  [_title layoutIfNeeded];
  [_title.nameButton layoutIfNeeded];
  XCTAssertLessThan(CGRectGetMinX([_title convertRect:_title.nameButton.titleLabel.bounds fromView:_title.nameButton.titleLabel]), 10);
  XCTAssertEqualWithAccuracy(CGRectGetMaxX(_title.aloneButton.frame), 400, ROUNDING);
}

- (void)testTurnsOnTheLeftOfItsScreenFromTheTopReadingUpwards {
  UIView* page = [[UIView alloc] initWithFrame:CGRectZero];
  [page addSubview:_title];
  [_title placeIn:ON_LEFT turned:YES];
  XCTAssertEqualWithAccuracy(CGRectGetMinX(_title.frame), 100, ROUNDING);
  XCTAssertEqualWithAccuracy(CGRectGetMinY(_title.frame), 50, ROUNDING);
  XCTAssertEqualWithAccuracy(CGRectGetWidth(_title.frame), 22, ROUNDING);
  XCTAssertEqualWithAccuracy(CGRectGetHeight(_title.frame), 400, ROUNDING);
  [_title layoutIfNeeded];
  const CGRect name  = [_title convertRect:_title.nameButton.frame toView:page];
  const CGRect alone = [_title convertRect:_title.aloneButton.frame toView:page];
  XCTAssertGreaterThan(CGRectGetMidY(name), CGRectGetMidY(alone));
}

- (void)testKeepsTheSpeedBetweenTheNameAndTheIconTurnedWithThem {
  [_title placeIn:ON_LEFT turned:YES];
  [_title layoutIfNeeded];
  XCTAssertGreaterThanOrEqual(CGRectGetMinX(_title.speedView.frame), CGRectGetMaxX(_title.nameButton.frame));
  XCTAssertEqualWithAccuracy(CGRectGetMaxX(_title.speedView.frame), CGRectGetMinX(_title.aloneButton.frame), ROUNDING);
}

- (void)testCutsTheNameAndNotTheSpeedWhereBothDoNotFit {
  [_title placeIn:CGRectMake(100, 50, 100, 22) turned:NO];
  [_title layoutIfNeeded];
  XCTAssertLessThan(CGRectGetWidth(_title.nameButton.frame), [_title.nameButton sizeThatFits:CGSizeZero].width);
  XCTAssertTrue(CGRectContainsRect(_title.speedView.bounds, _title.speedView.figureLabel.frame));
}

- (void)testShowsTheNameBoldAndBiggerThanTheSpeed {
  UIFont* name = _title.nameButton.titleLabel.font;
  XCTAssertTrue((name.fontDescriptor.symbolicTraits & UIFontDescriptorTraitBold) != 0);
  XCTAssertGreaterThan(name.pointSize, _title.speedView.figureLabel.font.pointSize);
}

- (void)testShowsTheSpeedNowInAnotherColourBelowRealTime {
  [_title showSpeed:Speed(4821600, 1000, 60, 600)];
  XCTAssertEqualObjects(_title.speedView.figureLabel.text, @"0.82×");
  UIColor* late = _title.speedView.figureLabel.textColor;
  [_title showSpeed:Speed(5880000, 1000, 60, 600)];
  XCTAssertEqualObjects(_title.speedView.figureLabel.text, @"1.00×");
  XCTAssertNotEqualObjects(_title.speedView.figureLabel.textColor, late);
}

- (void)testStandsUprightAgainAboveItsScreen {
  [_title placeIn:ON_LEFT turned:YES];
  [_title placeIn:ABOVE turned:NO];
  XCTAssertEqualWithAccuracy(CGRectGetHeight(_title.frame), 22, ROUNDING);
}

- (void)testTellsTheFocusedAltoByItsColour {
  UIColor* unfocused = _title.backgroundColor;
  [_title showFocused:YES];
  XCTAssertNotEqualObjects(_title.backgroundColor, unfocused);
  [_title showFocused:NO];
  XCTAssertEqualObjects(_title.backgroundColor, unfocused);
}

- (void)testSaysWhatItsIconDoes {
  XCTAssertEqualObjects(_title.aloneButton.accessibilityLabel, @"Show only this Alto");
  [_title showAlone:YES];
  XCTAssertEqualObjects(_title.aloneButton.accessibilityLabel, @"Show the room again");
}

@end
