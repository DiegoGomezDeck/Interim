#import "AltoViewController.h"
#import "EdgePanelsController.h"
#import "InterimBundle.hpp"
#import "KeyboardPanelView.h"
#import "RoomScreensView.h"
#import "RunListViewController.h"

#import <XCTest/XCTest.h>

#include "RunCatalogue.hpp"
#include "files/RunFolderFiles.hpp"
#include "panels/Edge.hpp"
#include "room/RoomCatalogue.hpp"

#include <string>

static const std::string TWO_STATIONS = "two-stations.json";
static const std::string XMSMALL      = "xmsmall.json";
static const int         NOT_THERE    = -1;

@interface SceneDelegateTests : XCTestCase
@end

@implementation SceneDelegateTests {
  UIWindowScene* _scene;
}

- (void)setUp {
  _scene = (UIWindowScene*) UIApplication.sharedApplication.connectedScenes.anyObject;
}

- (void)tearDown {
  if ([[self shownController] isKindOfClass:AltoViewController.class]) {
    [(id<AltoViewControllerDelegate>) _scene.delegate altoViewControllerDidAskForRuns:[self alto]];
  }
}

- (UIViewController*)shownController {
  return ((id<UIWindowSceneDelegate>) _scene.delegate).window.rootViewController;
}

- (AltoViewController*)alto {
  return (AltoViewController*) [self shownController];
}

- (void)openTheRun:(const std::string&)file {
  const RunFolderFiles folder(InterimBundle::runFolder());
  const RunCatalogue   runs(&folder);
  int                  chosen = NOT_THERE;
  for (int index = 0; index < runs.size(); index++) {
    chosen = runs.run(index).file() == file ? index : chosen;
  }
  [(id<RunListDelegate>) _scene.delegate runList:nil didChooseRunAt:chosen];
}

- (void)openTheRoom:(const std::string&)file {
  const RunFolderFiles folder(InterimBundle::roomFolder());
  const RoomCatalogue  rooms(&folder);
  int                  chosen = NOT_THERE;
  for (int index = 0; index < rooms.size(); index++) {
    chosen = rooms.file(index) == file ? index : chosen;
  }
  [(id<RunListDelegate>) _scene.delegate runList:nil didChooseRoomAt:chosen];
}

- (UIView*)viewOfClass:(Class)viewClass in:(UIView*)view {
  for (UIView* subview in view.subviews) {
    if ([subview isKindOfClass:viewClass]) {
      return subview;
    }
  }
  return nil;
}

- (RoomScreensView*)roomScreens {
  return (RoomScreensView*) [self viewOfClass:RoomScreensView.class in:[self alto].view];
}

- (UIButton*)typeButton {
  [[self alto].view layoutIfNeeded];
  return ((KeyboardPanelView*) [self viewOfClass:KeyboardPanelView.class in:[[self alto].panels panelAtEdge:Edge::BOTTOM]]).typeButton;
}

- (void)testOpensARunAsARoomOfOneAlto {
  [self openTheRun:XMSMALL];
  XCTAssertTrue([[self shownController] isKindOfClass:AltoViewController.class]);
  XCTAssertEqual([self roomScreens].titleViews.count, 1u);
  XCTAssertFalse([self roomScreens].hasOverview);
}

- (void)testOpensARoomWithEveryAltoOfIt {
  [self openTheRoom:TWO_STATIONS];
  XCTAssertTrue([[self shownController] isKindOfClass:AltoViewController.class]);
  XCTAssertEqual([self roomScreens].titleViews.count, 2u);
  XCTAssertTrue([self roomScreens].hasOverview);
}

- (void)testOffersTypeForTheFocusedAltoOfARoomAndNotInItsOverview {
  [self openTheRoom:TWO_STATIONS];
  UIButton* type = [self typeButton];
  XCTAssertNotNil(type);
  XCTAssertTrue(type.hidden);
  [[self roomScreens] focusMachine:1];
  XCTAssertFalse(type.hidden);
  [[self roomScreens] showOverview];
  XCTAssertTrue(type.hidden);
}

- (void)testShowsTheListAgainWhenTheUserAsksForTheRuns {
  [self openTheRun:XMSMALL];
  [(id<AltoViewControllerDelegate>) _scene.delegate altoViewControllerDidAskForRuns:[self alto]];
  UINavigationController* navigation = (UINavigationController*) [self shownController];
  XCTAssertTrue([navigation isKindOfClass:UINavigationController.class]);
  XCTAssertTrue([navigation.topViewController isKindOfClass:RunListViewController.class]);
}

@end
