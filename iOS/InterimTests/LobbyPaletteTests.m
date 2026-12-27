#import "LobbyPalette.h"

#import <XCTest/XCTest.h>

static const CGFloat FULL_COMPONENT = 255;

@interface LobbyPaletteTests : XCTestCase
@end

@implementation LobbyPaletteTests

- (void)testHasTheBeigeOfThePlasticOfTheAlto {
  XCTAssertEqualObjects(LobbyPalette.beige, ([UIColor colorWithRed:0xe6 / FULL_COMPONENT green:0xdb / FULL_COMPONENT blue:0xc0 / FULL_COMPONENT alpha:1]));
}

@end
