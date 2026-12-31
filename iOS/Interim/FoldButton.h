#import <UIKit/UIKit.h>

@interface FoldButton : UIButton

@property(nonatomic) BOOL open;

+ (instancetype)foldButtonTitled:(NSString*)title size:(CGFloat)size;

@end
