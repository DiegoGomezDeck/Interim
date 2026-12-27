#import "CreditsViewController.h"
#import "LobbyPalette.h"

#import <XCTest/XCTest.h>

#include "credits/Credits.hpp"
#include "credits/Origins.hpp"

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

- (UITableViewCell*)cellOfRow:(NSInteger)row inSection:(NSInteger)section {
  return [_controller tableView:_controller.tableView cellForRowAtIndexPath:[NSIndexPath indexPathForRow:row inSection:section]];
}

- (UIListContentConfiguration*)contentOfRow:(NSInteger)row inSection:(NSInteger)section {
  return (UIListContentConfiguration*) [self cellOfRow:row inSection:section].contentConfiguration;
}

- (void)testIsTitledCredits {
  XCTAssertEqualObjects(_controller.title, @"Credits");
}

- (void)testShowsItsDarkCardsOnTheBeigeOfTheLobbyWithTheirLinksInLightBlue {
  UIListContentConfiguration* content = [self contentOfRow:0 inSection:0];
  XCTAssertEqualObjects(_controller.tableView.backgroundColor, LobbyPalette.beige);
  XCTAssertEqualObjects([self cellOfRow:0 inSection:0].backgroundColor, LobbyPalette.surface);
  XCTAssertEqualObjects(content.textProperties.color, LobbyPalette.accent);
  XCTAssertEqualObjects(content.secondaryTextProperties.color, LobbyPalette.muted);
}

- (void)testIntroducesThemInBlackOnTheBeige {
  UITableViewHeaderFooterView* header = [[UITableViewHeaderFooterView alloc] initWithReuseIdentifier:nil];
  [_controller tableView:_controller.tableView willDisplayHeaderView:header forSection:0];
  XCTAssertEqualObjects(header.textLabel.textColor, LobbyPalette.background);
}

- (void)testHasTheBarOfTheLobby {
  UINavigationController* navigation = [[UINavigationController alloc] initWithRootViewController:_controller];
  [_controller viewWillAppear:NO];
  XCTAssertEqualObjects(_controller.navigationItem.scrollEdgeAppearance.backgroundColor, LobbyPalette.surface);
  XCTAssertEqualObjects(navigation.navigationBar.tintColor, LobbyPalette.text);
}

- (void)testIntroducesTheCreditsAboveThem {
  XCTAssertEqualObjects([_controller tableView:_controller.tableView titleForHeaderInSection:0], textOf(Credits::introduction()));
}

- (void)testListsEachCreditWithWhatItGaveAndItsLink {
  const std::vector<Credit> credits = Credits::all();
  XCTAssertEqual([_controller tableView:_controller.tableView numberOfRowsInSection:0], (NSInteger) credits.size());
  for (size_t row = 0; row < credits.size(); row++) {
    UIListContentConfiguration* content = [self contentOfRow:(NSInteger) row inSection:0];
    XCTAssertEqualObjects(content.text, textOf(credits[row].name()));
    XCTAssertEqualObjects(content.secondaryText, textOf(credits[row].contribution() + "\n" + credits[row].link()));
  }
}

- (void)testOpensTheLinkOfTheCreditChosen {
  [_controller tableView:_controller.tableView didSelectRowAtIndexPath:[NSIndexPath indexPathForRow:1 inSection:0]];
  XCTAssertEqualObjects(_opened, @[ [NSURL URLWithString:@"https://xeroxalto.computerhistory.org/"] ]);
}

- (void)testIntroducesUnderTheCreditsWhereEachPackAndPROMComesFrom {
  XCTAssertEqual([_controller numberOfSectionsInTableView:_controller.tableView], 2);
  XCTAssertEqualObjects([_controller tableView:_controller.tableView titleForHeaderInSection:1], textOf(Origins::introduction()));
}

- (void)testListsEachPackAndPROMWithItsSiteAndWhatWasDoneToIt {
  const std::vector<Origin> origins = Origins::all();
  XCTAssertEqual([_controller tableView:_controller.tableView numberOfRowsInSection:1], (NSInteger) origins.size());
  for (size_t row = 0; row < origins.size(); row++) {
    UIListContentConfiguration* content = [self contentOfRow:(NSInteger) row inSection:1];
    XCTAssertEqualObjects(content.text, textOf(origins[row].name()));
    XCTAssertEqualObjects(content.secondaryText, textOf(origins[row].site() + "\n" + origins[row].account() + "\n" + origins[row].link()));
  }
}

- (void)testOpensWhereThePackChosenComesFrom {
  [_controller tableView:_controller.tableView didSelectRowAtIndexPath:[NSIndexPath indexPathForRow:0 inSection:1]];
  XCTAssertEqualObjects(_opened, @[ [NSURL URLWithString:textOf(Origins::all().front().link())] ]);
}

@end
