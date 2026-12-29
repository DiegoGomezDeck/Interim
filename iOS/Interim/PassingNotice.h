#import <UIKit/UIKit.h>

@interface PassingNotice : UILabel

- (void)say:(NSString*)words forSeconds:(NSTimeInterval)seconds;

- (void)stop;

- (void)placeAtTheFootOf:(CGRect)page;

@end
