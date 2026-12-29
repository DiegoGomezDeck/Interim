#import "HelpView.h"
#import "HelpViews.h"

#import <XCTest/XCTest.h>

static const NSTimeInterval ANSWER_SECONDS = 10;

@interface HelpViewsTests : XCTestCase
@end

@implementation HelpViewsTests {
  HelpViews* _views;
}

- (void)setUp {
  _views = [[HelpViews alloc] initWithFolder:"/"];
}

- (void)testMakesAViewForEachPageWhenNoneIsReady {
  HelpView* first = [_views viewOf:"<p>First</p>"];
  XCTAssertNotNil(first);
  XCTAssertNotEqual([_views viewOf:"<p>Second</p>"], first);
}

- (void)testGivesTheViewThatIsReadyOnlyOnce {
  [_views getOneReady];
  HelpView* ready = _views.ready;
  XCTAssertNotNil(ready);
  XCTAssertEqual([_views viewOf:"<p>First</p>"], ready);
  XCTAssertNil(_views.ready);
  XCTAssertNotEqual([_views viewOf:"<p>Second</p>"], ready);
}

- (void)testKeepsTheViewThatIsAlreadyReady {
  [_views getOneReady];
  HelpView* ready = _views.ready;
  [_views getOneReady];
  XCTAssertEqual(_views.ready, ready);
}

- (void)testShowsThePageInTheViewThatWasReady {
  [_views getOneReady];
  HelpView*                  view  = [_views viewOf:"<title>Museum</title><p>The Xerox Alto</p>"];
  XCTNSPredicateExpectation* shown = [[XCTNSPredicateExpectation alloc] initWithPredicate:[NSPredicate predicateWithFormat:@"title == 'Museum'"] object:view.webView];
  [self waitForExpectations:@[shown] timeout:ANSWER_SECONDS];
}

@end
