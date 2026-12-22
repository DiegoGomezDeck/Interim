#import <UIKit/UIKit.h>

#include <memory>

@class AltoScreenView;

class InputDevices_iOS;

@interface TouchMouse : NSObject

- (instancetype)initWithScreenView:(AltoScreenView*)screenView input:(std::shared_ptr<InputDevices_iOS>)input NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;

- (void)fingerDragged:(UIPanGestureRecognizer*)pan;

- (void)fingerTapped:(UITapGestureRecognizer*)tap;

- (void)fingersPinched:(UIPinchGestureRecognizer*)pinch;

- (void)followScreenView:(AltoScreenView*)screenView;

@end
