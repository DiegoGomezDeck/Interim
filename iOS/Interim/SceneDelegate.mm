#import "SceneDelegate.h"

#import "InterimBundle.hpp"
#import "Interim_iOS.hpp"
#import "AltoViewController.h"
#import "HostAddressAlert.h"
#import "PointerMouse.h"
#import "RunListViewController.h"

#include "Room.hpp"
#include "RunCatalogue.hpp"
#include "files/LocalResourceFiles.hpp"
#include "files/RunFolderFiles.hpp"
#include "session/DeviceRandomSource.hpp"
#include "session/HostAddressProposal.hpp"

#include <memory>

static const NSInteger ALTO_FRAMES_PER_SECOND = 60;
static const CGSize    SMALLEST_PAGE          = { 375, 375 };

@interface SceneDelegate () <RunListDelegate, AltoViewControllerDelegate, HostAddressAlertListener>
@end

@implementation SceneDelegate {
  std::unique_ptr<RunFolderFiles> _runFolder;
  std::unique_ptr<RunCatalogue>   _catalogue;
  LocalResourceFiles              _files;
  std::unique_ptr<Interim_iOS>    _interim;
  PointerMouse*                   _pointerMouse;
  CADisplayLink*                  _displayLink;
  DeviceRandomSource              _random;
  HostAddressAlert*               _hostAddressAlert;
  int                             _cabledRun;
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
  const Run& run = _catalogue->run(index);
  if (!run.isOnUDPCable()) {
    [self start:run];
    return;
  }
  _cabledRun        = index;
  _hostAddressAlert = [[HostAddressAlert alloc] initWithProposal:HostAddressProposal::of(run, &_random) listener:self];
  [runList presentViewController:_hostAddressAlert.controller animated:YES completion:nil];
}

- (void)hostAddressAlert:(HostAddressAlert*)alert didChoose:(int)hostAddress {
  _hostAddressAlert = nil;
  [self start:_catalogue->run(_cabledRun).onHostAddress(hostAddress)];
}

- (void)start:(const Run&)run {
  _interim                       = std::make_unique<Interim_iOS>(InterimBundle::promFolder(), Room(run), InterimBundle::restrictedFolder());
  AltoViewController* alto       = [[AltoViewController alloc] initWithScreenView:_interim->screenView() panelInfoView:_interim->panelInfoView()
                                                                     printTrayView:_interim->printTrayView() input:_interim->input()];
  alto.delegate                  = self;
  [alto offerCommandsOf:run];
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
