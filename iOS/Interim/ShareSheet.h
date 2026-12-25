#import <UIKit/UIKit.h>

@interface ShareSheet : NSObject

+ (NSURL*)write:(NSData*)data named:(NSString*)name;

+ (void)share:(NSArray*)items from:(UIView*)source;

+ (void)present:(UIViewController*)presented over:(UIView*)view;

@end
