#import <UIKit/UIKit.h>

@interface PressedLook : NSObject

@property(class, nonatomic, readonly) NSTimeInterval shortestTime;

+ (instancetype)follow:(UIControl*)control;

+ (instancetype)followRound:(UIControl*)control;

+ (instancetype)over:(UIView*)view;

- (instancetype)initWithChange:(void (^)(BOOL isPressed))change;

- (void)press;

- (void)letGo;

- (void)cancel;

- (void)flash;

- (void)hold:(BOOL)isHeld;

@end
