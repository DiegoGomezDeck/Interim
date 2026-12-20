#import "SceneDelegate.h"

#import "InterimBundle.hpp"
#import "Interim_iOS.hpp"
#import "AltoViewController.h"
#import "PointerMouse.h"
#import "RunListViewController.h"

#include "RunCatalogue.hpp"
#include "files/LocalResourceFiles.hpp"
#include "files/RunFolderFiles.hpp"

#include <memory>

static const NSInteger ALTO_FRAMES_PER_SECOND = 60;
static const CGSize    SMALLEST_PAGE          = { 375, 375 };

@interface SceneDelegate () <RunListDelegate, AltoViewControllerDelegate>
@end

@implementation SceneDelegate {
  std::unique_ptr<RunFolderFiles> _runFolder;
  std::unique_ptr<RunCatalogue>   _catalogue;
  LocalResourceFiles              _files;
  std::unique_ptr<Interim_iOS>    _interim;
  PointerMouse*                   _pointerMouse;
  CADisplayLink*                  _displayLink;
}

@synthesize window = _window;

- (void)scene:(UIScene*)scene
    willConnectToSession:(UISceneSession*)session
                 options:(UISceneConnectionOptions*)connectionOptions {
  _runFolder  = std::make_unique<RunFolderFiles>(InterimBundle::runFolder());
  _catalogue  = std::make_unique<RunCatalogue>(_runFolder.get());
  UIWindowScene* windowScene               = (UIWindowScene*) scene;
  windowScene.sizeRestrictions.minimumSize = SMALLEST_PAGE;
  self.window                              = [[UIWindow alloc] initWithWindowScene:windowScene];
  [self showRunList];
  [self.window makeKeyAndVisible];
}

- (void)showRunList {
  RunListViewController* runList = [[RunListViewController alloc] initWithCatalogue:_catalogue.get()
                                                                          restricted:InterimBundle::restrictedFolder()
                                                                               files:&_files
                                                                            delegate:self];
  self.window.rootViewController = [[UINavigationController alloc] initWithRootViewController:runList];
}

- (void)runList:(RunListViewController*)runList didChooseRunAt:(int)index {
  _interim                       = std::make_unique<Interim_iOS>(InterimBundle::promFolder(), _catalogue->run(index), InterimBundle::restrictedFolder());
  AltoViewController* alto       = [[AltoViewController alloc] initWithScreenView:_interim->screenView() infoView:_interim->infoView() panelInfoView:_interim->panelInfoView() input:_interim->input()];
  alto.delegate                  = self;
  [alto offerCommandsOf:_catalogue->run(index)];
  self.window.rootViewController = alto;
  _pointerMouse                  = [[PointerMouse alloc] initWithPage:alto.view screenView:_interim->screenView() pointer:_interim->pointer()];
  _displayLink                   = [CADisplayLink displayLinkWithTarget:self selector:@selector(step)];
  _displayLink.preferredFramesPerSecond = ALTO_FRAMES_PER_SECOND;
  [_displayLink addToRunLoop:NSRunLoop.mainRunLoop forMode:NSRunLoopCommonModes];
}

- (void)altoViewControllerDidAskForRuns:(AltoViewController*)controller {
  [_displayLink invalidate];
  _displayLink  = nil;
  [_pointerMouse dropThePointer];
  [controller dropTheInput];
  _pointerMouse = nil;
  [self showRunList];
  _interim = nullptr;
}

- (void)sceneDidDisconnect:(UIScene*)scene {
  [_displayLink invalidate];
}

- (void)step {
  _interim->step();
}

@end
