#import "HelpView.h"
#import "UsingInterimViewController.h"

#import <XCTest/XCTest.h>

@interface UsingInterimViewControllerTests : XCTestCase
@end

@implementation UsingInterimViewControllerTests

- (void)testShowsTheGeneralHelpOnADarkPageOfItsOwn {
  HelpView*                   help       = [[HelpView alloc] initWithPage:"<p>Help</p>" folder:"/"];
  UsingInterimViewController* controller = [[UsingInterimViewController alloc] initWithHelpView:help];
  controller.view.frame                  = CGRectMake(0, 0, 400, 800);
  [controller.view layoutIfNeeded];
  XCTAssertEqualObjects(controller.title, @"Using Interim");
  XCTAssertEqual(help.superview, controller.view);
  XCTAssertTrue(CGRectEqualToRect(help.frame, UIEdgeInsetsInsetRect(controller.view.bounds, controller.view.safeAreaInsets)), @"%@", NSStringFromCGRect(help.frame));
  XCTAssertEqualObjects(controller.view.backgroundColor, UIColor.blackColor);
}

@end
