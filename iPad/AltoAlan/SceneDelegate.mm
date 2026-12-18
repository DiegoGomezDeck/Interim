#import "SceneDelegate.h"

#import "AltoAlanBundle.hpp"
#import "AltoAlan_iPad.hpp"
#import "AltoViewController.h"
#import "PointerMouse.h"
#import "RunListViewController.h"

#include "RunCatalogue.hpp"
#include "files/LocalResourceFiles.hpp"
#include "files/RunFolderFiles.hpp"

#include <memory>

static const NSInteger ALTO_FRAMES_PER_SECOND = 60;

@interface SceneDelegate () <RunListDelegate, AltoViewControllerDelegate>
@end

@implementation SceneDelegate {
  std::unique_ptr<RunFolderFiles> _runFolder;
  std::unique_ptr<RunCatalogue>   _catalogue;
  LocalResourceFiles              _files;
  std::unique_ptr<AltoAlan_iPad>  _altoAlan;
  PointerMouse*                   _pointerMouse;
  CADisplayLink*                  _displayLink;
}

@synthesize window = _window;

- (void)scene:(UIScene*)scene
    willConnectToSession:(UISceneSession*)session
                 options:(UISceneConnectionOptions*)connectionOptions {
  _runFolder  = std::make_unique<RunFolderFiles>(AltoAlanBundle::runFolder());
  _catalogue  = std::make_unique<RunCatalogue>(_runFolder.get());
  self.window = [[UIWindow alloc] initWithWindowScene:(UIWindowScene*)scene];
  [self showRunList];
  [self.window makeKeyAndVisible];
}

- (void)showRunList {
  RunListViewController* runList = [[RunListViewController alloc] initWithCatalogue:_catalogue.get()
                                                                          restricted:AltoAlanBundle::restrictedFolder()
                                                                               files:&_files
                                                                            delegate:self];
  self.window.rootViewController = [[UINavigationController alloc] initWithRootViewController:runList];
}

- (void)runList:(RunListViewController*)runList didChooseRunAt:(int)index {
  _altoAlan                      = std::make_unique<AltoAlan_iPad>(AltoAlanBundle::promFolder(), _catalogue->run(index), AltoAlanBundle::restrictedFolder());
  AltoViewController* alto       = [[AltoViewController alloc] initWithScreenView:_altoAlan->screenView() infoView:_altoAlan->infoView() panelInfoView:_altoAlan->panelInfoView() input:_altoAlan->input()];
  alto.delegate                  = self;
  self.window.rootViewController = alto;
  _pointerMouse                  = [[PointerMouse alloc] initWithPage:alto.view screenView:_altoAlan->screenView() pointer:_altoAlan->pointer()];
  _displayLink                   = [CADisplayLink displayLinkWithTarget:self selector:@selector(step)];
  _displayLink.preferredFramesPerSecond = ALTO_FRAMES_PER_SECOND;
  [_displayLink addToRunLoop:NSRunLoop.mainRunLoop forMode:NSRunLoopCommonModes];
}

- (void)altoViewControllerDidAskForRuns:(AltoViewController*)controller {
  [_displayLink invalidate];
  _displayLink  = nil;
  _pointerMouse = nil;
  [self showRunList];
  _altoAlan = nullptr;
}

- (void)sceneDidDisconnect:(UIScene*)scene {
  [_displayLink invalidate];
}

- (void)step {
  _altoAlan->step();
}

@end
