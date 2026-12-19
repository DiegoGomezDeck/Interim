#import <UIKit/UIKit.h>

class AltoScreen;

@interface AltoScreenView : UIView

@property(nonatomic, readonly) CALayer* screenLayer;
@property(nonatomic, readonly) CGFloat  altoPointsPerPoint;

- (instancetype)initWithScreen:(const AltoScreen*)screen NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (CGPoint)altoPointAt:(CGPoint)point;

- (void)showFrame;

- (void)showPixelPerfect;

- (void)showAntialiased;

- (CGRect)frameInPage:(CGRect)page free:(CGRect)free;

- (CGRect)screenInPage:(CGRect)page free:(CGRect)free;

@end
