#import <UIKit/UIKit.h>

#include <memory>

@class AltoScreenView;

class RoomInput;

@interface TouchMouse : NSObject

- (instancetype)initWithScreenView:(AltoScreenView*)screenView input:(std::shared_ptr<RoomInput>)input NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;

- (void)fingerDragged:(UIPanGestureRecognizer*)pan;

- (void)fingerTapped:(UITapGestureRecognizer*)tap;

- (void)followScreenView:(AltoScreenView*)screenView;

@end
