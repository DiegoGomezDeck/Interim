#import "AltoTitleView.h"

#import <XCTest/XCTest.h>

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

- (void)testStartsAtTheLeftAboveItsScreenAndIsNoWiderThanItNeeds {
  [_title placeIn:ABOVE turned:NO];
  XCTAssertEqualWithAccuracy(CGRectGetMinX(_title.frame), 100, ROUNDING);
  XCTAssertEqualWithAccuracy(CGRectGetMinY(_title.frame), 50, ROUNDING);
  XCTAssertEqualWithAccuracy(CGRectGetHeight(_title.frame), 22, ROUNDING);
  XCTAssertLessThan(CGRectGetWidth(_title.frame), 400);
}

- (void)testIsNeverWiderThanItsScreen {
  [_title placeIn:NARROW turned:NO];
  XCTAssertEqualWithAccuracy(CGRectGetWidth(_title.frame), 60, ROUNDING);
}

- (void)testTurnsOnTheLeftOfItsScreenFromTheTopReadingUpwards {
  UIView* page = [[UIView alloc] initWithFrame:CGRectZero];
  [page addSubview:_title];
  [_title placeIn:ON_LEFT turned:YES];
  XCTAssertEqualWithAccuracy(CGRectGetMinX(_title.frame), 100, ROUNDING);
  XCTAssertEqualWithAccuracy(CGRectGetMinY(_title.frame), 50, ROUNDING);
  XCTAssertEqualWithAccuracy(CGRectGetWidth(_title.frame), 22, ROUNDING);
  XCTAssertLessThan(CGRectGetHeight(_title.frame), 400);
  [_title layoutIfNeeded];
  const CGRect name  = [_title convertRect:_title.nameButton.frame toView:page];
  const CGRect alone = [_title convertRect:_title.aloneButton.frame toView:page];
  XCTAssertGreaterThan(CGRectGetMidY(name), CGRectGetMidY(alone));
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
