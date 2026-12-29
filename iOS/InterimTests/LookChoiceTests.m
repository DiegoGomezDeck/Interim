#import "LookChoice.h"
#import "LookChoiceSwatches.h"

#import <XCTest/XCTest.h>

@interface LookChoiceTests : XCTestCase
@end

@implementation LookChoiceTests {
  NSInteger _changes;
}

- (NSArray<NSString*>*)namesOf:(NSArray<LookChoice*>*)choices {
  return [choices valueForKey:@"name"];
}

- (void)testOffersTheOriginalBackgroundFirstThenBlackGrayWhiteBeigeAndTheDitherOfTheDesktop {
  NSArray<LookChoice*>* backgrounds = [LookChoice backgroundsAtScale:2];
  XCTAssertEqualObjects([self namesOf:backgrounds], (@[ @"Original", @"Black", @"Gray", @"White", @"Beige", @"Dither" ]));
  XCTAssertNil(backgrounds[0].color);
  XCTAssertEqualObjects(backgrounds[1].color, UIColor.blackColor);
  XCTAssertEqualObjects(backgrounds[2].color, ([UIColor colorWithRed:0x80 / 255.0 green:0x80 / 255.0 blue:0x80 / 255.0 alpha:1]));
  XCTAssertEqualObjects(backgrounds[3].color, UIColor.whiteColor);
  XCTAssertEqualObjects(backgrounds[4].color, ([UIColor colorWithRed:0xe6 / 255.0 green:0xdb / 255.0 blue:0xc0 / 255.0 alpha:1]));
  XCTAssertTrue(CGColorGetPattern(backgrounds[5].color.CGColor) != NULL);
}

- (void)testOffersNoBorderFirstThenBlackAndWhite {
  NSArray<LookChoice*>* borders = [LookChoice borders];
  XCTAssertEqualObjects([self namesOf:borders], (@[ @"None", @"Black", @"White" ]));
  XCTAssertNil(borders[0].color);
  XCTAssertEqualObjects(borders[1].color, UIColor.blackColor);
  XCTAssertEqualObjects(borders[2].color, UIColor.whiteColor);
}

- (void)testOffersTheScreenOfTheAltosFirstThenTheirKeyboardAndTheWholeAlto {
  XCTAssertEqualObjects([self namesOf:[LookChoice altos]], (@[ @"Screen", @"With keyboard", @"Whole Alto" ]));
}

- (void)testShowsASwatchOfEachChoiceTheOnesWithoutAColorToo {
  for (LookChoice* choice in [[[LookChoice borders] arrayByAddingObjectsFromArray:[LookChoice backgroundsAtScale:2]] arrayByAddingObjectsFromArray:[LookChoice altos]]) {
    XCTAssertTrue(CGSizeEqualToSize(choice.swatch.size, CGSizeMake(32, 28)), @"%@", choice.name);
  }
}

- (void)testPutsTheSwatchesInARowWithTheFirstOneChosenAndNamed {
  LookChoiceSwatches* border = [[LookChoiceSwatches alloc] initWithTitle:@"Border" choices:[LookChoice borders]];
  border.frame               = CGRectMake(0, 0, 377, 53);
  [border layoutIfNeeded];
  XCTAssertEqual(border.swatches.count, 3u);
  XCTAssertEqualObjects(border.swatches[1].accessibilityLabel, @"Border: Black");
  XCTAssertGreaterThanOrEqual(CGRectGetMinX(border.swatches[1].frame), CGRectGetMaxX(border.swatches[0].frame));
  XCTAssertEqualObjects(border.chosen.name, @"None");
  XCTAssertEqualObjects(border.chosenLabel.text, @"None");
  XCTAssertTrue(border.swatches[0].selected);
}

- (void)testChoosesTheSwatchTappedAndTellsOfTheChange {
  LookChoiceSwatches* border = [[LookChoiceSwatches alloc] initWithTitle:@"Border" choices:[LookChoice borders]];
  [border addTarget:self action:@selector(countTheChange) forControlEvents:UIControlEventValueChanged];
  [border.swatches[2] sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertEqualObjects(border.chosen.name, @"White");
  XCTAssertEqualObjects(border.chosenLabel.text, @"White");
  XCTAssertFalse(border.swatches[0].selected);
  XCTAssertTrue(border.swatches[2].selected);
  XCTAssertEqual(_changes, 1);
}

- (void)countTheChange {
  _changes++;
}

@end
