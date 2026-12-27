#import <UIKit/UIKit.h>

@interface PressedVeil : UIView

@property(class, nonatomic, readonly) UIColor* onAnyGround;

@property(class, nonatomic, readonly) UIColor* onLightBlue;

@property(nonatomic) BOOL isRound;

- (void)cover:(UIView*)view;

@end
