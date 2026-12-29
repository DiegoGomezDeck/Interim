#import "AppDelegate.h"

#import "MonitorSceneDelegate.h"
#import "SceneDelegate.h"

@implementation AppDelegate

- (UISceneConfiguration*)application:(UIApplication*)application
    configurationForConnectingSceneSession:(UISceneSession*)sceneSession
                                   options:(UISceneConnectionOptions*)options {
  UISceneConfiguration* configuration = [UISceneConfiguration configurationWithName:nil sessionRole:sceneSession.role];
  configuration.delegateClass = [self delegateClassFor:sceneSession.role];
  return configuration;
}

- (Class)delegateClassFor:(UISceneSessionRole)role {
  return [role isEqualToString:UIWindowSceneSessionRoleExternalDisplayNonInteractive] ? MonitorSceneDelegate.class : SceneDelegate.class;
}

@end
