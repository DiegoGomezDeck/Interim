#import "PlacedInPage.h"

#import <UIKit/UIKit.h>

class AltoScreen;

@interface AltoScreenView : UIView <PlacedInPage>

@property(nonatomic, readonly) CALayer* screenLayer;
@property(nonatomic, readonly) CALayer* borderLayer;
@property(nonatomic, readonly) CGFloat  altoPointsPerPoint;

- (instancetype)initWithScreen:(const AltoScreen*)screen NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (CGPoint)altoPointAt:(CGPoint)point;

- (void)showFrame;

- (UIImage*)paintFrame;

- (void)showPaintedFrame:(UIImage*)frame;

- (void)showPixelPerfect;

- (void)showAntialiased;

- (void)showBorder:(BOOL)shown;

@end
