#import <UIKit/UIKit.h>

@protocol PlacedInPage <NSObject>

- (CGRect)frameInPage:(CGRect)page free:(CGRect)free;

@end
