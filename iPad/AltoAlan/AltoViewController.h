#import "HardwareMouse.h"

#import <UIKit/UIKit.h>

@class AltoScreenView;

class InputDevices_iPad;

@interface AltoViewController : UIViewController <HardwareMouseListener>

- (instancetype)initWithScreenView:(AltoScreenView*)screenView input:(InputDevices_iPad*)input NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithNibName:(NSString*)nibName bundle:(NSBundle*)bundle NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (BOOL)isPointerLocked;

@end
