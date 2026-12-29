#import <UIKit/UIKit.h>

@class LookChoiceSwatches;

@interface AppearanceView : UIView

@property(nonatomic, readonly) UIButton*           altosOnlyButton;
@property(nonatomic, readonly) LookChoiceSwatches* background;
@property(nonatomic, readonly) LookChoiceSwatches* border;

@end
