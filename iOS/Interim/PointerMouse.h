#import <UIKit/UIKit.h>

@class AltoScreenView;

class HostPointer;

@interface PointerMouse : UIGestureRecognizer

- (instancetype)initWithPage:(UIView*)page screenView:(AltoScreenView*)screenView pointer:(HostPointer*)pointer NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithTarget:(id)target action:(SEL)action NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)pointerHovered:(UIHoverGestureRecognizer*)hover;

- (void)dropThePointer;

- (void)followScreenView:(AltoScreenView*)screenView pointer:(HostPointer*)pointer;

@end
