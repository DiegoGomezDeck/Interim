#import <UIKit/UIKit.h>

@class LookChoice;

@interface LookChoiceSwatches : UIControl

@property(nonatomic, readonly) LookChoice*         chosen;
@property(nonatomic, readonly) NSUInteger          chosenIndex;
@property(nonatomic, readonly) UILabel*            chosenLabel;
@property(nonatomic, readonly) NSArray<UIButton*>* swatches;

- (instancetype)initWithTitle:(NSString*)title choices:(NSArray<LookChoice*>*)choices NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)chooseAt:(NSUInteger)index;

@end
