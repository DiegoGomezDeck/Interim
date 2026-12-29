#import <UIKit/UIKit.h>

@interface NamePlate : NSObject

+ (void)drawName:(NSString*)name at:(CGPoint)leftMiddle;

+ (void)drawName:(NSString*)name size:(CGFloat)size centredIn:(CGRect)place;

+ (void)writeName:(NSString*)name size:(CGFloat)size centredIn:(CGRect)place;

@end
