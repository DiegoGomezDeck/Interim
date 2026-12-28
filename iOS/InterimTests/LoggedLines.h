#import <Foundation/Foundation.h>

@interface LoggedLines : NSObject

+ (BOOL)show:(NSString*)text since:(NSDate*)start;

@end
