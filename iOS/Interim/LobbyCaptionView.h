#import <UIKit/UIKit.h>

@interface LobbyCaptionView : UIView

@property(nonatomic, readonly) UILabel* label;

+ (LobbyCaptionView*)pill;

+ (LobbyCaptionView*)stripOfWidth:(CGFloat)width left:(CGFloat)left right:(CGFloat)right;

@end
