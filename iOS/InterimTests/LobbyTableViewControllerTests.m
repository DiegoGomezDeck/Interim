#import "LobbyPalette.h"
#import "LobbyTableViewController.h"

#import <XCTest/XCTest.h>

@interface LobbyTableViewControllerTests : XCTestCase
@end

@implementation LobbyTableViewControllerTests {
  LobbyTableViewController* _controller;
}

- (void)setUp {
  _controller = [[LobbyTableViewController alloc] initWithTitle:@"Credits"];
  [_controller loadViewIfNeeded];
}

- (void)testLiesOnTheBeigeOfTheLobbyUnderItsTitle {
  XCTAssertEqualObjects(_controller.title, @"Credits");
  XCTAssertEqualObjects(_controller.tableView.backgroundColor, LobbyPalette.beige);
}

- (void)testShowsItsRowsAsDarkCards {
  UITableViewCell* cell = [[UITableViewCell alloc] initWithStyle:UITableViewCellStyleDefault reuseIdentifier:nil];
  [_controller tableView:_controller.tableView willDisplayCell:cell forRowAtIndexPath:[NSIndexPath indexPathForRow:0 inSection:0]];
  XCTAssertEqualObjects(cell.backgroundColor, LobbyPalette.surface);
  XCTAssertEqual(cell.overrideUserInterfaceStyle, UIUserInterfaceStyleDark);
}

- (void)testWritesInBlackOnTheBeige {
  UITableViewHeaderFooterView* header = [[UITableViewHeaderFooterView alloc] initWithReuseIdentifier:nil];
  UITableViewHeaderFooterView* footer = [[UITableViewHeaderFooterView alloc] initWithReuseIdentifier:nil];
  [_controller tableView:_controller.tableView willDisplayHeaderView:header forSection:0];
  [_controller tableView:_controller.tableView willDisplayFooterView:footer forSection:0];
  XCTAssertEqualObjects(header.textLabel.textColor, LobbyPalette.background);
  XCTAssertEqualObjects(footer.textLabel.textColor, LobbyPalette.background);
}

- (void)testHasTheDarkBarOfTheLobbyWithTheClockAndTheBatteryLightOverIt {
  UINavigationController* navigation = [[UINavigationController alloc] initWithRootViewController:_controller];
  [_controller viewWillAppear:NO];
  XCTAssertEqualObjects(_controller.navigationItem.scrollEdgeAppearance.backgroundColor, LobbyPalette.surface);
  XCTAssertEqualObjects(navigation.navigationBar.tintColor, LobbyPalette.text);
  XCTAssertEqual(navigation.preferredStatusBarStyle, UIStatusBarStyleLightContent);
}

@end
