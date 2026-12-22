#import <UIKit/UIKit.h>

#include <memory>

@class AltoScreenView;

class Pointer;

@interface PointerMouse : UIGestureRecognizer

- (instancetype)initWithPage:(UIView*)page screenView:(AltoScreenView*)screenView pointer:(std::shared_ptr<Pointer>)pointer NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithTarget:(id)target action:(SEL)action NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)pointerHovered:(UIHoverGestureRecognizer*)hover;

- (void)followScreenView:(AltoScreenView*)screenView pointer:(std::shared_ptr<Pointer>)pointer;

@end
