#import <UIKit/UIKit.h>

class MouseButtonListener;

@interface RightPanelView : UIView

@property(nonatomic, readonly) UIButton* runsButton;

- (instancetype)initWithListener:(MouseButtonListener*)listener NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

@end
