#import <UIKit/UIKit.h>

@interface InterimPalette : NSObject

@property(class, nonatomic, readonly) UIColor* background;
@property(class, nonatomic, readonly) UIColor* surface;
@property(class, nonatomic, readonly) UIColor* highSurface;
@property(class, nonatomic, readonly) UIColor* border;
@property(class, nonatomic, readonly) UIColor* text;
@property(class, nonatomic, readonly) UIColor* secondaryText;
@property(class, nonatomic, readonly) UIColor* muted;
@property(class, nonatomic, readonly) UIColor* accent;
@property(class, nonatomic, readonly) UIColor* danger;
@property(class, nonatomic, readonly) UIColor* beige;

+ (UIColor*)red:(int)red green:(int)green blue:(int)blue;

@end
