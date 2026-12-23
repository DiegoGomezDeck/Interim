#import <UIKit/UIKit.h>

class Speed;

@interface AltoSpeedView : UIControl

@property(nonatomic, readonly) UILabel* figureLabel;

- (instancetype)init NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)placeBarsIn:(CGRect)bars figureIn:(CGRect)figure;

- (void)showSpeed:(const Speed&)speed;

- (void)clear;

@end
