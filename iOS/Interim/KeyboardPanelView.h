#import <UIKit/UIKit.h>

class AltoKeyListener;
class MouseButtonListener;

@interface KeyboardPanelView : UIView

@property(nonatomic, readonly) UIButton* pasteButton;
@property(nonatomic, readonly) UIButton* typeButton;

- (instancetype)initWithKeyListener:(AltoKeyListener*)keyListener mouseButtonListener:(MouseButtonListener*)mouseButtonListener NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (void)offerTypeTitled:(NSString*)title detail:(NSString*)detail;

- (void)withdrawType;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

@end
