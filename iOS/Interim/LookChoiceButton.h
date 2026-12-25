#import <UIKit/UIKit.h>

@class LookChoice;

@interface LookChoiceButton : UIButton

@property(nonatomic, readonly) LookChoice* chosen;

- (instancetype)initWithTitle:(NSString*)title choices:(NSArray<LookChoice*>*)choices;

- (void)chooseAt:(NSUInteger)index;

@end
