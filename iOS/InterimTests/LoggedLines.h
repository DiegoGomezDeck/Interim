#import <Foundation/Foundation.h>

@interface LoggedLines : NSObject

+ (NSArray<NSString*>*)since:(NSDate*)start;

@end
