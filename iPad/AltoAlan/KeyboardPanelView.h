#import <UIKit/UIKit.h>

class AltoKeyListener;
class MouseButtonListener;

@interface KeyboardPanelView : UIView

@property(nonatomic, readonly) UIButton* pasteButton;

- (instancetype)initWithKeyListener:(AltoKeyListener*)keyListener mouseButtonListener:(MouseButtonListener*)mouseButtonListener NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

@end
