@import XCTest;
@import UIKit;

static const CGSize IPHONE_SE_SMALLEST_SIDES = { 375, 375 };

@interface AppBundleTests : XCTestCase
@end

@implementation AppBundleTests

- (void)testTellsItsVersionAndBuildSoAMacInstallsTheAppToo {
  NSDictionary* info = NSBundle.mainBundle.infoDictionary;
  XCTAssertEqualObjects(info[@"CFBundleShortVersionString"], @"1.0");
  XCTAssertEqualObjects(info[@"CFBundleVersion"], @"1");
}

- (void)testTurnsToEveryOrientationOnAnIPadAndAnIPhoneSoItsSceneCanBeResized {
  NSDictionary* info = [self infoPlistAsWritten];
  NSArray*      all  = @[ @"UIInterfaceOrientationPortrait", @"UIInterfaceOrientationPortraitUpsideDown", @"UIInterfaceOrientationLandscapeLeft", @"UIInterfaceOrientationLandscapeRight" ];
  XCTAssertEqualObjects([NSSet setWithArray:info[@"UISupportedInterfaceOrientations~ipad"]], [NSSet setWithArray:all]);
  XCTAssertEqualObjects([NSSet setWithArray:info[@"UISupportedInterfaceOrientations~iphone"]], [NSSet setWithArray:all]);
  XCTAssertNil(info[@"UIRequiresFullScreen"]);
}

- (void)testAsksForAWindowNoSmallerThanTheShortSideOfAnIPhoneSEEitherWay {
  UIWindowScene* scene = (UIWindowScene*) UIApplication.sharedApplication.connectedScenes.anyObject;
  XCTSkipIf(scene.sizeRestrictions == nil, @"this device does not resize scenes");
  XCTAssertTrue(CGSizeEqualToSize(scene.sizeRestrictions.minimumSize, IPHONE_SE_SMALLEST_SIDES), @"%@", NSStringFromCGSize(scene.sizeRestrictions.minimumSize));
}

- (void)testBundlesTheRunsThatPrintOnTheDover {
  for (NSString* run in @[ @"spruce-print", @"orbittest" ]) {
    XCTAssertNotNil([NSBundle.mainBundle URLForResource:run withExtension:@"json" subdirectory:@"runs"], @"%@", run);
  }
}

- (NSDictionary*)infoPlistAsWritten {
  return [NSDictionary dictionaryWithContentsOfURL:[NSBundle.mainBundle URLForResource:@"Info" withExtension:@"plist"]];
}

@end
