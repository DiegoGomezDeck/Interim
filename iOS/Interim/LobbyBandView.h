#import <UIKit/UIKit.h>

@interface LobbyBandView : UICollectionReusableView

@property(nonatomic, readonly) NSArray<UIView*>* parts;

- (void)showParts:(NSArray<UIView*>*)parts insets:(UIEdgeInsets)insets;

+ (CGFloat)heightOfParts:(NSArray<UIView*>*)parts insets:(UIEdgeInsets)insets width:(CGFloat)width;

@end
