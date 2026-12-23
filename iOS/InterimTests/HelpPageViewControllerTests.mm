#import "HelpView.h"
#import "HelpPageViewController.h"

#import <XCTest/XCTest.h>

@interface HelpPageViewControllerTests : XCTestCase
@end

@implementation HelpPageViewControllerTests

- (void)testShowsAHelpUnderItsTitleOnADarkPageOfItsOwn {
  HelpView*               help       = [[HelpView alloc] initWithPage:"<p>Help</p>" folder:"/"];
  HelpPageViewController* controller = [[HelpPageViewController alloc] initWithHelpView:help title:@"Using Interim"];
  controller.view.frame              = CGRectMake(0, 0, 400, 800);
  [controller.view layoutIfNeeded];
  XCTAssertEqualObjects(controller.title, @"Using Interim");
  XCTAssertEqual(help.superview, controller.view);
  XCTAssertTrue(CGRectEqualToRect(help.frame, UIEdgeInsetsInsetRect(controller.view.bounds, controller.view.safeAreaInsets)), @"%@", NSStringFromCGRect(help.frame));
  XCTAssertEqualObjects(controller.view.backgroundColor, UIColor.blackColor);
}

@end
