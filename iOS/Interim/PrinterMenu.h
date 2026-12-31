#import <UIKit/UIKit.h>

@interface PrinterMenu : NSObject

+ (UIAlertController*)menuOf:(NSUInteger)sheets seeThem:(void (^)(void))seeThem help:(NSString*)help openIt:(void (^)(void))openIt;

+ (void)show:(UIAlertController*)menu from:(UIView*)touched;

@end
