#import <UIKit/UIKit.h>

@interface AltoTitleView : UIView

@property(nonatomic, readonly) UIButton* nameButton;
@property(nonatomic, readonly) UIButton* aloneButton;

- (instancetype)initWithLabel:(NSString*)label NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)placeIn:(CGRect)title turned:(BOOL)turned;

- (void)showFocused:(BOOL)focused;

- (void)showAlone:(BOOL)alone;

@end
