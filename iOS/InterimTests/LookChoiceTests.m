#import "LookChoice.h"
#import "LookChoiceButton.h"

#import <XCTest/XCTest.h>

@interface LookChoiceTests : XCTestCase
@end

@implementation LookChoiceTests {
  NSInteger _changes;
}

- (NSArray<NSString*>*)namesOf:(NSArray<LookChoice*>*)choices {
  return [choices valueForKey:@"name"];
}

- (void)testOffersTheBackgroundOfTheRoomFirstThenBlackGrayWhiteAndTheDitherOfTheDesktop {
  NSArray<LookChoice*>* backgrounds = [LookChoice backgroundsAtScale:2];
  XCTAssertEqualObjects([self namesOf:backgrounds], (@[ @"Room's", @"Black", @"Gray", @"White", @"Dither" ]));
  XCTAssertNil(backgrounds[0].color);
  XCTAssertEqualObjects(backgrounds[1].color, UIColor.blackColor);
  XCTAssertEqualObjects(backgrounds[2].color, ([UIColor colorWithRed:0x80 / 255.0 green:0x80 / 255.0 blue:0x80 / 255.0 alpha:1]));
  XCTAssertEqualObjects(backgrounds[3].color, UIColor.whiteColor);
  XCTAssertTrue(CGColorGetPattern(backgrounds[4].color.CGColor) != NULL);
}

- (void)testOffersNoBorderFirstThenBlackAndWhite {
  NSArray<LookChoice*>* borders = [LookChoice borders];
  XCTAssertEqualObjects([self namesOf:borders], (@[ @"None", @"Black", @"White" ]));
  XCTAssertNil(borders[0].color);
  XCTAssertEqualObjects(borders[1].color, UIColor.blackColor);
  XCTAssertEqualObjects(borders[2].color, UIColor.whiteColor);
}

- (void)testShowsASwatchOfEachColorAndNoneWithoutAColor {
  XCTAssertNil([LookChoice borders][0].swatch);
  XCTAssertNotNil([LookChoice borders][1].swatch);
}

- (void)testListsTheChoicesAsAMenuWithTheFirstOneChosen {
  LookChoiceButton* button = [[LookChoiceButton alloc] initWithTitle:@"Border" choices:[LookChoice borders]];
  XCTAssertEqualObjects([button titleForState:UIControlStateNormal], @"Border");
  XCTAssertTrue(button.showsMenuAsPrimaryAction);
  XCTAssertEqualObjects(button.chosen.name, @"None");
  XCTAssertEqualObjects([button.menu.children valueForKey:@"title"], (@[ @"None", @"Black", @"White" ]));
  XCTAssertEqual(((UIAction*) button.menu.children[0]).state, UIMenuElementStateOn);
}

- (void)testMarksAnotherChoiceAndTellsOfTheChange {
  LookChoiceButton* button = [[LookChoiceButton alloc] initWithTitle:@"Border" choices:[LookChoice borders]];
  [button addTarget:self action:@selector(countTheChange) forControlEvents:UIControlEventValueChanged];
  [button chooseAt:2];
  XCTAssertEqualObjects(button.chosen.name, @"White");
  XCTAssertEqual(((UIAction*) button.menu.children[0]).state, UIMenuElementStateOff);
  XCTAssertEqual(((UIAction*) button.menu.children[2]).state, UIMenuElementStateOn);
  XCTAssertEqualObjects(button.accessibilityValue, @"White");
  XCTAssertEqual(_changes, 1);
}

- (void)countTheChange {
  _changes++;
}

@end
