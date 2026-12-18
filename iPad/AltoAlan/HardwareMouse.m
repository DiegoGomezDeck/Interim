#import "HardwareMouse.h"

@import GameController;

@implementation HardwareMouse {
  __weak id<HardwareMouseListener> _listener;
}

- (instancetype)initWithListener:(id<HardwareMouseListener>)listener {
  self = [super init];
  if (self) {
    _listener = listener;
    for (GCMouse* mouse in GCMouse.mice) {
      [self listenToMouse:mouse];
    }
    [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(mouseDidConnect:) name:GCMouseDidConnectNotification object:nil];
    [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(mouseDidDisconnect:) name:GCMouseDidDisconnectNotification object:nil];
  }
  return self;
}

- (void)mouseDidConnect:(NSNotification*)notification {
  [self listenToMouse:notification.object];
}

- (void)mouseDidDisconnect:(NSNotification*)notification {
  [_listener mouseLeftButtonPressed:NO];
  [_listener mouseMiddleButtonPressed:NO];
  [_listener mouseRightButtonPressed:NO];
}

- (void)listenToMouse:(GCMouse*)mouse {
  __weak id<HardwareMouseListener> listener = _listener;
  GCMouseInput*                    input    = mouse.mouseInput;
  input.mouseMovedHandler = ^(GCMouseInput* moved, float right, float up) {
    [listener mouseMovedByX:right y:-up];
  };
  input.leftButton.pressedChangedHandler = ^(GCControllerButtonInput* button, float value, BOOL pressed) {
    [listener mouseLeftButtonPressed:pressed];
  };
  input.middleButton.pressedChangedHandler = ^(GCControllerButtonInput* button, float value, BOOL pressed) {
    [listener mouseMiddleButtonPressed:pressed];
  };
  input.rightButton.pressedChangedHandler = ^(GCControllerButtonInput* button, float value, BOOL pressed) {
    [listener mouseRightButtonPressed:pressed];
  };
}

@end
