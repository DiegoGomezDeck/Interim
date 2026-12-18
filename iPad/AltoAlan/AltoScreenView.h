#import <UIKit/UIKit.h>

class AltoScreen;

@interface AltoScreenView : UIView

- (instancetype)initWithScreen:(const AltoScreen*)screen NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)showFrame;

@end
