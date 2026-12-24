#import "LobbyToolsView.h"

#import <XCTest/XCTest.h>

#include "room/LobbyIcon.hpp"

static const CGFloat IPAD_WIDTH    = 1146;
static const CGFloat IPHONE_WIDTH  = 378;
static const CGFloat SEARCH_HEIGHT = 44;
static const CGFloat GAP           = 12;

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
  [_tools heightForWidth:IPAD_WIDTH compact:NO];
  [_tools layoutIfNeeded];
  XCTAssertTrue(CGSizeEqualToSize(_tools.bounds.size, CGSizeZero));
  XCTAssertEqual(_tools.aboutButton.bounds.size.width, 820);
  XCTAssertEqual(_tools.searchField.bounds.size.width, 420);
  XCTAssertEqual(_tools.searchField.bounds.size.height, SEARCH_HEIGHT);
  XCTAssertEqual(_tools.filtersView.bounds.size.width, IPAD_WIDTH);
  XCTAssertGreaterThanOrEqual(_tools.filtersView.bounds.size.height, SEARCH_HEIGHT);
}

- (void)testIsAsTallAsItsToolsOneUnderTheOther {
  for (const CGFloat width : { IPAD_WIDTH, IPHONE_WIDTH }) {
    const CGFloat height = [_tools heightForWidth:width compact:width == IPHONE_WIDTH];
    _tools.frame = CGRectMake(0, 0, width, height);
    [_tools layoutIfNeeded];
    const CGFloat tools = _tools.aboutButton.bounds.size.height + _tools.searchField.bounds.size.height + _tools.filtersView.bounds.size.height;
    XCTAssertEqualWithAccuracy(height, tools + 2 * GAP, 1);
    XCTAssertEqualWithAccuracy(CGRectGetMaxY([_tools.filtersView convertRect:_tools.filtersView.bounds toView:_tools]), height, 1);
  }
}

@end
