#import "FingerSurface.h"

#import <UIKit/UIKit.h>

#include <memory>

class RoomInput;

@interface TouchMouse : NSObject

- (instancetype)initWithSurface:(UIView<FingerSurface>*)surface input:(std::shared_ptr<RoomInput>)input NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;

- (void)fingerDragged:(UIPanGestureRecognizer*)pan;

- (void)fingerTapped:(UITapGestureRecognizer*)tap;

- (void)followSurface:(UIView<FingerSurface>*)surface;

@end
