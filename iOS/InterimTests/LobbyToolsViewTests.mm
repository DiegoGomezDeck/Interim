#import "LobbyToolsView.h"

#import <XCTest/XCTest.h>

#include "lobby/LobbyPage.hpp"
#include "room/LobbyIcon.hpp"

static const CGFloat IPAD_WIDTH      = 1146;
static const CGFloat IPHONE_WIDTH    = 378;
static const CGFloat LANDSCAPE_WIDTH = 932;
static const CGFloat SEARCH_HEIGHT   = 44;
static const CGFloat GAP             = 12;

static const LobbyPage IPAD(PageSize(1194, 834));
static const LobbyPage IPHONE(PageSize(402, 874));
static const LobbyPage IPHONE_IN_LANDSCAPE(PageSize(956, 440));

@interface LobbyToolsViewTests : XCTestCase
@end

@implementation LobbyToolsViewTests {
  LobbyToolsView* _tools;
}

- (void)setUp {
  LobbyFiltersView* filters = [[LobbyFiltersView alloc] initWithFilters:{ LobbyIcon::highlights(), LobbyIcon::all() } onChoice:^(const std::string& filter) {
  }];
  _tools = [[LobbyToolsView alloc] initWithFiltersView:filters];
}

- (void)testGivesItsToolsTheirSizesWhileItHasNoneOfItsOwn {
  [_tools heightForPage:IPAD width:IPAD_WIDTH];
  [_tools layoutIfNeeded];
  XCTAssertTrue(CGSizeEqualToSize(_tools.bounds.size, CGSizeZero));
  XCTAssertEqual(_tools.aboutButton.bounds.size.width, 820);
  XCTAssertEqual(_tools.searchField.bounds.size.width, 420);
  XCTAssertEqual(_tools.searchField.bounds.size.height, SEARCH_HEIGHT);
  XCTAssertEqual(_tools.filtersView.bounds.size.width, IPAD_WIDTH);
  XCTAssertGreaterThanOrEqual(_tools.filtersView.bounds.size.height, SEARCH_HEIGHT);
}

- (void)testPutsTheMuseumAndTheSearchInOneRowOnALowPageAndTheMuseumLosesItsSecondLine {
  const CGFloat height = [_tools heightForPage:IPHONE_IN_LANDSCAPE width:LANDSCAPE_WIDTH];
  _tools.frame = CGRectMake(0, 0, LANDSCAPE_WIDTH, height);
  [_tools layoutIfNeeded];
  const CGRect about  = [_tools.aboutButton convertRect:_tools.aboutButton.bounds toView:_tools];
  const CGRect search = [_tools.searchField convertRect:_tools.searchField.bounds toView:_tools];
  XCTAssertNil(_tools.aboutButton.configuration.subtitle);
  XCTAssertEqualWithAccuracy(CGRectGetMinY(about), CGRectGetMinY(search), 1);
  XCTAssertEqualWithAccuracy(CGRectGetHeight(about), SEARCH_HEIGHT, 1);
  XCTAssertEqualWithAccuracy(CGRectGetMinX(search), CGRectGetMaxX(about) + GAP, 1);
  XCTAssertEqualWithAccuracy(CGRectGetMaxX(search), LANDSCAPE_WIDTH, 1);
  XCTAssertEqualWithAccuracy(height, SEARCH_HEIGHT + GAP + _tools.filtersView.bounds.size.height, 1);
  [_tools heightForPage:IPHONE width:IPHONE_WIDTH];
  XCTAssertNotNil(_tools.aboutButton.configuration.subtitle);
}

- (void)testIsAsTallAsItsToolsOneUnderTheOther {
  for (const CGFloat width : { IPAD_WIDTH, IPHONE_WIDTH }) {
    const CGFloat height = [_tools heightForPage:width == IPHONE_WIDTH ? IPHONE : IPAD width:width];
    _tools.frame = CGRectMake(0, 0, width, height);
    [_tools layoutIfNeeded];
    const CGFloat tools = _tools.aboutButton.bounds.size.height + _tools.searchField.bounds.size.height + _tools.filtersView.bounds.size.height;
    XCTAssertEqualWithAccuracy(height, tools + 2 * GAP, 1);
    XCTAssertEqualWithAccuracy(CGRectGetMaxY([_tools.filtersView convertRect:_tools.filtersView.bounds toView:_tools]), height, 1);
  }
}

@end
