#import "HardwareMouse.h"

#import <UIKit/UIKit.h>

@class AltoScreenView;
@class EdgePanelsController;

class InputDevices_iPad;

@interface AltoViewController : UIViewController <HardwareMouseListener>

@property(nonatomic, readonly) EdgePanelsController* panels;

- (instancetype)initWithScreenView:(AltoScreenView*)screenView input:(InputDevices_iPad*)input NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithNibName:(NSString*)nibName bundle:(NSBundle*)bundle NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (BOOL)isPointerLocked;

@end
