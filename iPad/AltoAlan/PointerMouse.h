#import <UIKit/UIKit.h>

@class AltoScreenView;

class HostPointer;

@interface PointerMouse : UIGestureRecognizer

- (instancetype)initWithScreenView:(AltoScreenView*)screenView pointer:(HostPointer*)pointer NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithTarget:(id)target action:(SEL)action NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)pointerHovered:(UIHoverGestureRecognizer*)hover;

@end
