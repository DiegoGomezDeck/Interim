#import <UIKit/UIKit.h>

@interface TypedTouchFake : UITouch

@property(nonatomic) UITouchType touchType;
@property(nonatomic) CGPoint     location;

@end
