#import "AppDelegate.h"

#import "SceneDelegate.h"

@implementation AppDelegate

- (UISceneConfiguration*)application:(UIApplication*)application
    configurationForConnectingSceneSession:(UISceneSession*)sceneSession
                                   options:(UISceneConnectionOptions*)options {
  UISceneConfiguration* configuration = [UISceneConfiguration configurationWithName:nil sessionRole:sceneSession.role];
  configuration.delegateClass = [SceneDelegate class];
  return configuration;
}

@end
