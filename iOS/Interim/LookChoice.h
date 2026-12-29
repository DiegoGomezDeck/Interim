#import <UIKit/UIKit.h>

@interface LookChoice : NSObject

@property(nonatomic, readonly) NSString* name;
@property(nonatomic, readonly) UIColor*  color;
@property(nonatomic, readonly) UIImage*  swatch;

+ (NSArray<LookChoice*>*)backgroundsAtScale:(CGFloat)scale;

+ (NSArray<LookChoice*>*)borders;

+ (NSArray<LookChoice*>*)altos;

@end
