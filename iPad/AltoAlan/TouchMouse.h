#import <UIKit/UIKit.h>

@class AltoScreenView;

class InputDevices_iPad;

@interface TouchMouse : NSObject

- (instancetype)initWithScreenView:(AltoScreenView*)screenView input:(InputDevices_iPad*)input NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;

- (void)fingerDragged:(UIPanGestureRecognizer*)pan;

- (void)fingerTapped:(UITapGestureRecognizer*)tap;

- (void)fingersPinched:(UIPinchGestureRecognizer*)pinch;

@end
