#import "SceneDelegate.h"

#import "AltoAlanBundle.hpp"
#import "AltoAlan_iPad.hpp"
#import "AltoViewController.h"

#include "RunJSON.hpp"
#include "files/RunFolderFiles.hpp"

#include <memory>

static const NSInteger   ALTO_FRAMES_PER_SECOND = 60;
static const char* const XMSMALL_RUN            = "xmsmall.json";

@implementation SceneDelegate {
  std::unique_ptr<AltoAlan_iPad> _altoAlan;
  CADisplayLink*                 _displayLink;
}

@synthesize window = _window;

- (void)scene:(UIScene*)scene
    willConnectToSession:(UISceneSession*)session
                 options:(UISceneConnectionOptions*)connectionOptions {
  _altoAlan                      = std::make_unique<AltoAlan_iPad>(AltoAlanBundle::promFolder(), RunJSON::read(XMSMALL_RUN, RunFolderFiles(AltoAlanBundle::runFolder()).text(XMSMALL_RUN)), AltoAlanBundle::restrictedFolder());
  self.window                    = [[UIWindow alloc] initWithWindowScene:(UIWindowScene*)scene];
  self.window.rootViewController = [[AltoViewController alloc] initWithScreenView:_altoAlan->screenView() input:_altoAlan->input()];
  [self.window makeKeyAndVisible];
  _displayLink = [CADisplayLink displayLinkWithTarget:self selector:@selector(step)];
  _displayLink.preferredFramesPerSecond = ALTO_FRAMES_PER_SECOND;
  [_displayLink addToRunLoop:NSRunLoop.mainRunLoop forMode:NSRunLoopCommonModes];
}

- (void)sceneDidDisconnect:(UIScene*)scene {
  [_displayLink invalidate];
}

- (void)step {
  _altoAlan->step();
}

@end
