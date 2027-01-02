#import "PanelPartView.h"
#import "PartsMotion.h"

#import <XCTest/XCTest.h>

static const NSTimeInterval LONGEST_WAIT = 5;

@interface PartsMotionTests : XCTestCase
@end

@implementation PartsMotionTests {
  UIView*        _body;
  PanelPartView* _part;
}

- (void)setUp {
  _body       = [[UIView alloc] initWithFrame:CGRectZero];
  _part       = [[PanelPartView alloc] initWithTitle:@"Description" symbol:@"info.circle" body:_body];
  _part.frame = CGRectMake(0, 0, 377, 144);
  [_part layoutIfNeeded];
}

- (void)foldThePart {
  [PartsMotion move:@[_part] by:^{
    [self->_part foldOrUnfold];
    self->_part.frame = CGRectMake(0, 0, 377, 44);
    [self->_part layoutIfNeeded];
  }];
}

- (void)testFoldsAtOnceAPartThatIsNotOnTheScreen {
  [self foldThePart];
  XCTAssertTrue(_part.folded);
  XCTAssertTrue(_body.hidden);
}

- (void)testHidesTheBodyOfAPartOnTheScreenOnlyOnceItIsCovered {
  XCTSkipIf(UIAccessibilityIsReduceMotionEnabled());
  UIWindow* window = [[UIWindow alloc] initWithWindowScene:(UIWindowScene*) UIApplication.sharedApplication.connectedScenes.anyObject];
  window.hidden = NO;
  [window addSubview:_part];
  [self foldThePart];
  XCTAssertTrue(_part.folded);
  XCTAssertFalse(_body.hidden);
  XCTNSPredicateExpectation* covered = [[XCTNSPredicateExpectation alloc] initWithPredicate:[NSPredicate predicateWithFormat:@"hidden == YES"] object:_body];
  [self waitForExpectations:@[covered] timeout:LONGEST_WAIT];
}

@end
