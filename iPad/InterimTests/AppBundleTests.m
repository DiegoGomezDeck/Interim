@import XCTest;

@interface AppBundleTests : XCTestCase
@end

@implementation AppBundleTests

- (void)testTellsItsVersionAndBuildSoAMacInstallsTheAppToo {
  NSDictionary* info = NSBundle.mainBundle.infoDictionary;
  XCTAssertEqualObjects(info[@"CFBundleShortVersionString"], @"1.0");
  XCTAssertEqualObjects(info[@"CFBundleVersion"], @"1");
}

@end
