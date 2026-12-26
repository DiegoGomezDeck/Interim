#import <UIKit/UIKit.h>

@interface DesktopDither : NSObject

+ (UIImage*)tileAtScale:(CGFloat)scale;
+ (UIColor*)colorAtScale:(CGFloat)scale;
+ (UIColor*)flatGray;

@end
