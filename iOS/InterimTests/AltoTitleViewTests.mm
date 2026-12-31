#import "AltoSpeedView.h"
#import "AltoTitleView.h"
#import "RoomPalette.h"

#import <XCTest/XCTest.h>

#include "session/Speed.hpp"

#include <initializer_list>

static const CGRect  ABOVE    = { { 100, 50 }, { 400, 38 } };
static const CGRect  ON_LEFT  = { { 100, 50 }, { 38, 400 } };
static const CGRect  SHORT    = { { 100, 50 }, { 262, 38 } };
static const CGRect  NARROW   = { { 100, 50 }, { 60, 38 } };
static const CGFloat ROUNDING = 0.01;

@interface AltoTitleViewTests : XCTestCase
@end

@implementation AltoTitleViewTests {
  AltoTitleView* _title;
}

- (void)setUp {
  _title = [[AltoTitleView alloc] initWithLabel:@"101 Alto II XM"];
}

- (void)testShowsTheLabelOfItsAltoWithAChevronThatSaysItOpens {
  XCTAssertEqualObjects(_title.nameButton.configuration.attributedTitle.string, @"101 Alto II XM");
  XCTAssertEqualObjects(_title.nameButton.configuration.image, [UIImage systemImageNamed:@"chevron.down"]);
}

- (void)testNamesTheSnapshotItStartedFromUnderItsLabelInASmallerFont {
  XCTAssertNil(_title.nameButton.configuration.attributedSubtitle);
  [_title nameTheSnapshot:@"Factorial of 3"];
  NSAttributedString* name = _title.nameButton.configuration.attributedSubtitle;
  UIFont*             font = [name attribute:NSFontAttributeName atIndex:0 effectiveRange:nil];
  XCTAssertEqualObjects(name.string, @"Factorial of 3");
  XCTAssertEqual(font.pointSize, 11);
}

- (void)testFitsTheNameOfTheSnapshotInTheHeightOfTheTitle {
  [_title nameTheSnapshot:@"Factorial of 3"];
  [_title placeIn:ABOVE turned:NO];
  [_title layoutIfNeeded];
  XCTAssertLessThanOrEqual([_title.nameButton sizeThatFits:CGSizeZero].height, 38);
}

- (void)testDoesNotNameTheSnapshotInAShortTitleNorInAThumbnail {
  [_title nameTheSnapshot:@"Factorial of 3"];
  for (const CGRect place : { SHORT, NARROW }) {
    [_title placeIn:place turned:NO];
    [_title layoutIfNeeded];
    XCTAssertNil(_title.nameButton.configuration.attributedSubtitle);
  }
}

- (void)testShowsTheNameInTwoSmallerLinesInAShortTitle {
  XCTAssertTrue(_title.shortNameLabel.hidden);
  [_title placeIn:SHORT turned:NO];
  [_title layoutIfNeeded];
  XCTAssertFalse(_title.shortNameLabel.hidden);
  XCTAssertNil(_title.nameButton.configuration.attributedTitle);
  XCTAssertNotNil(_title.nameButton.configuration.image);
  XCTAssertEqualObjects(_title.shortNameLabel.text, @"101 Alto II XM");
  XCTAssertEqual(_title.shortNameLabel.numberOfLines, 2);
  XCTAssertEqual(_title.shortNameLabel.font.pointSize, 12);
  XCTAssertLessThanOrEqual(2 * _title.shortNameLabel.font.lineHeight, CGRectGetHeight(SHORT));
}

- (void)testIsOnlyItsNameOnTheMonitorOfADrawnAltoAndABarAgain {
  [_title stickOn:CGRectMake(100, 50, 310, 385)];
  [_title layoutIfNeeded];
  XCTAssertTrue(CGRectEqualToRect(_title.frame, CGRectMake(100, 375, 310, 60)), @"%@", NSStringFromCGRect(_title.frame));
  XCTAssertTrue(CGRectEqualToRect(_title.nameButton.frame, _title.bounds));
  XCTAssertFalse(_title.stickerLabel.hidden);
  XCTAssertEqualObjects(_title.stickerLabel.text, @"101 Alto II XM");
  XCTAssertTrue(CGRectContainsRect(_title.bounds, _title.stickerLabel.frame), @"%@", NSStringFromCGRect(_title.stickerLabel.frame));
  XCTAssertNil(_title.nameButton.configuration.attributedTitle);
  XCTAssertNil(_title.nameButton.configuration.image);
  XCTAssertTrue(_title.shortNameLabel.hidden);
  XCTAssertTrue(_title.speedView.hidden);
  XCTAssertTrue(_title.borderView.hidden);
  XCTAssertEqualObjects(_title.backgroundColor, UIColor.clearColor);
  XCTAssertEqualObjects(_title.nameButton.accessibilityLabel, @"101 Alto II XM");
  [_title placeIn:ABOVE turned:NO];
  [_title layoutIfNeeded];
  XCTAssertTrue(_title.stickerLabel.hidden);
  XCTAssertFalse(_title.enlargeButton.hidden);
  XCTAssertFalse(_title.borderView.hidden);
  XCTAssertNotNil(_title.nameButton.configuration.image);
}

- (void)testTakesTheWholePlaceAboveItsScreen {
  [_title placeIn:ABOVE turned:NO];
  XCTAssertEqualWithAccuracy(CGRectGetMinX(_title.frame), 100, ROUNDING);
  XCTAssertEqualWithAccuracy(CGRectGetMinY(_title.frame), 50, ROUNDING);
  XCTAssertEqualWithAccuracy(CGRectGetHeight(_title.frame), 38, ROUNDING);
  XCTAssertEqualWithAccuracy(CGRectGetWidth(_title.frame), 400, ROUNDING);
}

- (void)testIsNeverWiderThanItsScreen {
  [_title placeIn:NARROW turned:NO];
  XCTAssertEqualWithAccuracy(CGRectGetWidth(_title.frame), 60, ROUNDING);
}

- (void)testStartsWithTheNameAndEndsWithTheIcon {
  [_title placeIn:ABOVE turned:NO];
  [_title layoutIfNeeded];
  XCTAssertEqual(CGRectGetMinX(_title.nameButton.frame), 10);
  XCTAssertEqualWithAccuracy(CGRectGetMaxX(_title.enlargeButton.frame), 400, ROUNDING);
}

- (void)testTurnsOnTheLeftOfItsScreenFromTheTopReadingUpwards {
  UIView* page = [[UIView alloc] initWithFrame:CGRectZero];
  [page addSubview:_title];
  [_title placeIn:ON_LEFT turned:YES];
  XCTAssertEqualWithAccuracy(CGRectGetMinX(_title.frame), 100, ROUNDING);
  XCTAssertEqualWithAccuracy(CGRectGetMinY(_title.frame), 50, ROUNDING);
  XCTAssertEqualWithAccuracy(CGRectGetWidth(_title.frame), 38, ROUNDING);
  XCTAssertEqualWithAccuracy(CGRectGetHeight(_title.frame), 400, ROUNDING);
  [_title layoutIfNeeded];
  const CGRect name  = [_title convertRect:_title.nameButton.frame toView:page];
  const CGRect alone = [_title convertRect:_title.enlargeButton.frame toView:page];
  XCTAssertGreaterThan(CGRectGetMidY(name), CGRectGetMidY(alone));
}

- (void)testKeepsTheSpeedBetweenTheNameAndTheIconTurnedWithThem {
  [_title placeIn:ON_LEFT turned:YES];
  [_title layoutIfNeeded];
  XCTAssertGreaterThanOrEqual(CGRectGetMinX(_title.speedView.frame), CGRectGetMaxX(_title.nameButton.frame));
  XCTAssertEqualWithAccuracy(CGRectGetMaxX(_title.speedView.frame), CGRectGetMinX(_title.enlargeButton.frame), ROUNDING);
}

- (void)testShowsTheSpeedAfterTheWholeNameInTheTitleOfAnAltoOfARoomOfSix {
  AltoTitleView* title = [[AltoTitleView alloc] initWithLabel:@"Spruce, printer"];
  [title placeIn:CGRectMake(100, 50, 261, 38) turned:NO];
  [title layoutIfNeeded];
  XCTAssertFalse(title.speedView.hidden);
  XCTAssertGreaterThanOrEqual(CGRectGetMinX(title.speedView.frame), CGRectGetMaxX(title.nameButton.frame));
  XCTAssertLessThanOrEqual([title.shortNameLabel textRectForBounds:CGRectInfinite limitedToNumberOfLines:1].size.width, CGRectGetWidth(title.shortNameLabel.frame));
}

- (void)testLeavesOutTheSpeedOverANarrowScreen {
  [_title placeIn:CGRectMake(100, 50, 220, 38) turned:NO];
  [_title layoutIfNeeded];
  XCTAssertTrue(_title.speedView.hidden);
  XCTAssertFalse(_title.enlargeButton.hidden);
}

- (void)testShowsOnlyTheNameInTwoLinesOverAThumbnail {
  [_title placeIn:CGRectMake(100, 50, 140, 38) turned:NO];
  [_title layoutIfNeeded];
  XCTAssertTrue(_title.enlargeButton.hidden);
  XCTAssertNil(_title.nameButton.configuration.image);
  XCTAssertFalse(_title.shortNameLabel.hidden);
  [_title placeIn:ABOVE turned:NO];
  [_title layoutIfNeeded];
  XCTAssertTrue(_title.shortNameLabel.hidden);
  XCTAssertEqual([self fontOfTheName].pointSize, 15);
}

- (UIFont*)fontOfTheName {
  return [_title.nameButton.configuration.attributedTitle attribute:NSFontAttributeName atIndex:0 effectiveRange:nil];
}

- (void)testShowsTheNameBoldAndBiggerThanTheSpeed {
  UIFont* name = [self fontOfTheName];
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
  XCTAssertEqualWithAccuracy(CGRectGetHeight(_title.frame), 38, ROUNDING);
}

- (void)testTellsTheFocusedAltoInLightBlueWithADarkName {
  [_title showFocused:YES];
  XCTAssertEqualObjects(_title.backgroundColor, RoomPalette.accent);
  XCTAssertEqualObjects(_title.nameButton.configuration.baseForegroundColor, RoomPalette.background);
  [_title showFocused:NO];
  XCTAssertEqualObjects(_title.backgroundColor, RoomPalette.unfocusedTitle);
  XCTAssertEqualObjects(_title.nameButton.configuration.baseForegroundColor, UIColor.whiteColor);
}

- (void)testSaysWhatItsArrowsDo {
  XCTAssertEqualObjects(_title.enlargeButton.accessibilityLabel, @"Make this Alto larger");
  [_title offerLarger:YES smaller:YES largest:YES alone:NO];
  XCTAssertEqualObjects(_title.enlargeButton.accessibilityLabel, @"Show only this Alto");
  XCTAssertEqualObjects(_title.reduceButton.accessibilityLabel, @"Show every Alto as large as the others");
  [_title offerLarger:NO smaller:YES largest:YES alone:YES];
  XCTAssertEqualObjects(_title.reduceButton.accessibilityLabel, @"Show the room again");
}

- (void)testHasBothArrowsAtItsEndForAnAltoThatCanBeMadeLargerAndSmallerAndOneInTheirPlaceForTheRest {
  [_title placeIn:ABOVE turned:NO];
  [_title layoutIfNeeded];
  XCTAssertTrue(_title.reduceButton.hidden);
  [_title offerLarger:YES smaller:YES largest:YES alone:NO];
  [_title layoutIfNeeded];
  XCTAssertFalse(_title.reduceButton.hidden);
  XCTAssertEqualWithAccuracy(CGRectGetMaxX(_title.enlargeButton.frame), 400, ROUNDING);
  XCTAssertEqualWithAccuracy(CGRectGetMaxX(_title.reduceButton.frame), CGRectGetMinX(_title.enlargeButton.frame), ROUNDING);
  XCTAssertEqualWithAccuracy(CGRectGetMaxX(_title.speedView.frame), CGRectGetMinX(_title.reduceButton.frame), ROUNDING);
  [_title offerLarger:NO smaller:YES largest:YES alone:YES];
  [_title layoutIfNeeded];
  XCTAssertTrue(_title.enlargeButton.hidden);
  XCTAssertEqualWithAccuracy(CGRectGetMaxX(_title.reduceButton.frame), 400, ROUNDING);
}

- (void)testHasItsArrowsAtBothSidesOfItsNameOnAMonitorAndNoneOnASmallOne {
  [_title offerLarger:YES smaller:YES largest:YES alone:NO];
  [_title stickOn:CGRectMake(100, 50, 310, 385)];
  [_title layoutIfNeeded];
  XCTAssertFalse(_title.reduceButton.hidden);
  XCTAssertFalse(_title.enlargeButton.hidden);
  XCTAssertLessThan(CGRectGetMidX(_title.reduceButton.frame), CGRectGetMinX(_title.stickerLabel.frame));
  XCTAssertGreaterThan(CGRectGetMidX(_title.enlargeButton.frame), CGRectGetMaxX(_title.stickerLabel.frame));
  XCTAssertTrue(CGRectContainsRect(_title.bounds, _title.enlargeButton.frame));
  [_title stickOn:CGRectMake(100, 50, 124, 154)];
  [_title layoutIfNeeded];
  XCTAssertTrue(_title.reduceButton.hidden);
  XCTAssertTrue(_title.enlargeButton.hidden);
}

- (void)testDrawsABorderOfTheChosenColorAroundItAndTakesItAwayWithNoColor {
  XCTAssertEqual(_title.borderView.layer.borderWidth, 0);
  [_title placeIn:ABOVE turned:NO];
  [_title showBorderOf:UIColor.whiteColor];
  [_title layoutIfNeeded];
  XCTAssertEqual(_title.borderView.layer.borderWidth, 2);
  XCTAssertTrue(CGColorEqualToColor(_title.borderView.layer.borderColor, UIColor.whiteColor.CGColor));
  XCTAssertTrue(CGRectEqualToRect(_title.borderView.frame, CGRectMake(-2, -2, 404, 40)), @"%@", NSStringFromCGRect(_title.borderView.frame));
  [_title showBorderOf:nil];
  XCTAssertEqual(_title.borderView.layer.borderWidth, 0);
}

@end
