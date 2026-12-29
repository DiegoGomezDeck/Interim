#import "MonitorSceneDelegate.h"
#import "MonitorViewController.h"

#import <XCTest/XCTest.h>

#include "panels/MonitorChoice.hpp"

static const CGRect MONITOR_PAGE = { { 0, 0 }, { 1920, 1080 } };

@interface MonitorViewControllerTests : XCTestCase
@end

@implementation MonitorViewControllerTests {
  MonitorViewController* _monitor;
  UIView*                _altos;
}

- (void)setUp {
  _monitor            = [[MonitorViewController alloc] initWithNibName:nil bundle:nil];
  _altos              = [[UIView alloc] initWithFrame:CGRectZero];
  _monitor.view.frame = MONITOR_PAGE;
  [_monitor showAltos:_altos];
}

- (CGPoint)onTheMonitor:(CGPoint)point {
  return [_altos convertPoint:point toView:_monitor.view];
}

- (void)turnTo:(size_t)choice {
  [_monitor turnTo:MonitorChoice::all()[choice]];
  [_monitor.view layoutIfNeeded];
}

- (void)check:(CGPoint)point isAt:(CGPoint)expected {
  const CGPoint shown = [self onTheMonitor:point];
  XCTAssertEqualWithAccuracy(shown.x, expected.x, 0.001);
  XCTAssertEqualWithAccuracy(shown.y, expected.y, 0.001);
}

- (void)testFillsAMonitorThatIsNotTurned {
  [self turnTo:3];
  XCTAssertTrue(CGSizeEqualToSize(_altos.bounds.size, MONITOR_PAGE.size));
  [self check:CGPointZero isAt:CGPointZero];
}

- (void)testStartsAtTheBottomLeftOfAMonitorTurnedClockwiseWhichIsThenItsTopLeft {
  [self turnTo:1];
  XCTAssertTrue(CGSizeEqualToSize(_altos.bounds.size, CGSizeMake(1080, 1920)));
  [self check:CGPointZero isAt:CGPointMake(0, 1080)];
  [self check:CGPointMake(1080, 0) isAt:CGPointZero];
}

- (void)testStartsAtTheTopRightOfAMonitorTurnedCounterclockwiseWhichIsThenItsTopLeft {
  [self turnTo:2];
  XCTAssertTrue(CGSizeEqualToSize(_altos.bounds.size, CGSizeMake(1080, 1920)));
  [self check:CGPointZero isAt:CGPointMake(1920, 0)];
  [self check:CGPointMake(1080, 0) isAt:CGPointMake(1920, 1080)];
}

- (void)testTheDeviceStaysAwakeWhileTheMonitorShowsTheAltosAndTellsWhenItIsGone {
  __block int           timesGone = 0;
  MonitorSceneDelegate* scene     = [[MonitorSceneDelegate alloc] init];
  _monitor.whenGone = ^{
    timesGone++;
  };
  [scene monitorShows:_monitor];
  XCTAssertTrue(UIApplication.sharedApplication.idleTimerDisabled);
  XCTAssertEqual(timesGone, 0);
  [scene sceneDidDisconnect:(UIScene*) UIApplication.sharedApplication.connectedScenes.anyObject];
  XCTAssertFalse(UIApplication.sharedApplication.idleTimerDisabled);
  XCTAssertEqual(timesGone, 1);
}

@end
