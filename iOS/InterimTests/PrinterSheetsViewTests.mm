#import "PrinterSheetsView.h"
#import "PrintTrayView.h"

#import <XCTest/XCTest.h>

static const PageRect DOVER(100, 200, 794.8, 421.6);
static const PageRect HYTYPE(700, 200, 150, 76);
static const PageRect ICON(300, 400, 36, 36);

@interface PrinterSheetsViewTests : XCTestCase
@end

@implementation PrinterSheetsViewTests {
  PrintTrayView*     _tray;
  PrinterSheetsView* _sheets;
}

- (void)setUp {
  _tray   = [[PrintTrayView alloc] initWithPDFName:@"spruce.pdf" lastSheetOnTop:YES];
  _sheets = [[PrinterSheetsView alloc] initWithTray:_tray name:@"Spruce"];
}

- (void)printSheets:(int)sheets {
  for (int sheet = 0; sheet < sheets; sheet++) {
    UIGraphicsImageRenderer* renderer = [[UIGraphicsImageRenderer alloc] initWithSize:CGSizeMake(100, 130 + sheet)];
    [_tray addPage:[renderer imageWithActions:^(UIGraphicsImageRendererContext* context) {
    }]];
  }
}

- (void)testShowsNothingUntilTheFirstSheetAndThenPilesThemAndCountsThem {
  [_sheets placeSheets:PrintedSheets::ofADover(0, DOVER)];
  XCTAssertTrue(_sheets.hidden);
  [self printSheets:2];
  XCTAssertFalse(_sheets.hidden);
  XCTAssertEqual(_sheets.piledCount, (NSUInteger) 2);
  XCTAssertEqualObjects(_sheets.markText, @"2");
  XCTAssertEqualObjects(_sheets.openButton.accessibilityLabel, @"Open the 2 sheets printed by Spruce");
  [self printSheets:10];
  XCTAssertEqual(_sheets.piledCount, (NSUInteger) PrintedSheets::MOST_PILED);
  XCTAssertEqualObjects(_sheets.markText, @"12");
}

- (void)testCountsTheSheetsByAnIconToo {
  [self printSheets:1];
  [_sheets placeSheets:PrintedSheets::ofAnIcon(0, ICON)];
  XCTAssertEqual(_sheets.piledCount, (NSUInteger) 0);
  XCTAssertEqualObjects(_sheets.markText, @"1");
}

- (void)testCountsTheSheetsOfAHyTypeWithNoPile {
  [_sheets placeSheets:PrintedSheets::ofAHyType(0, HYTYPE)];
  XCTAssertTrue(_sheets.hidden);
  [self printSheets:1];
  XCTAssertEqual(_sheets.piledCount, (NSUInteger) 0);
  XCTAssertEqualObjects(_sheets.markText, @"1");
}

- (void)testIsTouchedOnlyOnItsButton {
  _sheets.frame = CGRectMake(0, 0, 1000, 800);
  [self printSheets:1];
  [_sheets placeSheets:PrintedSheets::ofAnIcon(0, ICON)];
  XCTAssertTrue([_sheets pointInside:CGPointMake(318, 418) withEvent:nil]);
  XCTAssertFalse([_sheets pointInside:CGPointMake(600, 100) withEvent:nil]);
}

- (void)testHidesWhereTheRoomHasNoPlaceForThem {
  [self printSheets:1];
  [_sheets placeSheets:PrintedSheets::ofAnIcon(0, ICON)];
  [_sheets placeSheets:std::nullopt];
  XCTAssertTrue(_sheets.hidden);
}

@end
