#import "SceneDelegate.h"

#import "AltoScreenView.h"
#import "AltoViewController.h"

#include "FrameBufferScreen.hpp"
#include "display/FrameBuffer.hpp"

#include <memory>

@implementation SceneDelegate {
  std::unique_ptr<FrameBuffer>       _frame;
  std::unique_ptr<FrameBufferScreen> _screen;
}

@synthesize window = _window;

- (void)scene:(UIScene*)scene
    willConnectToSession:(UISceneSession*)session
                 options:(UISceneConnectionOptions*)connectionOptions {
  _frame  = std::make_unique<FrameBuffer>();
  _screen = std::make_unique<FrameBufferScreen>(_frame.get());
  AltoScreenView* screenView     = [[AltoScreenView alloc] initWithScreen:_screen.get()];
  self.window                    = [[UIWindow alloc] initWithWindowScene:(UIWindowScene*)scene];
  self.window.rootViewController = [[AltoViewController alloc] initWithScreenView:screenView];
  [self.window makeKeyAndVisible];
  [screenView showFrame];
}

@end
