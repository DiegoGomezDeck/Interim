#import <UIKit/UIKit.h>

class AltoKeyListener;

@interface AltoKeyboardView : UIView

- (instancetype)initWithListener:(AltoKeyListener*)listener NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)touch:(id)touch beganAt:(CGPoint)point;

- (void)touchEnded:(id)touch;

@end
