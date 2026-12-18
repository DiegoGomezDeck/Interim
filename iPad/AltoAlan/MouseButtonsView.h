#import <UIKit/UIKit.h>

class MouseButtonListener;

@interface MouseButtonsView : UIView

- (instancetype)initWithListener:(MouseButtonListener*)listener NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)touch:(id)touch beganAt:(CGPoint)point;

- (void)touchEnded:(id)touch;

@end
