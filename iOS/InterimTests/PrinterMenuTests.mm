#import "PrinterMenu.h"

#import <XCTest/XCTest.h>

@interface PrinterMenuTests : XCTestCase
@end

@implementation PrinterMenuTests

- (void)testOffersTheSheetsAndTheHelpOfThePrinter {
  UIAlertController* menu = [PrinterMenu menuOf:17 seeThem:^{
  } help:@"About the Dover" openIt:^{
  }];
  XCTAssertEqualObjects([menu.actions valueForKey:@"title"], (@[@"See the 17 sheets", @"About the Dover", @"Cancel"]));
  XCTAssertEqual(menu.preferredStyle, UIAlertControllerStyleActionSheet);
}

@end
