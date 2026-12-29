#import <UIKit/UIKit.h>

@interface LobbyCaptionView : UIView

@property(nonatomic, readonly) UILabel* label;

+ (LobbyCaptionView*)pill;

+ (LobbyCaptionView*)stripOfWidth:(CGFloat)width textInset:(CGFloat)inset;

@end
