#import "SceneAccessoryMonitor.h"

#import "MonitorSceneDelegate.h"
#import "MonitorViewController.h"

#ifdef __IPHONE_27_0

@implementation SceneAccessoryMonitor {
  id _registration;
}

- (instancetype)initWithController:(UIViewController*)controller monitor:(MonitorViewController*)monitor {
  self = [super init];
  if (self) {
    if (@available(iOS 27.0, *)) {
      UISceneConfiguration* configuration = [UISceneConfiguration configurationWithName:nil sessionRole:UIWindowSceneSessionRoleExternalDisplayNonInteractive];
      configuration.delegateClass = MonitorSceneDelegate.class;
      UISceneAccessory*             accessory    = [UISceneAccessory externalNonInteractiveSceneAccessoryWithConfiguration:configuration userInfo:monitor];
      UISceneAccessoryRegistration* registration = [controller registerSceneAccessory:accessory];
      registration.enabled = NO;
      _registration        = registration;
    }
  }
  return self;
}

- (BOOL)isAvailable {
  if (@available(iOS 27.0, *)) {
    return ((UISceneAccessoryRegistration*) _registration).isAvailable;
  }
  return NO;
}

- (BOOL)isTaken {
  if (@available(iOS 27.0, *)) {
    return ((UISceneAccessoryRegistration*) _registration).isEnabled;
  }
  return NO;
}

- (void)setIsTaken:(BOOL)isTaken {
  if (@available(iOS 27.0, *)) {
    ((UISceneAccessoryRegistration*) _registration).enabled = isTaken;
  }
}

@end

#else

@implementation SceneAccessoryMonitor

@synthesize isTaken = _isTaken;

- (instancetype)initWithController:(UIViewController*)controller monitor:(MonitorViewController*)monitor {
  return [super init];
}

- (BOOL)isAvailable {
  return NO;
}

@end

#endif
