#import "MonitorSceneDelegate.h"

#import "MonitorViewController.h"

@implementation MonitorSceneDelegate {
  MonitorViewController* _monitor;
}

@synthesize window = _window;

- (void)scene:(UIScene*)scene
    willConnectToSession:(UISceneSession*)session
                 options:(UISceneConnectionOptions*)connectionOptions {
#ifdef __IPHONE_27_0
  if (@available(iOS 27.0, *)) {
    MonitorViewController* monitor = connectionOptions.sceneAccessoryUserInfo;
    self.window                    = [[UIWindow alloc] initWithWindowScene:(UIWindowScene*) scene];
    self.window.rootViewController = monitor;
    self.window.hidden             = NO;
    [self monitorShows:monitor];
  }
#endif
}

- (void)monitorShows:(MonitorViewController*)monitor {
  _monitor                                          = monitor;
  UIApplication.sharedApplication.idleTimerDisabled = YES;
}

- (void)sceneDidDisconnect:(UIScene*)scene {
  UIApplication.sharedApplication.idleTimerDisabled = NO;
  self.window.rootViewController                    = nil;
  self.window                                       = nil;
  [_monitor monitorIsGone];
  _monitor = nil;
}

@end
