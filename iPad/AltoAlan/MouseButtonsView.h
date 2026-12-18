#import <UIKit/UIKit.h>

class InputDevices_iPad;

@interface MouseButtonsView : UIStackView

- (instancetype)initWithInput:(InputDevices_iPad*)input NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

@end
