#import "PlacedInPage.h"

#import <UIKit/UIKit.h>

class AltoScreen;

@interface AltoScreenView : UIView <PlacedInPage>

@property(nonatomic, readonly) CALayer*  screenLayer;
@property(nonatomic, readonly) CALayer*  borderLayer;
@property(nonatomic, readonly) CGFloat   altoPointsPerPoint;
@property(nonatomic, readonly) UIButton* powerOnButton;
@property(nonatomic, readonly) UIImage*  shownFrame;
@property(nonatomic, readonly) BOOL      isOn;
@property(nonatomic, copy) void (^powerListener)(void);

- (instancetype)initWithScreen:(const AltoScreen*)screen NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (CGPoint)altoPointAt:(CGPoint)point;

- (void)showFrame;

- (UIImage*)paintFrame;

- (void)showPaintedFrame:(UIImage*)frame;

- (void)showPower:(BOOL)on;

- (void)showPixelPerfect;

- (void)showAntialiased;

- (void)showBorderOf:(UIColor*)color;

- (void)flashBorderOf:(UIColor*)color;

@end
