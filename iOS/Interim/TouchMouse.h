#import <UIKit/UIKit.h>

@class AltoScreenView;

class InputDevices_iOS;

@interface TouchMouse : NSObject

- (instancetype)initWithScreenView:(AltoScreenView*)screenView input:(InputDevices_iOS*)input NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;

- (void)fingerDragged:(UIPanGestureRecognizer*)pan;

- (void)fingerTapped:(UITapGestureRecognizer*)tap;

- (void)fingersPinched:(UIPinchGestureRecognizer*)pinch;

- (void)followScreenView:(AltoScreenView*)screenView;

@end
