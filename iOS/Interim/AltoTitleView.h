#import <UIKit/UIKit.h>

@class AltoSpeedView;

class Speed;

@interface AltoTitleView : UIView

@property(nonatomic, readonly) UIView*        borderView;
@property(nonatomic, readonly) UIButton*      nameButton;
@property(nonatomic, readonly) UILabel*       shortNameLabel;
@property(nonatomic, readonly) UILabel*       stickerLabel;
@property(nonatomic, readonly) AltoSpeedView* speedView;
@property(nonatomic, readonly) UIButton*      aloneButton;

- (instancetype)initWithLabel:(NSString*)label NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)nameTheSnapshot:(NSString*)name;

- (void)placeIn:(CGRect)title turned:(BOOL)turned;

- (void)stickOn:(CGRect)monitor;

- (void)showBorderOf:(UIColor*)color;

- (void)showFocused:(BOOL)focused;

- (void)showAlone:(BOOL)alone;

- (void)showSpeed:(const Speed&)speed;

- (void)clearSpeed;

@end
