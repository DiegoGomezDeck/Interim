#import "LobbyTraitsView.h"

#import <XCTest/XCTest.h>

#include "room/LobbyIcon.hpp"

static const CGFloat ICON_SIDE    = 24;
static const CGFloat CARD_WIDTH   = 216;
static const CGFloat STORY_HEIGHT = 32;
static const int     ALTOS        = 2;

@interface LobbyTraitsViewTests : XCTestCase
@end

@implementation LobbyTraitsViewTests {
  LobbyTraitsView* _traits;
}

- (void)setUp {
  _traits = [[LobbyTraitsView alloc] init];
  [_traits showStory:NO backportLabel:"Backport" altoCount:ALTOS named:"2 Altos" icons:{ LobbyIcon::printer(), LobbyIcon::sound() } details:{ "drive 0: games.dsk" }];
}

- (NSArray<NSValue*>*)sizes {
  NSMutableArray<NSValue*>* sizes = [NSMutableArray array];
  for (UIView* trait in _traits.subviews) {
    [sizes addObject:[NSValue valueWithCGSize:trait.bounds.size]];
  }
  return sizes;
}

- (void)layOutAtWidth:(CGFloat)width {
  _traits.frame = CGRectMake(0, 0, width, [_traits heightForWidth:width]);
  [_traits setNeedsLayout];
  [_traits layoutIfNeeded];
}

- (void)testPutsTheButtonOfTheStoryFirstAndTallEnoughForAFinger {
  [_traits showStory:YES backportLabel:"Backport" altoCount:0 named:"" icons:{} details:{}];
  [self layOutAtWidth:CARD_WIDTH];
  XCTAssertEqualObjects(_traits.texts, (@[ @"Its story", @"Backport" ]));
  XCTAssertEqual(_traits.subviews.firstObject, _traits.storyButton);
  XCTAssertGreaterThanOrEqual(_traits.storyButton.frame.size.height, STORY_HEIGHT);
}

- (void)testGivesEveryTraitItsOwnSizeBackAfterItWasLaidOutWithNoWidth {
  NSArray<NSValue*>* sizes = [self sizes];
  [self layOutAtWidth:0];
  [self layOutAtWidth:CARD_WIDTH];
  XCTAssertEqualObjects([self sizes], sizes);
}

- (void)testDrawsTheCountOfAltosAndTheIconsAsCirclesAfterItWasLaidOutWithNoWidth {
  [self layOutAtWidth:0];
  [self layOutAtWidth:CARD_WIDTH];
  for (UIView* circle in [_traits.subviews subarrayWithRange:NSMakeRange(1, 3)]) {
    XCTAssertTrue(CGSizeEqualToSize(circle.bounds.size, CGSizeMake(ICON_SIDE, ICON_SIDE)));
    XCTAssertEqual(circle.layer.cornerRadius, ICON_SIDE / 2);
  }
}

@end
