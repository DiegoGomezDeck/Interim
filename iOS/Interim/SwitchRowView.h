#import <UIKit/UIKit.h>

@interface SwitchRowView : UIView

@property(nonatomic, readonly) UISwitch* control;

- (instancetype)initWithName:(NSString*)name detail:(NSString*)detail NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

@end
