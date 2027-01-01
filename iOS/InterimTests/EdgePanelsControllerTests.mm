#import "EdgePanelView.h"
#import "EdgePanelsController.h"
#import "LobbyPalette.h"

#import <XCTest/XCTest.h>

#include "panels/Edge.hpp"
#include "panels/EdgePanels.hpp"

static const CGRect  IPAD_11_PRO_PAGE = { { 0, 0 }, { 834, 1194 } };
static const CGFloat BUTTONS          = 200;
static const CGFloat INFO             = 360;
static const CGPoint AT_RIGHT_EDGE    = { 830, 600 };
static const CGPoint ON_THE_PANEL     = { 650, 600 };
static const CGPoint MID_PAGE         = { 400, 600 };
static const CGPoint LEFTWARDS        = { -100, 0 };
static const CGPoint RIGHTWARDS       = { 100, 0 };

@interface PageWithSafeArea : UIView
@end

@implementation PageWithSafeArea

- (UIEdgeInsets)safeAreaInsets {
  return UIEdgeInsetsMake(24, 0, 20, 0);
}

@end

@interface EdgePanelsControllerTests : XCTestCase
@end

@implementation EdgePanelsControllerTests {
  UIView*               _page;
  UIView*               _content;
  EdgePanelsController* _panels;
}

- (void)setUp {
  _page    = [[UIView alloc] initWithFrame:IPAD_11_PRO_PAGE];
  _content = [[UIView alloc] initWithFrame:CGRectZero];
  _panels  = [[EdgePanelsController alloc] initWithPage:_page];
  [_panels addPanel:_content atEdge:Edge::RIGHT thickness:BUTTONS];
}

- (void)testHidesItsPanelsPastTheEdgesOfThePageAndLeavesAllThePageFreeAtFirst {
  XCTAssertFalse([_panels isOpenAtEdge:Edge::RIGHT]);
  [self checkRect:[_panels panelAtEdge:Edge::RIGHT].frame is:CGRectMake(834, 0, 200, 1194)];
  [self checkRect:_panels.freeRect is:IPAD_11_PRO_PAGE];
}

- (void)testShowsThePanelOfTheEdgeASwipeComesInFrom {
  XCTAssertTrue([_panels swipeFrom:AT_RIGHT_EDGE by:LEFTWARDS]);
  XCTAssertTrue([_panels isOpenAtEdge:Edge::RIGHT]);
  [self checkRect:[_panels panelAtEdge:Edge::RIGHT].frame is:CGRectMake(634, 0, 200, 1194)];
  [self checkRect:_panels.freeRect is:CGRectMake(0, 0, 634, 1194)];
}

- (void)testShowsThePanelOfAnEdgeWhenAskedTo {
  [_panels openAtEdge:Edge::RIGHT];
  XCTAssertTrue([_panels isOpenAtEdge:Edge::RIGHT]);
  [self checkRect:[_panels panelAtEdge:Edge::RIGHT].frame is:CGRectMake(634, 0, 200, 1194)];
  [self checkRect:_panels.freeRect is:CGRectMake(0, 0, 634, 1194)];
}

- (void)testHidesAnOpenPanelSwipedBackTowardsItsEdge {
  [_panels swipeFrom:AT_RIGHT_EDGE by:LEFTWARDS];
  XCTAssertTrue([_panels swipeFrom:ON_THE_PANEL by:RIGHTWARDS]);
  XCTAssertFalse([_panels isOpenAtEdge:Edge::RIGHT]);
  [self checkRect:[_panels panelAtEdge:Edge::RIGHT].frame is:CGRectMake(834, 0, 200, 1194)];
}

- (void)testHidesAnOpenPanelOnATapOfItsButton {
  UIButton* button = [UIButton buttonWithType:UIButtonTypeClose];
  [_panels closeAtEdge:Edge::RIGHT onTapOf:button];
  [_panels openAtEdge:Edge::RIGHT];
  [button sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertFalse([_panels isOpenAtEdge:Edge::RIGHT]);
  [self checkRect:[_panels panelAtEdge:Edge::RIGHT].frame is:CGRectMake(834, 0, 200, 1194)];
  [self checkRect:_panels.freeRect is:IPAD_11_PRO_PAGE];
}

- (void)testLeavesTheSwipesAwayFromTheEdgesToTheTouchMouse {
  XCTAssertFalse([_panels swipeFrom:MID_PAGE by:LEFTWARDS]);
  XCTAssertFalse([_panels isOpenAtEdge:Edge::RIGHT]);
}

- (void)testResizesAPanelAndLaysItOutAgainInThePage {
  [_panels openAtEdge:Edge::RIGHT];
  [_panels resizePanelAtEdge:Edge::RIGHT thickness:150];
  XCTAssertTrue([_panels isOpenAtEdge:Edge::RIGHT]);
  [self checkRect:[_panels panelAtEdge:Edge::RIGHT].frame is:CGRectMake(684, 0, 150, 1194)];
  [self checkRect:_panels.freeRect is:CGRectMake(0, 0, 684, 1194)];
}

- (void)testLaysAPanelAlongAnotherEdgeOfThePage {
  [_panels openAtEdge:Edge::RIGHT];
  [_panels layPanelAtEdge:Edge::RIGHT along:Edge::BOTTOM];
  [self checkRect:[_panels panelAtEdge:Edge::RIGHT].frame is:CGRectMake(0, 994, 834, 200)];
}

- (void)testPutsThePanelContentBesideItsGrip {
  [_panels swipeFrom:AT_RIGHT_EDGE by:LEFTWARDS];
  UIView* panel = [_panels panelAtEdge:Edge::RIGHT];
  [panel layoutIfNeeded];
  [self checkRect:_content.frame is:CGRectMake(EdgePanels::GRIP, 0, BUTTONS - EdgePanels::GRIP, 1194)];
}

- (void)testListensToSwipesFromTheEdgeOfEachPanelAndOnItsGrip {
  UIScreenEdgePanGestureRecognizer* edgeSwipe = [self edgeSwipe];
  XCTAssertNotNil(edgeSwipe);
  XCTAssertEqual(edgeSwipe.edges, UIRectEdgeRight);
  NSUInteger gripSwipes = 0;
  for (UIView* view in [_panels panelAtEdge:Edge::RIGHT].subviews) {
    gripSwipes += view.gestureRecognizers.count;
  }
  XCTAssertEqual(gripSwipes, 1u);
}

- (void)testLeavesTheFingersOnAnOpenPanelToItsButtonsAndToTheTouchMouse {
  UIScreenEdgePanGestureRecognizer* edgeSwipe = [self edgeSwipe];
  UITouch*                          finger    = [[UITouch alloc] init];
  XCTAssertTrue([edgeSwipe.delegate gestureRecognizer:edgeSwipe shouldReceiveTouch:finger]);
  [_panels swipeFrom:AT_RIGHT_EDGE by:LEFTWARDS];
  XCTAssertFalse([edgeSwipe.delegate gestureRecognizer:edgeSwipe shouldReceiveTouch:finger]);
}

- (void)testLeavesTheDragsOfThePointerFromAnEdgeToTheAltoMouse {
  XCTAssertEqualObjects([self edgeSwipe].allowedTouchTypes, @[ @(UITouchTypeDirect) ]);
}

- (void)testLetsThePointerHoverWithoutWaitingForASwipe {
  UIScreenEdgePanGestureRecognizer* edgeSwipe = [self edgeSwipe];
  XCTAssertFalse([edgeSwipe.delegate gestureRecognizer:edgeSwipe shouldBeRequiredToFailByGestureRecognizer:[[UIHoverGestureRecognizer alloc] init]]);
  XCTAssertTrue([edgeSwipe.delegate gestureRecognizer:edgeSwipe shouldBeRequiredToFailByGestureRecognizer:[[UIPanGestureRecognizer alloc] init]]);
}

- (void)testSlidesThePanelInWithAnAnimation {
  UIWindowScene* scene  = (UIWindowScene*) UIApplication.sharedApplication.connectedScenes.anyObject;
  UIWindow*      window = [[UIWindow alloc] initWithWindowScene:scene];
  window.hidden = NO;
  [window addSubview:_page];
  [_page layoutIfNeeded];
  [_panels swipeFrom:AT_RIGHT_EDGE by:LEFTWARDS];
  XCTAssertGreaterThan([_panels panelAtEdge:Edge::RIGHT].layer.animationKeys.count, 0u);
  window.hidden = YES;
}

- (void)testShowsAnOverlayPanelOverThePageItLeavesFree {
  UIView*               page   = [[UIView alloc] initWithFrame:IPAD_11_PRO_PAGE];
  EdgePanelsController* panels = [[EdgePanelsController alloc] initWithPage:page];
  [panels addOverlayPanel:[[UIView alloc] initWithFrame:CGRectZero] atEdge:Edge::RIGHT thickness:BUTTONS];
  [panels openAtEdge:Edge::RIGHT];
  [self checkRect:[panels panelAtEdge:Edge::RIGHT].frame is:CGRectMake(634, 0, 200, 1194)];
  [self checkRect:panels.freeRect is:IPAD_11_PRO_PAGE];
}

- (void)testHoldsAnOverlayPanelBesideTheRoomAgainstTheSwipesUntilItIsReleased {
  UIView*               page   = [[UIView alloc] initWithFrame:IPAD_11_PRO_PAGE];
  EdgePanelsController* panels = [[EdgePanelsController alloc] initWithPage:page];
  [panels addOverlayPanel:[[UIView alloc] initWithFrame:CGRectZero] atEdge:Edge::RIGHT thickness:BUTTONS];
  [panels holdPanelAtEdge:Edge::RIGHT besideTheRoom:YES];
  [panels openAtEdge:Edge::RIGHT];
  [self checkRect:panels.freeRect is:CGRectMake(0, 0, 634, 1194)];
  XCTAssertFalse([panels swipeFrom:ON_THE_PANEL by:RIGHTWARDS]);
  [panels releasePanelAtEdge:Edge::RIGHT];
  [self checkRect:panels.freeRect is:IPAD_11_PRO_PAGE];
  XCTAssertTrue([panels swipeFrom:ON_THE_PANEL by:RIGHTWARDS]);
}

- (void)testShowsTheScreenThroughAnOverlayPanel {
  UIView*               page   = [[UIView alloc] initWithFrame:IPAD_11_PRO_PAGE];
  EdgePanelsController* panels = [[EdgePanelsController alloc] initWithPage:page];
  [panels addOverlayPanel:[[UIView alloc] initWithFrame:CGRectZero] atEdge:Edge::LEFT thickness:BUTTONS];
  UIView* panel = [panels panelAtEdge:Edge::LEFT];
  XCTAssertEqual(CGColorGetAlpha(panel.backgroundColor.CGColor), 0);
  XCTAssertEqualWithAccuracy(CGColorGetAlpha(panel.subviews.firstObject.backgroundColor.CGColor), 0.65, 0.001);
}

- (void)testIsBeigeUnderTheContentAndTheGripOfADockedPanel {
  EdgePanelView* panel = (EdgePanelView*) [_panels panelAtEdge:Edge::RIGHT];
  [_panels openAtEdge:Edge::RIGHT];
  [panel layoutIfNeeded];
  XCTAssertEqualObjects(panel.ground.backgroundColor, LobbyPalette.beige);
  XCTAssertNil(panel.grip.backgroundColor);
  [self checkRect:panel.ground.frame is:CGRectMake(0, 0, 200, 1194)];
}

- (void)testTakesTheBeigeOfADockedPanelToTheEdgesOfTheScreenButNotItsContent {
  PageWithSafeArea*     page    = [[PageWithSafeArea alloc] initWithFrame:IPAD_11_PRO_PAGE];
  UIView*               content = [[UIView alloc] initWithFrame:CGRectZero];
  EdgePanelsController* panels  = [[EdgePanelsController alloc] initWithPage:page];
  [panels addPanel:content atEdge:Edge::LEFT thickness:BUTTONS];
  [panels openAtEdge:Edge::LEFT];
  EdgePanelView* panel = (EdgePanelView*) [panels panelAtEdge:Edge::LEFT];
  [panel layoutIfNeeded];
  [self checkRect:panel.frame is:CGRectMake(0, 24, 200, 1150)];
  [self checkRect:panel.ground.frame is:CGRectMake(0, -24, 200, 1194)];
  [self checkRect:content.frame is:CGRectMake(0, 0, BUTTONS - EdgePanels::GRIP, 1150)];
}

- (void)testShowsNothingOfAClosedPanelOnThePageSoThatAScreenshotHasOnlyTheAltos {
  UIView* page = [[UIView alloc] initWithFrame:IPAD_11_PRO_PAGE];
  [self overlayInfoPanelOn:page];
  for (UIView* view in page.subviews) {
    XCTAssertFalse(CGRectIntersectsRect(view.frame, page.bounds), @"%@", NSStringFromCGRect(view.frame));
  }
}

- (void)testShowsABlackRimOnTheInnerEdgeOfAnOverlayPanelOnlyWhenThePanelsStandOut {
  UIView*               page   = [[UIView alloc] initWithFrame:IPAD_11_PRO_PAGE];
  EdgePanelsController* panels = [self overlayInfoPanelOn:page];
  EdgePanelView*        panel  = (EdgePanelView*) [panels panelAtEdge:Edge::RIGHT];
  XCTAssertTrue(panel.rim.hidden);
  [panels makePanelsStandOut];
  [panel layoutIfNeeded];
  XCTAssertFalse(panel.rim.hidden);
  XCTAssertEqualObjects(panel.rim.backgroundColor, UIColor.blackColor);
  [self checkRect:panel.rim.frame is:CGRectMake(0, 0, 2, 1194)];
}

- (void)testNeverShowsARimOnADockedPanel {
  EdgePanelView* panel = (EdgePanelView*) [_panels panelAtEdge:Edge::RIGHT];
  XCTAssertTrue(panel.rim.hidden);
  [_panels makePanelsStandOut];
  XCTAssertTrue(panel.rim.hidden);
}

- (EdgePanelsController*)overlayInfoPanelOn:(UIView*)page {
  EdgePanelsController* panels = [[EdgePanelsController alloc] initWithPage:page];
  [panels addOverlayPanel:[[UIView alloc] initWithFrame:CGRectZero] atEdge:Edge::RIGHT thickness:INFO];
  return panels;
}

- (UIScreenEdgePanGestureRecognizer*)edgeSwipe {
  for (UIGestureRecognizer* recognizer in _page.gestureRecognizers) {
    if ([recognizer isKindOfClass:UIScreenEdgePanGestureRecognizer.class]) {
      return (UIScreenEdgePanGestureRecognizer*) recognizer;
    }
  }
  return nil;
}

- (void)checkRect:(CGRect)rect is:(CGRect)expected {
  XCTAssertTrue(CGRectEqualToRect(rect, expected), @"%@ is not %@", NSStringFromCGRect(rect), NSStringFromCGRect(expected));
}

@end
