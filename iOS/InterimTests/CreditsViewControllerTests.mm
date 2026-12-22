#import "CreditsViewController.h"

#import <XCTest/XCTest.h>

#include "credits/Credits.hpp"

#include <string>
#include <vector>

static NSString* textOf(const std::string& text) {
  return [NSString stringWithUTF8String:text.c_str()];
}

@interface CreditsViewControllerTests : XCTestCase
@end

@implementation CreditsViewControllerTests {
  NSMutableArray<NSURL*>* _opened;
  CreditsViewController*  _controller;
}

- (void)setUp {
  NSMutableArray<NSURL*>* opened = [NSMutableArray array];
  _opened     = opened;
  _controller = [[CreditsViewController alloc] initWithLinkOpener:^(NSURL* link) {
    [opened addObject:link];
  }];
  [_controller loadViewIfNeeded];
}

- (UIListContentConfiguration*)contentOfRow:(NSInteger)row {
  UITableViewCell* cell = [_controller tableView:_controller.tableView cellForRowAtIndexPath:[NSIndexPath indexPathForRow:row inSection:0]];
  return (UIListContentConfiguration*) cell.contentConfiguration;
}

- (void)testIsTitledCredits {
  XCTAssertEqualObjects(_controller.title, @"Credits");
}

- (void)testIntroducesTheCreditsAboveThem {
  XCTAssertEqualObjects([_controller tableView:_controller.tableView titleForHeaderInSection:0], textOf(Credits::introduction()));
}

- (void)testListsEachCreditWithWhatItGaveAndItsLink {
  const std::vector<Credit> credits = Credits::all();
  XCTAssertEqual([_controller tableView:_controller.tableView numberOfRowsInSection:0], (NSInteger) credits.size());
  for (size_t row = 0; row < credits.size(); row++) {
    UIListContentConfiguration* content = [self contentOfRow:(NSInteger) row];
    XCTAssertEqualObjects(content.text, textOf(credits[row].name()));
    XCTAssertEqualObjects(content.secondaryText, textOf(credits[row].contribution() + "\n" + credits[row].link()));
  }
}

- (void)testOpensTheLinkOfTheCreditChosen {
  [_controller tableView:_controller.tableView didSelectRowAtIndexPath:[NSIndexPath indexPathForRow:1 inSection:0]];
  XCTAssertEqualObjects(_opened, @[ [NSURL URLWithString:@"https://xeroxalto.computerhistory.org/"] ]);
}

@end
