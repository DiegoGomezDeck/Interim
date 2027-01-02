#import "PanelPartView.h"

#import <XCTest/XCTest.h>

#include "panels/PanelPart.hpp"

@interface FoldCounter : NSObject <PanelPartViewDelegate>

@property(nonatomic, readonly) NSInteger folds;

@end

@implementation FoldCounter

- (void)panelPartDidAskToFoldOrUnfold:(PanelPartView*)part {
  _folds++;
  [part foldOrUnfold];
}

@end

@interface PanelPartViewTests : XCTestCase
@end

@implementation PanelPartViewTests {
  UIView*        _body;
  PanelPartView* _part;
  FoldCounter*   _counter;
}

- (void)setUp {
  _body          = [[UIView alloc] initWithFrame:CGRectZero];
  _part          = [[PanelPartView alloc] initWithTitle:@"Description" symbol:@"info.circle" body:_body];
  _counter       = [[FoldCounter alloc] init];
  _part.delegate = _counter;
  _part.frame    = CGRectMake(0, 0, 377, 144);
  [_part layoutIfNeeded];
}

- (void)testShowsItsBodyUnderItsTitle {
  XCTAssertEqualObjects(_part.titleButton.accessibilityLabel, @"Description");
  XCTAssertTrue(CGRectEqualToRect(_part.titleButton.frame, CGRectMake(0, 0, 377, 44)), @"%@", NSStringFromCGRect(_part.titleButton.frame));
  XCTAssertTrue(CGRectEqualToRect(_body.frame, CGRectMake(0, 44, 377, 100)), @"%@", NSStringFromCGRect(_body.frame));
}

- (void)testFoldsAndUnfoldsWithATapOnItsTitleAndSaysSo {
  [_part.titleButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertTrue(_part.folded);
  XCTAssertTrue(_body.hidden);
  XCTAssertEqualObjects(_part.titleButton.accessibilityValue, @"Folded");
  XCTAssertTrue([_part partWithBodyOf:100].height() == PanelPart::titleHeight());
  [_part.titleButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertFalse(_body.hidden);
  XCTAssertTrue([_part partWithBodyOf:100].height() == PanelPart::titleHeight() + 100);
  XCTAssertEqual(_counter.folds, 2);
}

- (void)testCoversItsWholeBodyWhileItFoldsAndHidesItAtTheEnd {
  [_part beginMoving];
  [_part foldOrUnfold];
  _part.frame = CGRectMake(0, 0, 377, 44);
  [_part layoutIfNeeded];
  XCTAssertFalse(_body.hidden);
  XCTAssertTrue(CGRectEqualToRect(_body.frame, CGRectMake(0, 44, 377, 100)), @"%@", NSStringFromCGRect(_body.frame));
  [_part endMoving];
  XCTAssertTrue(_body.hidden);
}

- (void)testKeepsItsBodyInSightUntilTheLastOfTheMovesThatOverlapEnds {
  [_part beginMoving];
  [_part beginMoving];
  [_part foldOrUnfold];
  [_part endMoving];
  XCTAssertFalse(_body.hidden);
  [_part endMoving];
  XCTAssertTrue(_body.hidden);
}

- (void)testShowsAnotherBodyInPlaceOfTheOneItHad {
  UIView* other = [[UIView alloc] initWithFrame:CGRectZero];
  _part.folded  = YES;
  _part.body    = other;
  XCTAssertNil(_body.superview);
  XCTAssertEqual(other.superview, _part);
  XCTAssertTrue(other.hidden);
}

@end
